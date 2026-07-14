#ifndef AMMETER_H
#define AMMETER_H
#include "CircuitComponent.h"

class Ammeter : public CircuitComponent
{
private:
    double m_internalResistance;
public:
    /**
    内阻 (Ω)，默认 0.1Ω（理想电流表）
    父 QGraphicsItem
     */
    explicit Ammeter(double intRes = 0.1,
                     QGraphicsItem* parent = nullptr);

    ~Ammeter() override;

    // ---- 虚函数实现 ----
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;
    QString componentName() const override;
    QString imagePath() const override;

    // ---- 电流表特有属性 ----
    double measuredCurrent() const;             ///< 获取测量电流值
    double internalResistance() const;          ///< 获取内阻


    QVector<QPair<QString, QString>> displayData() const override;

};

#endif
