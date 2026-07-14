#ifndef SWITCH_H
#define SWITCH_H

#include "CircuitComponent.h"

class Switch : public CircuitComponent
{
private:
    bool m_isClosed;
public:
    /**
    初始状态，默认断开(false)
    父 QGraphicsItem
     */
    explicit Switch(bool closed = false, QGraphicsItem* parent = nullptr);

    ~Switch() override;

    //虚函数实现
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;
    QString componentName() const override;
    QString imagePath() const override;

    //开关特有属性
    bool isClosed() const;                  ///< 是否闭合
    void setClosed(bool closed);            ///< 设置开关状态
    void toggle();                          ///< 切换开关状态


    bool isConducting() const override;

    QVector<QPair<QString, QString>> displayData() const override;

    /**
     双击切换开关状态
     */
    void mouseDoubleClickEvent(QGraphicsSceneMouseEvent* event) override;
};

#endif
