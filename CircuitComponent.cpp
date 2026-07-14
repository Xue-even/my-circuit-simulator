#include "CircuitComponent.h"

#include <QGraphicsSceneHoverEvent>
#include <QGraphicsSceneMouseEvent>
#include <QPainter>
#include <QCursor>
#include <QStyleOptionGraphicsItem>



int CircuitComponent::s_nextId = 1;


CircuitComponent::CircuitComponent(ComponentType type, QGraphicsItem* parent)
    : QGraphicsItem(parent)
    , m_type(type)
    , m_componentId(s_nextId++)
    , m_boundingRect(-60, -30, 120, 60)    // 默认包围矩形，子类可覆盖
    , m_resistance(0.0)
    , m_voltageDrop(0.0)
    , m_current(0.0)
    , m_emf(0.0)
    , m_selectedComponent(false)
{
    // 启用悬停事件与选择支持
    setAcceptHoverEvents(true);
    setFlag(ItemIsSelectable, true);
    setFlag(ItemIsMovable, true);
    setFlag(ItemSendsGeometryChanges, true);
}

CircuitComponent::~CircuitComponent()
{
}

QRectF CircuitComponent::boundingRect() const
{
    return m_boundingRect;
}

// 物理性质 getter / setter
double CircuitComponent::resistance()  const { return m_resistance; }
double CircuitComponent::voltageDrop() const { return m_voltageDrop; }
double CircuitComponent::current()     const { return m_current; }
double CircuitComponent::emf()         const { return m_emf; }

void CircuitComponent::setResistance(double r)  { m_resistance  = r; }
void CircuitComponent::setVoltageDrop(double v) { m_voltageDrop = v; }
void CircuitComponent::setCurrent(double i)     { m_current     = i; }

// 端子管理
int CircuitComponent::terminalCount() const
{
    return m_terminals.size();
}

Terminal& CircuitComponent::terminal(int index)
{
    return m_terminals[index];
}

const Terminal& CircuitComponent::terminal(int index) const
{
    return m_terminals[index];
}

QVector<Terminal>& CircuitComponent::terminals()
{
    return m_terminals;
}

QPointF CircuitComponent::terminalScenePos(int index) const
{
    if (index < 0 || index >= m_terminals.size()) {
        return QPointF();
    }
    // 将本地坐标转换为场景坐标
    return mapToScene(m_terminals[index].localPos);
}

void CircuitComponent::updateTerminalPositions()
{
    for (auto& t : m_terminals) {
        t.scenePos = mapToScene(t.localPos);
    }
}


// 类型与标识
ComponentType CircuitComponent::componentType() const
{
    return m_type;
}

int CircuitComponent::componentId() const
{
    return m_componentId;
}

QString CircuitComponent::typeToString(ComponentType type)
{
    switch (type) {
    case ComponentType::PowerSupply:     return QString::fromUtf8("电源");
    case ComponentType::Switch_:         return QString::fromUtf8("开关");
    case ComponentType::SlidingRheostat: return QString::fromUtf8("滑动变阻器");
    case ComponentType::Voltmeter:       return QString::fromUtf8("电压表");
    case ComponentType::Ammeter:         return QString::fromUtf8("电流表");
    case ComponentType::LightBulb:       return QString::fromUtf8("小灯泡");
    default:                             return QString::fromUtf8("未知元器件");
    }
}


// 状态控制
bool CircuitComponent::isSelectedComponent() const
{
    return m_selectedComponent;
}

void CircuitComponent::setSelectedComponent(bool selected)
{
    m_selectedComponent = selected;
    update();   // 触发重绘
}

bool CircuitComponent::isConducting() const
{
    return true;    // 默认导通，开关类重写
}

// 数据显示
QVector<QPair<QString, QString>> CircuitComponent::displayData() const
{
    QVector<QPair<QString, QString>> data;
    data.append({QString::fromUtf8("类型"), typeToString(m_type)});
    data.append({QString::fromUtf8("电阻"), QString::number(m_resistance, 'f', 2) + QString::fromUtf8(" Ω")});
    data.append({QString::fromUtf8("电压降"), QString::number(m_voltageDrop, 'f', 2) + QString::fromUtf8(" V")});
    data.append({QString::fromUtf8("电流"), QString::number(m_current, 'f', 4) + QString::fromUtf8(" A")});
    return data;
}


// 交互事件
void CircuitComponent::hoverEnterEvent(QGraphicsSceneHoverEvent* event)
{
    Q_UNUSED(event);
    // 悬停时设置高亮光标
    setCursor(Qt::PointingHandCursor);
    update();
}

void CircuitComponent::hoverLeaveEvent(QGraphicsSceneHoverEvent* event)
{
    Q_UNUSED(event);
    setCursor(Qt::ArrowCursor);
    update();
}

void CircuitComponent::mousePressEvent(QGraphicsSceneMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        setSelectedComponent(true);
    }
    QGraphicsItem::mousePressEvent(event);
}
