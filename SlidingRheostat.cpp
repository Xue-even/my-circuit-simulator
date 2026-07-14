#include "SlidingRheostat.h"

#include <QPainter>
#include <QGraphicsSceneWheelEvent>
#include <QtMath>


SlidingRheostat::SlidingRheostat(double minRes, double maxRes,
                                 double initRes, QGraphicsItem* parent)
    : CircuitComponent(ComponentType::SlidingRheostat, parent)
    , m_minResistance(minRes)
    , m_maxResistance(maxRes)
    , m_currentResistance(initRes)
{
    m_resistance = m_currentResistance;

    // 包围矩形 (宽120, 高60)
    m_boundingRect = QRectF(-60, -30, 120, 60);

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

SlidingRheostat::~SlidingRheostat()
{
}

void SlidingRheostat::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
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

    // 绘制锯齿形电阻符号 (zigzag)
    painter->setPen(QPen(Qt::black, 2));
    const int zigCount = 6;         // 锯齿数量
    const double zigWidth = 10.0;   // 锯齿宽度
    const double zigHeight = 10.0;  // 锯齿高度
    const double totalWidth = 80.0; // 电阻体总宽
    double startX = -40.0;

    // 左侧连接线
    painter->drawLine(-60, 0, startX, 0);

    // 绘制锯齿
    QPainterPath zigPath;
    zigPath.moveTo(startX, 0);
    double stepX = totalWidth / zigCount;
    for (int i = 0; i < zigCount; ++i) {
        double x = startX + stepX * i;
        zigPath.lineTo(x + stepX / 4, -zigHeight);
        zigPath.lineTo(x + stepX * 3 / 4, zigHeight);
        zigPath.lineTo(x + stepX, 0);
    }
    painter->drawPath(zigPath);

    // 右侧连接线
    painter->drawLine(startX + totalWidth, 0, 60, 0);

    // 绘制滑动箭头
    double ratio = sliderPosition();
    double arrowX = startX + ratio * totalWidth;
    painter->setPen(QPen(Qt::red, 2));
    painter->setBrush(QBrush(Qt::red));

    // 箭头线 (从上方指向电阻体)
    painter->drawLine(QPointF(arrowX, -25), QPointF(arrowX, -zigHeight - 2));

    // 箭头三角形
    QPolygonF arrowHead;
    arrowHead << QPointF(arrowX, -zigHeight - 2)
              << QPointF(arrowX - 5, -zigHeight - 10)
              << QPointF(arrowX + 5, -zigHeight - 10);
    painter->drawPolygon(arrowHead);

    // 标注电阻值
    painter->setPen(QPen(Qt::darkGreen, 1));
    QFont font = painter->font();
    font.setPointSize(8);
    painter->setFont(font);
    painter->drawText(-20, 25,
                      QString::fromUtf8("R=%1Ω").arg(m_currentResistance, 0, 'f', 1));

    // 端子连接点
    painter->setBrush(QBrush(Qt::black));
    painter->setPen(Qt::NoPen);
    painter->drawEllipse(QPointF(-60, 0), 4, 4);
    painter->drawEllipse(QPointF(60, 0), 4, 4);
}


QString SlidingRheostat::componentName() const
{
    return QString::fromUtf8("滑动变阻器");
}

QString SlidingRheostat::imagePath() const
{
    // 【图片路径】滑动变阻器图标 为了简约我们不插入图片 后续使用者可以根据下方需求插入图片 贴合路径要求即可
    // 文件位置: resources/images/rheostat.png
    // 建议64x64 像素, PNG 格式, 透明背景

    return QString::fromUtf8(":/images/rheostat.png");
}


// 滑动变阻器特有属性
double SlidingRheostat::minResistance() const { return m_minResistance; }
double SlidingRheostat::maxResistance() const { return m_maxResistance; }
double SlidingRheostat::currentResistance() const { return m_currentResistance; }

void SlidingRheostat::setMinResistance(double r)
{
    m_minResistance = r;
    if (m_currentResistance < m_minResistance) {
        setCurrentResistance(m_minResistance);
    }
}

void SlidingRheostat::setMaxResistance(double r)
{
    m_maxResistance = r;
    if (m_currentResistance > m_maxResistance) {
        setCurrentResistance(m_maxResistance);
    }
}

void SlidingRheostat::setCurrentResistance(double r)
{
    m_currentResistance = qBound(m_minResistance, r, m_maxResistance);
    m_resistance = m_currentResistance;
    update();
}

void SlidingRheostat::setSliderPosition(double ratio)
{
    ratio = qBound(0.0, ratio, 1.0);
    setCurrentResistance(m_minResistance + ratio * (m_maxResistance - m_minResistance));
}

double SlidingRheostat::sliderPosition() const
{
    if (qFuzzyCompare(m_maxResistance, m_minResistance)) {
        return 0.0;
    }
    return (m_currentResistance - m_minResistance) / (m_maxResistance - m_minResistance);
}

QVector<QPair<QString, QString>> SlidingRheostat::displayData() const
{
    auto data = CircuitComponent::displayData();
    data.prepend({QString::fromUtf8("当前电阻"),
                  QString::number(m_currentResistance, 'f', 2) + QString::fromUtf8(" Ω")});
    data.append({QString::fromUtf8("范围"),
                 QString::fromUtf8("%1~%2 Ω")
                     .arg(m_minResistance, 0, 'f', 1)
                     .arg(m_maxResistance, 0, 'f', 1)});
    return data;
}

void SlidingRheostat::wheelEvent(QGraphicsSceneWheelEvent* event)
{
    // 滚轮调节电阻值
    double delta = (event->delta() > 0 ? 1.0 : -1.0)
                   * (m_maxResistance - m_minResistance) * 0.05;
    setCurrentResistance(m_currentResistance + delta);
}
