#include "CircuitSolver.h"
#include "CircuitComponent.h"
#include "Wire.h"
#include "PowerSupply.h"

#include <QtMath>
#include <QDebug>

CircuitSolver::CircuitSolver(): m_referenceNode(-1), m_nodeCount(0), m_voltageSourceCount(0)
{
}

CircuitSolver::~CircuitSolver()
{
}

// 主求解入口
SolveResult CircuitSolver::solve(const QVector<CircuitComponent*>& components,const QVector<Wire*>& wires)
{
    m_result = SolveResult();
    m_verificationResults.clear();
    m_terminalToNode.clear();
    m_nodes.clear();
    m_parent.clear();
    m_rank.clear();
    m_voltageSourceIndex.clear();

    //检查是否有元器件
    if (components.isEmpty())
    {
        m_result.success = false;
        m_result.errorMessage = QString::fromUtf8("电路中没有元器件");
        return m_result;
    }

    //检查是否有电源
    bool hasPowerSupply = false;
    for (auto* comp : components)
    {
        if (comp->componentType() == ComponentType::PowerSupply)
        {
            hasPowerSupply = true;
            break;
        }
    }
    if (!hasPowerSupply)
    {
        m_result.success = false;
        m_result.errorMessage = QString::fromUtf8("电路中没有电源");
        return m_result;
    }

    // 步骤 1: 构建拓扑
    buildTopology(components, wires);

    // 步骤 2: 组装 MNA 方程
    assembleMNA(components);

    // 步骤 3: 求解
    QVector<double> solution;
    bool ok = gaussianElimination(m_A, m_b, solution);
    if (!ok)
    {
        m_result.success = false;
        m_result.errorMessage = QString::fromUtf8("方程组求解失败，请检查电路是否存在短路或断路");
        return m_result;
    }

    // 步骤 4: 回写结果
    writeBackResults(components, solution);

    // 步骤 5: 验证物理规律
    verifyPhysicalLaws(components);

    // 构建结果
    m_result.success = true;
    m_result.nodes = m_nodes;
    return m_result;
}

// 步骤 1: 构建电路拓扑 (Union-Find)
void CircuitSolver::buildTopology(const QVector<CircuitComponent*>& components,const QVector<Wire*>& wires)
{
    // 为每个元器件的每个端子分配唯一 ID
    for (auto* comp : components)
    {
        for (int t = 0; t < comp->terminalCount(); ++t)
        {
            int tid = comp->componentId() * 100 + t;
            m_parent[tid] = tid;
            m_rank[tid] = 0;
        }
    }

    // 通过导线合并端子 —— 相连的端子属于同一节点
    for (auto* wire : wires)
    {
        if (!wire) continue;
        auto* sc = wire->startComponent();
        auto* ec = wire->endComponent();
        if (!sc || !ec) continue;

        int tid1 = sc->componentId() * 100 + wire->startTerminalIndex();
        int tid2 = ec->componentId() * 100 + wire->endTerminalIndex();
        unionSets(tid1, tid2);
    }

    // 收集所有根节点，建立节点映射
    QMap<int, int> rootToNodeId;
    int nodeId = 0;
    for (auto it = m_parent.begin(); it != m_parent.end(); ++it)
    {
        int root = findRoot(it.key());
        if (!rootToNodeId.contains(root))
        {
            rootToNodeId[root] = nodeId++;
        }
    }

    // 构建 m_terminalToNode 映射
    for (auto it = m_parent.begin(); it != m_parent.end(); ++it)
    {
        int tid = it.key();
        int root = findRoot(tid);
        int componentId = tid / 100;
        int termIdx = tid % 100;
        m_terminalToNode[{componentId, termIdx}] = rootToNodeId[root];
    }

    // 构建 m_nodes
    m_nodes.resize(nodeId);
    for (int i = 0; i < nodeId; ++i)
    {
        m_nodes[i].nodeId = i;
        m_nodes[i].voltage = 0.0;
    }

    // 填充每个节点包含的端子
    for (auto it = m_terminalToNode.begin(); it != m_terminalToNode.end(); ++it)
    {
        int compId = it.key().first;
        int termIdx = it.key().second;
        int nid = it.value();

        // 找到对应的元器件指针
        for (auto* comp : components)
        {
            if (comp->componentId() == compId)
            {
                m_nodes[nid].terminals.append({comp, termIdx});
                break;
            }
        }
    }

    // 选择参考节点：选择包含电源负极端子的节点
    m_referenceNode = -1;
    for (auto* comp : components) {
        if (comp->componentType() == ComponentType::PowerSupply) {
            // 电源的第 0 号端子为负极
            int negTermId = comp->componentId() * 100 + 0;
            if (m_terminalToNode.contains({comp->componentId(), 0}))
            {
                m_referenceNode = m_terminalToNode[{comp->componentId(), 0}];
            }
            break;
        }
    }

    // 如果没有找到电源负极，选第一个节点
    if (m_referenceNode < 0)
    {
        m_referenceNode = 0;
    }
}

