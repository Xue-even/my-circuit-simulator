#include "CircuitScene.h"
#include "CircuitComponent.h"
#include "PowerSupply.h"
#include "Switch.h"
#include "SlidingRheostat.h"
#include "Voltmeter.h"
#include "Ammeter.h"
#include "LightBulb.h"
#include "Wire.h"
#include "CircuitSolver.h"

#include <QGraphicsSceneMouseEvent>
#include <QGraphicsItem>
#include <QMessageBox>

// 常量
//端子点击检测半径
static const double TERMINAL_HIT_RADIUS = 12.0;

// 构造 / 析构
CircuitScene::CircuitScene(QObject* parent): QGraphicsScene(parent), m_mode(OperationMode::Select), m_placeType(ComponentType::PowerSupply), m_isWiring(false),m_wireStartComp(nullptr),m_wireStartTerm(-1)
{
    m_solver = new CircuitSolver();

    // 设置场景大小
    setSceneRect(-2000, -2000, 4000, 4000);

    // 绘制网格背景
    setBackgroundBrush(QBrush(QColor(250, 250, 250)));
}

CircuitScene::~CircuitScene()
{
    delete m_solver;
}

// 模式管理
OperationMode CircuitScene::currentMode() const
{
    return m_mode;
}

void CircuitScene::setMode(OperationMode mode)
{
    m_mode = mode;
    m_isWiring = false;
    m_wireStartComp = nullptr;
    m_wireStartTerm = -1;
}

void CircuitScene::setPlaceComponentType(ComponentType type)
{
    m_placeType = type;
    m_mode = OperationMode::PlaceComponent;
    m_isWiring = false;
}

// 元器件管理
QVector<CircuitComponent*> CircuitScene::components() const
{
    return m_components;
}

QVector<Wire*> CircuitScene::wires() const
{
    return m_wires;
}

CircuitComponent* CircuitScene::placeComponent(ComponentType type, const QPointF& pos)
{
    CircuitComponent* comp = nullptr;

    // 根据类型创建对应的元器件
    switch (type) {
    case ComponentType::PowerSupply:
        comp = new PowerSupply();
        break;
    case ComponentType::Switch_:
        comp = new Switch();
        break;
    case ComponentType::SlidingRheostat:
        comp = new SlidingRheostat();
        break;
    case ComponentType::Voltmeter:
        comp = new Voltmeter();
        break;
    case ComponentType::Ammeter:
        comp = new Ammeter();
        break;
    case ComponentType::LightBulb:
        comp = new LightBulb();
        break;
    }

    if (comp)
    {
        comp->setPos(pos);
        comp->updateTerminalPositions();
        addItem(comp);
        m_components.append(comp);
    }

    return comp;
}

void CircuitScene::deleteSelected()
{
    // 删除选中的导线
    for (auto it = m_wires.begin(); it != m_wires.end(); )
    {
        if ((*it)->isSelectedWire())
        {
            removeItem(*it);
            delete *it;
            it = m_wires.erase(it);
        } else
        {
            ++it;
        }
    }

    // 删除选中的元器件（同时删除关联导线）
    for (auto it = m_components.begin(); it != m_components.end(); )
    {
        if ((*it)->isSelectedComponent())
        {
            CircuitComponent* comp = *it;

            // 删除关联导线
            for (auto wit = m_wires.begin(); wit != m_wires.end(); )
            {
                if ((*wit)->startComponent() == comp || (*wit)->endComponent() == comp)
                {
                    removeItem(*wit);
                    delete *wit;
                    wit = m_wires.erase(wit);
                } else
                {
                    ++wit;
                }
            }

            removeItem(comp);
            delete comp;
            it = m_components.erase(it);
        } else
        {
            ++it;
        }
    }
}

// 电路求解
bool CircuitScene::solveCircuit()
{
    // 先更新所有元器件的端子位置
    for (auto* comp : m_components)
    {
        comp->updateTerminalPositions();
    }

    // 更新所有导线路径
    updateAllWires();

    // 调用求解器
    SolveResult result = m_solver->solve(m_components, m_wires);

    if (result.success)
    {
        // 触发场景重绘
        for (auto* comp : m_components)
        {
            comp->update();
        }

        emit circuitSolved(true,
                           QString::fromUtf8("电路求解成功！已验证 %1 条物理规律").arg(m_solver->verificationResults().size()));
    } else
    {
        emit circuitSolved(false, result.errorMessage);
    }

    return result.success;
}

