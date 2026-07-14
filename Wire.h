#ifndef WIRE_H
#define WIRE_H
#include <QGraphicsItem>
#include <QPainterPath>
#include <QPointF>

class CircuitComponent;



class Wire : public QGraphicsItem
{
private:

    QPainterPath computeManhattanPath(const QPointF& start, const QPointF& end) const;

    QRectF computeBoundingRect() const;

private:
    CircuitComponent* m_startComp;      ///< 起始元器件指针
    int               m_startTermIdx;   ///< 起始端子索引
    CircuitComponent* m_endComp;        ///< 终止元器件指针
    int               m_endTermIdx;     ///< 终止端子索引

    QPointF      m_startPoint;          ///< 起点场景坐标 (缓存)
    QPointF      m_endPoint;            ///< 终点场景坐标 (缓存)
    QPainterPath m_path;                ///< 当前绘制路径
    QRectF       m_boundingRect;        ///< 包围矩形 (缓存)

    bool         m_selected;            ///< 是否被选中
protected:
    /**
    鼠标悬停事件
     */
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;
public:

    /**
     构造函数
     startComp 起始元器件
     startTerm 起始端子索引
     endComp   终止元器件
     endTerm   终止端子索引
     parent    父 QGraphicsItem
     */
    explicit Wire(CircuitComponent* startComp, int startTerm,
                  CircuitComponent* endComp, int endTerm,
                  QGraphicsItem* parent = nullptr);

    ~Wire() override;


    QRectF boundingRect() const override;
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option,
               QWidget* widget) override;


    // 路径更新
    /**
     根据端子当前位置重新计算曼哈顿路径
     每当元器件移动时调用此方法更新导线形状
     */
    void updatePath();


    QPainterPath path() const;


    // 端子信息
    CircuitComponent* startComponent() const;   ///< 起始元器件
    int startTerminalIndex() const;             ///< 起始端子索引
    CircuitComponent* endComponent() const;     ///< 终止元器件
    int endTerminalIndex() const;               ///< 终止端子索引

    QPointF startPoint() const;                 ///< 起点场景坐标
    QPointF endPoint() const;                   ///< 终点场景坐标


    // 物理性质
    double resistance() const;                  ///< 导线电阻（默认 0Ω）


    void setSelectedWire(bool selected);
    bool isSelectedWire() const;


};
#endif
