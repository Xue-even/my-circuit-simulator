#ifndef POWERSUPPLY_H
#define POWERSUPPLY_H

#include "CircuitComponent.h"

class PowerSupply : public CircuitComponent
{
private:
    double m_internalResistance;
public:
    /**
    电动势 (V)，默认 6.0V
    内阻 (Ω)，默认 0.1Ω
    父 QGraphicsItem
     */
    explicit PowerSupply(double emf = 6.0, double intRes = 0.1,
                         QGraphicsItem* parent = nullptr);

    ~PowerSupply() override;

    //虚函数实现
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;
    QString componentName() const override;
    QString imagePath() const override;

    //电源特有属性
    double internalResistance() const;          ///< 获取内阻
    void setInternalResistance(double r);       ///< 设置内阻


    QVector<QPair<QString, QString>> displayData() const override;

};

#endif