// 步骤 2: 组装 MNA 方程
void CircuitSolver::assembleMNA(const QVector<CircuitComponent*>& components)
{
    // 统计非参考节点数和电压源数
    m_nodeCount = m_nodes.size() - 1;

    // 统计电压源（电源视为电压源）
    m_voltageSourceCount = 0;
    for (auto* comp : components)
    {
        if (comp->componentType() == ComponentType::PowerSupply)
        {
            m_voltageSourceIndex[comp->componentId()] = m_voltageSourceCount;
            m_voltageSourceCount++;
        }
    }

    int size = m_nodeCount + m_voltageSourceCount;

    // 初始化矩阵
    m_A = QVector<QVector<double>>(size, QVector<double>(size, 0.0));
    m_b = QVector<double>(size, 0.0);

    // 建立节点编号映射: 原始 nodeId -> MNA 矩阵行/列索引
    // 参考节点映射为 -1（不参与方程）
    QMap<int, int> nodeToIndex;
    int idx = 0;
    for (int i = 0; i < m_nodes.size(); ++i)
    {
        if (i == m_referenceNode) {
            nodeToIndex[i] = -1;
        } else
        {
            nodeToIndex[i] = idx++;
        }
    }

    //填充电导矩阵 G (电阻类元器件)
    for (auto* comp : components)
    {
        if (!comp->isConducting())
        {
            continue;   // 断开的开关不贡献电导
        }

        if (comp->componentType() == ComponentType::PowerSupply)
        {
            // 电源作为电压源处理，不填入 G 矩阵
            continue;
        }

        // 获取元器件的两个端子所属节点
        int node0 = getNodeForTerminal(comp, 0);
        int node1 = getNodeForTerminal(comp, 1);

        double conductance = 0.0;
        if (comp->resistance() > 1e-6)
        {
            conductance = 1.0 / comp->resistance();
        } else
        {
            conductance = 1e6;
        }

        int i0 = nodeToIndex.value(node0, -1);
        int i1 = nodeToIndex.value(node1, -1);

        if (i0 >= 0)
        {
            m_A[i0][i0] += conductance;
        }
        if (i1 >= 0)
        {
            m_A[i1][i1] += conductance;
        }
        if (i0 >= 0 && i1 >= 0)
        {
            m_A[i0][i1] -= conductance;
            m_A[i1][i0] -= conductance;
        }
    }

    //填充电压源部分
    for (auto* comp : components)
    {
        if (comp->componentType() != ComponentType::PowerSupply)
        {
            continue;
        }

        int vsIdx = m_voltageSourceIndex[comp->componentId()];
        int mnaCol = m_nodeCount + vsIdx;

        // 电源正极端子 (index=1) 连接节点 i，负极 (index=0) 连接节点 j
        int posNode = getNodeForTerminal(comp, 1);
        int negNode = getNodeForTerminal(comp, 0);

        int iPos = nodeToIndex.value(posNode, -1);
        int iNeg = nodeToIndex.value(negNode, -1);

        if (iPos >= 0)
        {
            m_A[iPos][mnaCol] += 1.0;
            m_A[mnaCol][iPos] += 1.0;
        }
        if (iNeg >= 0)
        {
            m_A[iNeg][mnaCol] -= 1.0;
            m_A[mnaCol][iNeg] -= 1.0;
        }

        m_b[mnaCol] = comp->emf();
    }
}

