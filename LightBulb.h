#ifndef LIGHTBULB_H
#define LIGHTBULB_H
#include "CircuitComponent.h"

class LightBulb : public CircuitComponent
{
private:
    double m_ratedVoltage;
public:
    /**
     灯丝电阻 (Ω)，默认 10Ω
     额定电压 (V)，默认 6V
     父 QGraphicsItem
     */
    explicit LightBulb(double resistance = 10.0, double ratedVoltage = 6.0,
                       QGraphicsItem* parent = nullptr);

    ~LightBulb() override;

    //虚函数实现
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;
    QString componentName() const override;
    QString imagePath() const override;

    // 灯泡特有属性
    double ratedVoltage() const;                ///< 获取额定电压
    double ratedPower() const;                  ///< 获取额定功率
    double brightness() const;                  ///< 获取亮度比例 (0.0~1.0)

    void setRatedVoltage(double v);             ///< 设置额定电压


    QVector<QPair<QString, QString>> displayData() const override;

};
#endif

