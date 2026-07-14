#ifndef CIRCUITSOLVER_H
#define CIRCUITSOLVER_H
#include <QVector>
#include <QMap>
#include <QSet>
#include <QString>
#include <QPair>

class CircuitComponent;
class Wire;

//节点信息 —— 同一节点包含的端子集合
struct NodeInfo {
    int nodeId;
    QVector<QPair<CircuitComponent*, int>> terminals;
    double voltage;
};

//电路求解结果
struct SolveResult {
    bool    success;
    QString errorMessage;
    QVector<NodeInfo> nodes;
    QMap<int, double> componentCurrents;
    QMap<int, double> componentVoltages;

    SolveResult() : success(false) {}
};

//电路求解器类
class CircuitSolver
{
private:

    //使用Union-Find算法识别节点
    void buildTopology(const QVector<CircuitComponent*>& components,
                       const QVector<Wire*>& wires);

    //组装MNA矩阵
    void assembleMNA(const QVector<CircuitComponent*>& components);

    //高斯消元法求解
    bool gaussianElimination(QVector<QVector<double>>& A,QVector<double>& b,QVector<double>& x);

    //回写结果
    void writeBackResults(const QVector<CircuitComponent*>& components,const QVector<double>& solution);

    //验证物理规律
    void verifyPhysicalLaws(const QVector<CircuitComponent*>& components);

    //查找根节点
    int findRoot(int x);

    //合并两个集合
    void unionSets(int a, int b);

    //获取端子所属的节点编号
    int getNodeForTerminal(CircuitComponent* comp, int termIdx) const;

    //拓扑数据
    QMap<QPair<int, int>, int> m_terminalToNode;
    QVector<NodeInfo> m_nodes;
    int m_referenceNode;

    //Union-Find 数据
    QMap<int, int> m_parent;
    QMap<int, int> m_rank;

    //MNA 矩阵
    QVector<QVector<double>> m_A;
    QVector<double>          m_b;
    int m_nodeCount;
    int m_voltageSourceCount;

    //电压源索引映射
    QMap<int, int> m_voltageSourceIndex;

    //求解结果
    SolveResult m_result;

    //验证结果
    QVector<QPair<QString, QString>> m_verificationResults;

public:
    CircuitSolver();
    ~CircuitSolver();

    SolveResult solve(const QVector<CircuitComponent*>& components,const QVector<Wire*>& wires);

    QVector<QPair<QString, QString>> verificationResults() const;

};

#endif // CIRCUITSOLVER_H
