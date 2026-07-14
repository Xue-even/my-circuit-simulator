#include "Switch.h"

#include <QPainter>
#include <QGraphicsSceneMouseEvent>

Switch::Switch(bool closed, QGraphicsItem* parent)
    : CircuitComponent(ComponentType::Switch_, parent)
    , m_isClosed(closed)
{
    // 闭合时电阻为0，断开时为无穷大
    m_resistance = m_isClosed ? 0.0 : 1e9;

    // 包围矩形
    m_boundingRect = QRectF(-60, -25, 120, 50);

    // 两个端子
    Terminal left, right;
    left.id = 0;
    left.localPos = QPointF(-60, 0);
    left.connectedWire = nullptr;

    right.id = 1;
    right.localPos = QPointF(60, 0);
    right.connectedWire = nullptr;

    m_terminals.append(left);
    m_terminals.append(right);
}

Switch::~Switch()
{
}

void Switch::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
                   QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing, true);

    if (m_selectedComponent) {
        painter->setPen(QPen(Qt::blue, 2, Qt::DashLine));
    } else {
        painter->setPen(QPen(Qt::black, 2));
    }

    // 绘制左侧端子线
    painter->drawLine(-60, 0, -30, 0);

    // 绘制右侧端子线
    painter->drawLine(30, 0, 60, 0);

    // 绘制端子圆点 (固定点)
    painter->setBrush(QBrush(Qt::black));
    painter->drawEllipse(QPointF(-30, 0), 4, 4);
    painter->drawEllipse(QPointF(30, 0), 4, 4);

    if (m_isClosed) {
        // 闭合状态：连接线
        painter->setPen(QPen(Qt::darkGreen, 2));
        painter->drawLine(-30, 0, 30, 0);
    } else {
        // 断开状态：倾斜的开关臂
        painter->setPen(QPen(Qt::red, 2));
        painter->drawLine(-30, 0, 20, -20);
    }

    // 标注状态
    painter->setPen(QPen(Qt::gray, 1));
    QFont font = painter->font();
    font.setPointSize(8);
    painter->setFont(font);
    QString stateText = m_isClosed ? QString::fromUtf8("闭合")
                                   : QString::fromUtf8("断开");
    painter->drawText(-15, 20, stateText);

    // 端子连接点
    painter->setBrush(QBrush(Qt::black));
    painter->setPen(Qt::NoPen);
    painter->drawEllipse(QPointF(-60, 0), 4, 4);
    painter->drawEllipse(QPointF(60, 0), 4, 4);
}

QString Switch::componentName() const
{
    return QString::fromUtf8("开关");
}

QString Switch::imagePath() const
{
    // 【图片路径】开关图标 为了简约我们不插入图片 后续使用者可以根据下方需求插入图片 贴合路径要求即可
    // 文件位置: resources/images/switch.png
    // 建议 64x64 像素, PNG 格式, 透明背景
    return QString::fromUtf8(":/images/switch.png");
}


// 开关特有属性
bool Switch::isClosed() const
{
    return m_isClosed;
}

void Switch::setClosed(bool closed)
{
    m_isClosed = closed;
    m_resistance = m_isClosed ? 0.0 : 1e9;
    update();
}

void Switch::toggle()
{
    setClosed(!m_isClosed);
}

bool Switch::isConducting() const
{
    return m_isClosed;
}

QVector<QPair<QString, QString>> Switch::displayData() const
{
    auto data = CircuitComponent::displayData();
    data.prepend({QString::fromUtf8("状态"),
                  m_isClosed ? QString::fromUtf8("闭合")
                             : QString::fromUtf8("断开")});
    return data;
}

void Switch::mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event)
{
    Q_UNUSED(event);
    toggle();   // 双击切换开关状态
}
