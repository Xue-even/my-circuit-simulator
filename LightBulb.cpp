#include "LightBulb.h"

#include <QPainter>
#include <QtMath>


LightBulb::LightBulb(double resistance, double ratedVoltage,
                     QGraphicsItem* parent)
    : CircuitComponent(ComponentType::LightBulb, parent)
    , m_ratedVoltage(ratedVoltage)
{
    m_resistance = resistance;

    // 包围矩形 (宽80, 高80)
    m_boundingRect = QRectF(-40, -40, 80, 80);

    // 两个端子
    Terminal left, right;
    left.id = 0;
    left.localPos = QPointF(-40, 0);
    left.connectedWire = nullptr;

    right.id = 1;
    right.localPos = QPointF(40, 0);
    right.connectedWire = nullptr;

    m_terminals.append(left);
    m_terminals.append(right);
}

LightBulb::~LightBulb()
{
}

void LightBulb::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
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

    // 根据亮度设置灯泡填充颜色
    double b = brightness();
    int glowAlpha = static_cast<int>(b * 200);
    QColor bulbColor(255, 255, 100 + static_cast<int>(b * 155), glowAlpha);

    // 绘制灯泡外圆 (玻璃泡)
    painter->setBrush(QBrush(bulbColor));
    painter->drawEllipse(-18, -25, 36, 36);

    // 绘制灯丝 (交叉线)
    painter->setPen(QPen(QColor(200, 150, 50, 100 + static_cast<int>(b * 155)), 1.5));
    painter->drawLine(-8, -15, 8, -5);
    painter->drawLine(-8, -5, 8, -15);

    // 绘制灯座 (矩形)
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QBrush(QColor(180, 180, 180)));
    painter->drawRect(-10, 11, 20, 12);

    // 绘制连接线
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(Qt::NoBrush);
    painter->drawLine(-40, 0, -10, 0);
    painter->drawLine(-10, 0, -10, 11);
    painter->drawLine(10, 11, 10, 0);
    painter->drawLine(10, 0, 40, 0);

    // 发光效果 (高亮度时)
    if (b > 0.3) {
        QRadialGradient glowEffect(0, -10, 30);
        QColor glowColor(255, 255, 200, static_cast<int>(b * 100));
        glowEffect.setColorAt(0, glowColor);
        glowEffect.setColorAt(1, QColor(255, 255, 200, 0));
        painter->setPen(Qt::NoPen);
        painter->setBrush(QBrush(glowEffect));
        painter->drawEllipse(-30, -35, 60, 50);
    }

    // 端子连接点
    painter->setBrush(QBrush(Qt::black));
    painter->setPen(Qt::NoPen);
    painter->drawEllipse(QPointF(-40, 0), 4, 4);
    painter->drawEllipse(QPointF(40, 0), 4, 4);
}


QString LightBulb::componentName() const
{
    return QString::fromUtf8("小灯泡");
}

QString LightBulb::imagePath() const
{
    // 【图片路径】小灯泡图标 为了简约我们不插入图片 后续使用者可以根据下方需求插入图片 贴合路径要求即可
    // 文件位置: resources/images/lightbulb.png
    // 建议 64x64 像素, PNG 格式, 透明背景
    return QString::fromUtf8(":/images/lightbulb.png");
}

// 灯泡特有属性
double LightBulb::ratedVoltage() const
{
    return m_ratedVoltage;
}

double LightBulb::ratedPower() const
{
    // P = U² / R
    return (m_ratedVoltage * m_ratedVoltage) / m_resistance;
}

double LightBulb::brightness() const
{
    // 亮度比例 = 实际功率 / 额定功率
    double ratedP = ratedPower();
    if (ratedP <= 0) return 0.0;
    double actualP = m_voltageDrop * m_current;
    return qBound(0.0, actualP / ratedP, 1.0);
}

void LightBulb::setRatedVoltage(double v)
{
    m_ratedVoltage = v;
}

QVector<QPair<QString, QString>> LightBulb::displayData() const
{
    auto data = CircuitComponent::displayData();
    data.append({QString::fromUtf8("额定电压"),
                 QString::number(m_ratedVoltage, 'f', 1) + QString::fromUtf8(" V")});
    data.append({QString::fromUtf8("额定功率"),
                 QString::number(ratedPower(), 'f', 2) + QString::fromUtf8(" W")});
    data.append({QString::fromUtf8("实际功率"),
                 QString::number(m_voltageDrop * m_current, 'f', 2) + QString::fromUtf8(" W")});
    data.append({QString::fromUtf8("亮度"),
                 QString::number(brightness() * 100, 'f', 1) + QString::fromUtf8("%")});
    return data;
}
