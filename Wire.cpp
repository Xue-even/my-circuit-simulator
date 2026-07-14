#include "Wire.h"
#include "CircuitComponent.h"

#include <QPainter>
#include <QGraphicsSceneHoverEvent>
#include <QGraphicsSceneMouseEvent>
#include <QStyleOptionGraphicsItem>
#include <QCursor>
#include <QtMath>


static const double WIRE_PEN_WIDTH    = 2.0;   ///< 导线绘制宽度
static const double WIRE_MARGIN       = 10.0;  ///< 包围矩形边距

Wire::Wire(CircuitComponent* startComp, int startTerm,
           CircuitComponent* endComp, int endTerm,
           QGraphicsItem* parent)
    : QGraphicsItem(parent)
    , m_startComp(startComp)
    , m_startTermIdx(startTerm)
    , m_endComp(endComp)
    , m_endTermIdx(endTerm)
    , m_selected(false)
{
    setAcceptHoverEvents(true);
    setFlag(ItemIsSelectable, true);
    setZValue(-1);  // 导线在元器件下方

    // 初始化端点坐标
    if (m_startComp) {
        m_startPoint = m_startComp->terminalScenePos(m_startTermIdx);
    }
    if (m_endComp) {
        m_endPoint = m_endComp->terminalScenePos(m_endTermIdx);
    }

    // 初始计算路径
    updatePath();
}

Wire::~Wire()
{
}

QRectF Wire::boundingRect() const
{
    return m_boundingRect;
}

void Wire::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
                 QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing, true);

    // 选中时蓝色高亮，否则深灰色
    if (m_selected) {
        painter->setPen(QPen(Qt::blue, WIRE_PEN_WIDTH + 1, Qt::DashLine));
    } else {
        painter->setPen(QPen(QColor(50, 50, 50), WIRE_PEN_WIDTH, Qt::SolidLine));
    }

    painter->setBrush(Qt::NoBrush);
    painter->drawPath(m_path);
}

void Wire::updatePath()
{
    prepareGeometryChange();

    // 重新获取端点坐标
    if (m_startComp) {
        m_startPoint = m_startComp->terminalScenePos(m_startTermIdx);
    }
    if (m_endComp) {
        m_endPoint = m_endComp->terminalScenePos(m_endTermIdx);
    }

    // 计算曼哈顿路径
    m_path = computeManhattanPath(m_startPoint, m_endPoint);

    // 更新包围矩形
    m_boundingRect = computeBoundingRect();
}

QPainterPath Wire::path() const
{
    return m_path;
}


CircuitComponent* Wire::startComponent() const { return m_startComp; }
int Wire::startTerminalIndex() const { return m_startTermIdx; }
CircuitComponent* Wire::endComponent() const { return m_endComp; }
int Wire::endTerminalIndex() const { return m_endTermIdx; }

QPointF Wire::startPoint() const { return m_startPoint; }
QPointF Wire::endPoint() const   { return m_endPoint; }


// 物理性质
double Wire::resistance() const
{
    return 0.0;
}


void Wire::setSelectedWire(bool selected)
{
    m_selected = selected;
    update();
}

bool Wire::isSelectedWire() const
{
    return m_selected;
}

//悬停

void Wire::hoverEnterEvent(QGraphicsSceneHoverEvent* event)
{
    Q_UNUSED(event);
    setCursor(QCursor(Qt::PointingHandCursor));
    update();
}

void Wire::hoverLeaveEvent(QGraphicsSceneHoverEvent* event)
{
    Q_UNUSED(event);
    setCursor(QCursor(Qt::ArrowCursor));
    update();
}

// 曼哈顿布线
QPainterPath Wire::computeManhattanPath(const QPointF& start, const QPointF& end) const
{
    QPainterPath path;
    path.moveTo(start);

    double sx = start.x();
    double sy = start.y();
    double ex = end.x();
    double ey = end.y();

    double dx = ex - sx;
    double dy = ey - sy;

    // 情况 1: 起止点相同
    if (qFuzzyIsNull(dx) && qFuzzyIsNull(dy)) {
        return path;
    }

    // 情况 2: y 坐标相同 → 水平直线
    if (qFuzzyIsNull(dy)) {
        path.lineTo(end);
        return path;
    }

    // 情况 3: x 坐标相同 → 垂直直线
    if (qFuzzyIsNull(dx)) {
        path.lineTo(end);
        return path;
    }

    // 情况 4: 一般情况 → 三段式曼哈顿路径
    // 水平段1 → 垂直段 → 水平段2
    double midX = (sx + ex) / 2.0;

    // 中间拐点
    QPointF midPoint1(midX, sy);    // 第一段水平终点
    QPointF midPoint2(midX, ey);    // 第二段水平起点

    path.lineTo(midPoint1);
    path.lineTo(midPoint2);
    path.lineTo(end);

    return path;
}

QRectF Wire::computeBoundingRect() const
{
    return m_path.boundingRect().adjusted(-WIRE_MARGIN, -WIRE_MARGIN,
                                           WIRE_MARGIN,  WIRE_MARGIN);
}
