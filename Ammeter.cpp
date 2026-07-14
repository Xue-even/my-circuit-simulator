#include "Ammeter.h"

#include <QPainter>


Ammeter::Ammeter(double intRes, QGraphicsItem* parent)
    : CircuitComponent(ComponentType::Ammeter, parent)
    , m_internalResistance(intRes)
{
    m_resistance = m_internalResistance;

    // 包围矩形 (宽60, 高60，圆形表盘)
    m_boundingRect = QRectF(-30, -30, 60, 60);

    // 两个端子
    Terminal left, right;
    left.id = 0;
    left.localPos = QPointF(-30, 0);
    left.connectedWire = nullptr;

    right.id = 1;
    right.localPos = QPointF(30, 0);
    right.connectedWire = nullptr;

    m_terminals.append(left);
    m_terminals.append(right);
}

Ammeter::~Ammeter()
{
}

void Ammeter::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
                    QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing, true);

    // 选中高亮
    QPen borderPen = m_selectedComponent
                     ? QPen(Qt::blue, 2, Qt::DashLine)
                     : QPen(Qt::black, 2);
    painter->setPen(borderPen);

    // 绘制圆形表盘
    painter->setBrush(QBrush(QColor(255, 250, 240)));
    painter->drawEllipse(-22, -22, 44, 44);

    // 绘制 "A" 标记
    painter->setPen(QPen(Qt::darkRed, 2));
    QFont font = painter->font();
    font.setPointSize(14);
    font.setBold(true);
    painter->setFont(font);
    painter->drawText(QRectF(-12, -12, 24, 24), Qt::AlignCenter,
                      QString::fromUtf8("A"));

    // 绘制连接线
    painter->setPen(QPen(Qt::black, 2));
    painter->drawLine(-30, 0, -22, 0);
    painter->drawLine(22, 0, 30, 0);

    // 绘制端子连接点
    painter->setBrush(QBrush(Qt::black));
    painter->setPen(Qt::NoPen);
    painter->drawEllipse(QPointF(-30, 0), 4, 4);
    painter->drawEllipse(QPointF(30, 0), 4, 4);

    // 显示电流读数
    painter->setPen(QPen(Qt::red, 1));
    font.setPointSize(7);
    font.setBold(false);
    painter->setFont(font);
    painter->drawText(-20, 28,
                      QString::fromUtf8("%1A").arg(m_current, 0, 'f', 2));
}


QString Ammeter::componentName() const
{
    return QString::fromUtf8("电流表");
}

QString Ammeter::imagePath() const
{
    // 【图片路径】电流表图标 为了简约我们不插入图片 后续使用者可以根据下方需求插入图片 贴合路径要求即可
    // 文件位置: resources/images/ammeter.png
    // 建议64x64 像素, PNG 格式, 透明背景

    return QString::fromUtf8(":/images/ammeter.png");
}


// 电流表特有属性
double Ammeter::measuredCurrent() const
{
    return m_current;
}

double Ammeter::internalResistance() const
{
    return m_internalResistance;
}

QVector<QPair<QString, QString>> Ammeter::displayData() const
{
    QVector<QPair<QString, QString>> data;
    data.append({QString::fromUtf8("类型"), QString::fromUtf8("电流表")});
    data.append({QString::fromUtf8("电流读数"),
                 QString::number(m_current, 'f', 4) + QString::fromUtf8(" A")});
    data.append({QString::fromUtf8("内阻"),
                 QString::number(m_internalResistance, 'f', 2) + QString::fromUtf8(" Ω")});
    data.append({QString::fromUtf8("电压降"),
                 QString::number(m_voltageDrop, 'f', 4) + QString::fromUtf8(" V")});
    return data;
}