// 步骤 3: 高斯消元法
bool CircuitSolver::gaussianElimination(QVector<QVector<double>>& A,QVector<double>& b,QVector<double>& x)
{
    int n = b.size();
    if (n == 0) return false;

    x.resize(n);

    // 前向消元 (部分主元选取)
    for (int col = 0; col < n; ++col)
    {
        // 找到当前列绝对值最大的行
        int maxRow = col;
        double maxVal = qFabs(A[col][col]);
        for (int row = col + 1; row < n; ++row)
        {
            if (qFabs(A[row][col]) > maxVal)
            {
                maxVal = qFabs(A[row][col]);
                maxRow = row;
            }
        }

        // 交换行
        if (maxRow != col)
        {
            qSwap(A[col], A[maxRow]);
            qSwap(b[col], b[maxRow]);
        }

        // 检查主元是否为零
        if (qFabs(A[col][col]) < 1e-12)
        {
            return false;
        }

        // 消元
        for (int row = col + 1; row < n; ++row)
        {
            double factor = A[row][col] / A[col][col];
            for (int j = col; j < n; ++j)
            {
                A[row][j] -= factor * A[col][j];
            }
            b[row] -= factor * b[col];
        }
    }

    // 回代
    for (int i = n - 1; i >= 0; --i)
    {
        double sum = b[i];
        for (int j = i + 1; j < n; ++j)
        {
            sum -= A[i][j] * x[j];
        }
        if (qFabs(A[i][i]) < 1e-12)
        {
            return false;
        }
        x[i] = sum / A[i][i];
    }

    return true;
}

// 步骤 4: 回写结果
void CircuitSolver::writeBackResults(const QVector<CircuitComponent*>& components,const QVector<double>& solution)
{
    // 建立节点编号到 MNA 解的映射
    QMap<int, int> nodeToIndex;
    int idx = 0;
    for (int i = 0; i < m_nodes.size(); ++i)
    {
        if (i == m_referenceNode)
        {
            nodeToIndex[i] = -1;
        } else
        {
            nodeToIndex[i] = idx++;
        }
    }

    // 提取节点电压
    for (int i = 0; i < m_nodes.size(); ++i)
    {
        int mnaIdx = nodeToIndex.value(i, -1);
        if (mnaIdx >= 0 && mnaIdx < solution.size())
        {
            m_nodes[i].voltage = solution[mnaIdx];
        } else
        {
            m_nodes[i].voltage = 0.0;
        }
    }

    // 计算每个元器件的电压降和电流
    for (auto* comp : components) {
        if (comp->terminalCount() < 2) continue;

        int node0 = getNodeForTerminal(comp, 0);
        int node1 = getNodeForTerminal(comp, 1);

        double v0 = m_nodes.value(node0).voltage;
        double v1 = m_nodes.value(node1).voltage;

        if (comp->componentType() == ComponentType::PowerSupply)
        {
            // 电源: 电压降 = EMF - I * r_internal (由求解结果计算)
            int vsIdx = m_voltageSourceIndex.value(comp->componentId(), -1);
            if (vsIdx >= 0)
            {
                int mnaCol = m_nodeCount + vsIdx;
                if (mnaCol < solution.size())
                {
                    double sourceCurrent = solution[mnaCol];
                    comp->setCurrent(sourceCurrent);
                    comp->setVoltageDrop(comp->emf() - sourceCurrent * comp->resistance());
                }
            }
        } else if (!comp->isConducting())
        {
            // 断开的开关
            comp->setVoltageDrop(v1 - v0);
            comp->setCurrent(0.0);
        } else
        {
            double voltageDrop = v1 - v0;
            comp->setVoltageDrop(voltageDrop);

            if (comp->resistance() > 1e-6)
            {
                comp->setCurrent(voltageDrop / comp->resistance());
            } else
            {
                comp->setCurrent(0.0);
            }
        }

        // 记录结果
        m_result.componentCurrents[comp->componentId()] = comp->current();
        m_result.componentVoltages[comp->componentId()] = comp->voltageDrop();
    }
}

