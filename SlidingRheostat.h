#ifndef SLIDINGRHEOSTAT_H
#define SLIDINGRHEOSTAT_H

#include "CircuitComponent.h"

class SlidingRheostat : public CircuitComponent
{
private:
    double m_minResistance;
    double m_maxResistance;
    double m_currentResistance;
public:
    /**
     构造函数
     最小电阻 (Ω)，默认 0
     最大电阻 (Ω)，默认 50
     初始电阻 (Ω)，默认 25
     父 QGraphicsItem
     */
    explicit SlidingRheostat(double minRes = 0.0, double maxRes = 50.0,
                             double initRes = 25.0,
                             QGraphicsItem* parent = nullptr);

    ~SlidingRheostat() override;

    //虚函数实现
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;
    QString componentName() const override;
    QString imagePath() const override;

    //滑动变阻器特有属性
    double minResistance() const;               ///< 获取最小电阻
    double maxResistance() const;               ///< 获取最大电阻
    double currentResistance() const;           ///< 获取当前电阻值

    void setMinResistance(double r);            ///< 设置最小电阻
    void setMaxResistance(double r);            ///< 设置最大电阻
    void setCurrentResistance(double r);        ///< 设置当前电阻值

    /**
     通过比例 (0.0~1.0) 设置电阻值
     */
    void setSliderPosition(double ratio);

    /**
    获取当前滑动比例 (0.0~1.0)
     */
    double sliderPosition() const;


    QVector<QPair<QString, QString>> displayData() const override;

    /**
    鼠标滚轮调节电阻
     */
    void wheelEvent(QGraphicsSceneWheelEvent* event) override;


};

#endif