QVector<QPair<QString, QString>> CircuitScene::verificationResults() const
{
    return m_solver->verificationResults();
}

// 鼠标事件
void CircuitScene::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    switch (m_mode)
    {
    case OperationMode::PlaceComponent:
        handlePlaceComponent(event);
        break;
    case OperationMode::WireConnect:
        handleWireConnect(event);
        break;
    case OperationMode::Select:
    default:
        handleSelect(event);
        break;
    }
}

void CircuitScene::mouseMoveEvent(QGraphicsSceneMouseEvent* event)
{
    // 元器件拖拽
    QGraphicsScene::mouseMoveEvent(event);

    // 拖拽后更新导线
    updateAllWires();
}

void CircuitScene::mouseReleaseEvent(QGraphicsSceneMouseEvent* event)
{
    QGraphicsScene::mouseReleaseEvent(event);
    updateAllWires();
}

// 放置元器件
void CircuitScene::handlePlaceComponent(QGraphicsSceneMouseEvent* event)
{
    if (event->button() == Qt::LeftButton)
    {
        QPointF pos = event->scenePos();
        placeComponent(m_placeType, pos);

        // 放置完成后切回选择模式
        m_mode = OperationMode::Select;
    }
}


// 连线模式
void CircuitScene::handleWireConnect(QGraphicsSceneMouseEvent* event)
{
    if (event->button() != Qt::LeftButton) return;

    QPointF clickPos = event->scenePos();
    CircuitComponent* hitComp = nullptr;
    int hitTermIdx = -1;

    if (findTerminalAt(clickPos, hitComp, hitTermIdx))
    {
        if (!m_isWiring)
        {
            // 第一次点击：记录起始端子
            m_isWiring = true;
            m_wireStartComp = hitComp;
            m_wireStartTerm = hitTermIdx;
        } else
        {
            // 第二次点击：创建导线
            if (hitComp != m_wireStartComp || hitTermIdx != m_wireStartTerm)
            {
                // 不允许连接同一个端子
                Wire* wire = new Wire(m_wireStartComp, m_wireStartTerm,hitComp, hitTermIdx);
                addItem(wire);
                m_wires.append(wire);
            }
            m_isWiring = false;
            m_wireStartComp = nullptr;
            m_wireStartTerm = -1;
        }
    } else
    {
        // 点击空白处取消连线
        m_isWiring = false;
        m_wireStartComp = nullptr;
        m_wireStartTerm = -1;
    }
}

// 选择模式
void CircuitScene::handleSelect(QGraphicsSceneMouseEvent* event)
{
    QGraphicsScene::mousePressEvent(event);

    if (event->button() == Qt::LeftButton)
    {
        // 检查是否点击了元器件
        QGraphicsItem* item = itemAt(event->scenePos(), QTransform());
        if (item)
        {
            CircuitComponent* comp = dynamic_cast<CircuitComponent*>(item);
            if (comp)
            {
                // 取消其他元器件选中
                for (auto* c : m_components)
                {
                    c->setSelectedComponent(false);
                }
                comp->setSelectedComponent(true);
                emit componentClicked(comp->displayData());
            }
        }
    }
}

// 端子检测
bool CircuitScene::findTerminalAt(const QPointF& pos,
                                  CircuitComponent*& comp, int& idx)
{
    for (auto* c : m_components)
    {
        for (int t = 0; t < c->terminalCount(); ++t)
        {
            QPointF termPos = c->terminalScenePos(t);
            double dist = QLineF(pos, termPos).length();
            if (dist <= TERMINAL_HIT_RADIUS)
            {
                comp = c;
                idx = t;
                return true;
            }
        }
    }
    return false;
}

// 更新导线
void CircuitScene::updateAllWires()
{
    for (auto* wire : m_wires)
    {
        wire->updatePath();
    }
}
