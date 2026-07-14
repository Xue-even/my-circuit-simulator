#ifndef VOLTMETER_H
#define VOLTMETER_H
#include "CircuitComponent.h"

class Voltmeter : public CircuitComponent
{
private:
    double m_internalResistance;
public:
    /**
     内阻 (Ω)，默认 10000Ω（理想电压表）
     父 QGraphicsItem
     */
    explicit Voltmeter(double intRes = 10000.0,
                       QGraphicsItem* parent = nullptr);

    ~Voltmeter() override;

    //虚函数实现
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;
    QString componentName() const override;
    QString imagePath() const override;

    //电压表特有属性
    double measuredVoltage() const;             ///< 获取测量电压值
    double internalResistance() const;          ///< 获取内阻


    QVector<QPair<QString, QString>> displayData() const override;

};

#endif
