#ifndef CIRCUITCOMPONENT_H
#define CIRCUITCOMPONENT_H

#include <QGraphicsItem>
#include <QPainter>
#include <QVector>
#include <QString>
#include <QPointF>
#include <QVariant>



class Wire;
class CircuitScene;


struct Terminal {
    int    id;              ///端子唯一编号
    QPointF localPos;       ///相对于元器件原点的本地坐标
    QPointF scenePos;       ///场景中的绝对坐标（由组件自动计算）
    Wire*  connectedWire;   ///当前连接的导线（ nullptr 表示未连接）

    Terminal()
        : id(-1), localPos(0, 0), scenePos(0, 0), connectedWire(nullptr) {}
};


enum class ComponentType {
    PowerSupply,
    Switch_,
    SlidingRheostat,
    Voltmeter,
    Ammeter,
    LightBulb
};

/**
 继承自 QGraphicsItem，提供：
 电气属性（电阻、电压降、电流）
 端子管理（连接点）
 绘制框架（子类重写 paint）
 交互支持（选中、拖拽、右键菜单）
 数据展示（点击显示数值）
 */
class CircuitComponent : public QGraphicsItem
{
private:
    static int s_nextId;  ///< 全局自增ID生成器
protected:
    // 保护成员
    ComponentType    m_type;              ///< 元器件类型
    int              m_componentId;       ///< 元器件唯一ID
    QRectF           m_boundingRect;      ///< 包围矩形

    double           m_resistance;        ///< 电阻值 (Ω)
    double           m_voltageDrop;       ///< 电压降 (V)
    double           m_current;           ///< 电流 (A)
    double           m_emf;               ///< 电动势 (V)（仅电源使用）

    QVector<Terminal> m_terminals;        ///< 端子列表
    bool             m_selectedComponent; ///< 是否被选中


    // 交互事件
    /**
     鼠标悬停进入事件 —— 高亮显示
     */
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;

    /**
     鼠标悬停离开事件 —— 取消高亮
     */
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;

    /**
     鼠标按下事件 —— 选中元器件
     */
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;


public:

    explicit CircuitComponent(ComponentType type, QGraphicsItem* parent = nullptr);

    virtual ~CircuitComponent();


    // 纯虚接口 —— 子类必须实现

    virtual void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
                       QWidget* widget) = 0;

    virtual QString componentName() const = 0;


    virtual QString imagePath() const = 0;

    QRectF boundingRect() const override;

    // 物理属性

    double resistance()  const;  ///< 获取电阻值 (Ω)
    double voltageDrop() const;  ///< 获取两端电压降 (V)
    double current()     const;  ///< 获取流过电流 (A)
    double emf()         const;  ///< 获取电动势 (V)（仅电源有效）

    void setResistance(double r);   ///< 设置电阻值
    void setVoltageDrop(double v);  ///< 设置电压降
    void setCurrent(double i);      ///< 设置电流


    // 端子管理
    int terminalCount() const;                     ///< 端子数量
    Terminal& terminal(int index);                 ///< 获取端子引用
    const Terminal& terminal(int index) const;     ///< 获取端子常量引用
    QVector<Terminal>& terminals();                ///< 获取端子列表

    QPointF terminalScenePos(int index) const;


    void updateTerminalPositions();


    ComponentType componentType() const;           ///< 获取元器件类型
    int componentId() const;                       ///< 获取元器件唯一ID


    static QString typeToString(ComponentType type);


    bool isSelectedComponent() const;              ///< 是否处于选中状态
    void setSelectedComponent(bool selected);       ///< 设置选中状态


    virtual bool isConducting() const;


    virtual QVector<QPair<QString, QString>> displayData() const;


};

#endif