// 步骤 5: 验证物理规律
void CircuitSolver::verifyPhysicalLaws(const QVector<CircuitComponent*>& components)
{
    //检测串联电路
    // 串联特征：同一电流流过所有元器件
    // 分压规律: U1/U2 = R1/R2

    // 找出电流相同的元器件组（排除电源和电表）
    QVector<CircuitComponent*> resistiveComponents;
    for (auto* comp : components)
    {
        auto type = comp->componentType();
        if (type == ComponentType::PowerSupply ||type == ComponentType::Voltmeter ||type == ComponentType::Ammeter)
        {
            continue;
        }
        if (comp->isConducting() && comp->resistance() > 1e-6)
        {
            resistiveComponents.append(comp);
        }
    }

    // 简单串联检测：如果两个电阻性元器件串联，
    // 它们共享一个中间节点（该节点只有这两个元器件的端子）
    for (int i = 0; i < m_nodes.size(); ++i)
    {
        if (i == m_referenceNode) continue;

        // 检查该节点是否恰好连接两个电阻性元器件的端子
        QVector<QPair<CircuitComponent*, int>> resistTerminals;
        for (auto& pair : m_nodes[i].terminals)
        {
            auto* comp = pair.first;
            auto type = comp->componentType();
            if (type != ComponentType::PowerSupply &&type != ComponentType::Voltmeter &&type != ComponentType::Ammeter &&comp->isConducting() && comp->resistance() > 1e-6)
            {
                resistTerminals.append(pair);
            }
        }

        // 如果节点恰好连接了2个电阻性元器件的端子，它们可能串联
        if (resistTerminals.size() == 2)
        {
            auto* comp1 = resistTerminals[0].first;
            auto* comp2 = resistTerminals[1].first;

            double U1 = qFabs(comp1->voltageDrop());
            double U2 = qFabs(comp2->voltageDrop());
            double R1 = comp1->resistance();
            double R2 = comp2->resistance();

            if (U1 > 1e-6 && U2 > 1e-6 && R1 > 1e-6 && R2 > 1e-6)
            {
                double ratioU = U1 / U2;
                double ratioR = R1 / R2;
                double error = qFabs(ratioU - ratioR) / qMax(qFabs(ratioR), 1e-6);

                if (error < 0.05)
                {
                    m_verificationResults.append({
                                 QString::fromUtf8("串联分压验证"),
                                 QString::fromUtf8("%1 与 %2 串联: U1/U2 = %3/%4 = %5, R1/R2 = %6/%7 = %8, 误差 %9% ✓")
                            .arg(CircuitComponent::typeToString(comp1->componentType()))
                            .arg(CircuitComponent::typeToString(comp2->componentType()))
                            .arg(U1, 0, 'f', 2).arg(U2, 0, 'f', 2).arg(ratioU, 0, 'f', 4)
                            .arg(R1, 0, 'f', 2).arg(R2, 0, 'f', 2).arg(ratioR, 0, 'f', 4)
                            .arg(error * 100, 0, 'f', 2)
                    });
                }
            }
        }
    }

    //检测并联电路
    // 并联特征：两个元器件的两端连接相同节点
    // 分流规律: I1/I2 = R2/R1

    for (int i = 0; i < resistiveComponents.size(); ++i)
    {
        for (int j = i + 1; j < resistiveComponents.size(); ++j)
        {
            auto* comp1 = resistiveComponents[i];
            auto* comp2 = resistiveComponents[j];

            int n1_0 = getNodeForTerminal(comp1, 0);
            int n1_1 = getNodeForTerminal(comp1, 1);
            int n2_0 = getNodeForTerminal(comp2, 0);
            int n2_1 = getNodeForTerminal(comp2, 1);

            // 检查是否并联：两端属于同一对节点
            bool parallel = (n1_0 == n2_0 && n1_1 == n2_1) ||(n1_0 == n2_1 && n1_1 == n2_0);

            if (parallel)
            {
                double I1 = qFabs(comp1->current());
                double I2 = qFabs(comp2->current());
                double R1 = comp1->resistance();
                double R2 = comp2->resistance();

                if (I1 > 1e-6 && I2 > 1e-6 && R1 > 1e-6 && R2 > 1e-6)
                {
                    double ratioI = I1 / I2;
                    double ratioR = R2 / R1;
                    double error = qFabs(ratioI - ratioR) / qMax(qFabs(ratioR), 1e-6);

                    if (error < 0.05)
                    {
                        m_verificationResults.append({
                            QString::fromUtf8("并联分流验证"),
                            QString::fromUtf8("%1 与 %2 并联: I1/I2 = %3/%4 = %5, R2/R1 = %6/%7 = %8, 误差 %9% ✓")
                                .arg(CircuitComponent::typeToString(comp1->componentType()))
                                .arg(CircuitComponent::typeToString(comp2->componentType()))
                                .arg(I1, 0, 'f', 4).arg(I2, 0, 'f', 4).arg(ratioI, 0, 'f', 4)
                                .arg(R2, 0, 'f', 2).arg(R1, 0, 'f', 2).arg(ratioR, 0, 'f', 4)
                                .arg(error * 100, 0, 'f', 2)
                        });
                    }
                }
            }
        }
    }

    // KCL: 每个节点电流代数和为零
    for (int i = 0; i < m_nodes.size(); ++i)
    {
        if (i == m_referenceNode) continue;

        double currentSum = 0.0;
        for (auto& pair : m_nodes[i].terminals)
        {
            auto* comp = pair.first;
            int termIdx = pair.second;

            // 约定：电流从端子0流入、从端子1流出
            // 在节点 i 处，如果端子1连接到此节点，电流流入；端子0连接，电流流出
            if (termIdx == 1)
            {
                currentSum += comp->current();
            } else
            {
                currentSum -= comp->current();
            }
        }

        if (qFabs(currentSum) < 0.01)
        {
            m_verificationResults.append({
                QString::fromUtf8("KCL 验证 (节点%1)").arg(i),
                QString::fromUtf8("电流代数和 = %1 A ≈ 0 ✓")
                    .arg(currentSum, 0, 'f', 6)
            });
        }
    }
}

// 辅助方法
int CircuitSolver::findRoot(int x)
{
    if (m_parent[x] != x)
    {
        m_parent[x] = findRoot(m_parent[x]);
    }
    return m_parent[x];
}

void CircuitSolver::unionSets(int a, int b)
{
    int ra = findRoot(a);
    int rb = findRoot(b);
    if (ra == rb) return;

    if (m_rank[ra] < m_rank[rb])
    {
        qSwap(ra, rb);
    }
    m_parent[rb] = ra;
    if (m_rank[ra] == m_rank[rb])
    {
        m_rank[ra]++;
    }
}

int CircuitSolver::getNodeForTerminal(CircuitComponent* comp, int termIdx) const
{
    auto key = qMakePair(comp->componentId(), termIdx);
    return m_terminalToNode.value(key, -1);
}

QVector<QPair<QString, QString>> CircuitSolver::verificationResults() const
{
    return m_verificationResults;
}
