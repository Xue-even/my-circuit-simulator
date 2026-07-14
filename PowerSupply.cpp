#include "PowerSupply.h"

#include <QPainter>
#include <QStyleOptionGraphicsItem>

PowerSupply::PowerSupply(double emf, double intRes, QGraphicsItem* parent)
    : CircuitComponent(ComponentType::PowerSupply, parent)
    , m_internalResistance(intRes)
{
    m_emf = emf;
    m_resistance = intRes;  // 电源的电阻等于内阻

    // 设置包围矩形 (宽120, 高60)
    m_boundingRect = QRectF(-60, -30, 120, 60);

    // 设置两个端子：左侧负极(-)、右侧正极(+)
    Terminal negTerm, posTerm;
    negTerm.id = 0;
    negTerm.localPos = QPointF(-60, 0);     // 左侧端子 —— 负极
    negTerm.connectedWire = nullptr;

    posTerm.id = 1;
    posTerm.localPos = QPointF(60, 0);      // 右侧端子 —— 正极
    posTerm.connectedWire = nullptr;

    m_terminals.append(negTerm);
    m_terminals.append(posTerm);
}

PowerSupply::~PowerSupply()
{
}
// 绘制
void PowerSupply::paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
                        QWidget* widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->setRenderHint(QPainter::Antialiasing, true);

    // 选中时绘制高亮边框
    if (m_selectedComponent) {
        painter->setPen(QPen(Qt::blue, 2, Qt::DashLine));
    } else {
        painter->setPen(QPen(Qt::black, 2));
    }

    // 绘制电源外框 (矩形)
    painter->setBrush(QBrush(QColor(255, 255, 220)));
    painter->drawRect(-50, -25, 100, 50);

    // 绘制长线 (正极) —— 右侧
    painter->setPen(QPen(Qt::black, 3));
    painter->drawLine(15, -18, 15, 18);

    // 绘制短线 (负极) —— 左侧
    painter->setPen(QPen(Qt::black, 2));
    painter->drawLine(-15, -10, -15, 10);

    // 标注 +/-
    painter->setPen(QPen(Qt::red, 2));
    QFont font = painter->font();
    font.setPointSize(10);
    font.setBold(true);
    painter->setFont(font);
    painter->drawText(20, -10, QString::fromUtf8("+"));
    painter->setPen(QPen(Qt::blue, 2));
    painter->drawText(-28, -10, QString::fromUtf8("-"));

    // 标注电动势数值
    painter->setPen(QPen(Qt::darkGreen, 1));
    font.setPointSize(8);
    font.setBold(false);
    painter->setFont(font);
    painter->drawText(-25, 20,
                      QString::fromUtf8("E=%1V").arg(m_emf, 0, 'f', 1));

    // 绘制端子连接点
    painter->setBrush(QBrush(Qt::black));
    painter->setPen(Qt::NoPen);
    painter->drawEllipse(QPointF(-60, 0), 4, 4);   // 负极端子
    painter->drawEllipse(QPointF(60, 0), 4, 4);     // 正极端子
}

QString PowerSupply::componentName() const
{
    return QString::fromUtf8("电源");
}

QString PowerSupply::imagePath() const
{
    // 【图片路径】电源图标 为了简约我们不插入图片 后续使用者可以根据下方需求插入图片 贴合路径要求即可
    // 文件位置: resources/images/power_supply.png
    // 建议64x64 像素, PNG 格式, 透明背景
    return QString::fromUtf8(":/images/power_supply.png");
}


// 电源特有属性
double PowerSupply::internalResistance() const
{
    return m_internalResistance;
}

void PowerSupply::setInternalResistance(double r)
{
    m_internalResistance = r;
    m_resistance = r;
}

QVector<QPair<QString, QString>> PowerSupply::displayData() const
{
    auto data = CircuitComponent::displayData();
    data.prepend({QString::fromUtf8("电动势"),
                  QString::number(m_emf, 'f', 2) + QString::fromUtf8(" V")});
    data.append({QString::fromUtf8("内阻"),
                 QString::number(m_internalResistance, 'f', 2) + QString::fromUtf8(" Ω")});
    return data;
}
