#ifndef CIRCUITSCENE_H
#define CIRCUITSCENE_H
#include <QGraphicsScene>
#include <QVector>
#include "CircuitComponent.h"

class Wire;
class CircuitComponent;
class CircuitSolver;

enum class OperationMode
{
    Select,
    PlaceComponent,
    WireConnect
};

//电路场景类
class CircuitScene : public QGraphicsScene
{
    Q_OBJECT

private:
    //处理放置元器件模式的鼠标点击
    void handlePlaceComponent(QGraphicsSceneMouseEvent* event);

    //处理连线模式的鼠标点击
    void handleWireConnect(QGraphicsSceneMouseEvent* event);

    //处理选择模式的鼠标点击
    void handleSelect(QGraphicsSceneMouseEvent* event);

    //检测点击位置是否在某个端子附近
    bool findTerminalAt(const QPointF& pos,CircuitComponent*& comp, int& idx);

    //更新所有导线路径 (元器件移动后调用)
    void updateAllWires();

    //当前操作模式
    OperationMode m_mode;

    //待放置元器件类型
    ComponentType m_placeType;

    //所有元器件
    QVector<CircuitComponent*> m_components;
    //所有电线
    QVector<Wire*> m_wires;

    //连线状态
    bool m_isWiring;
    CircuitComponent* m_wireStartComp;
    int m_wireStartTerm;

    //求解器
    CircuitSolver* m_solver;

public:
    explicit CircuitScene(QObject* parent = nullptr);
    ~CircuitScene() override;

    //模式管理
    //获取当前模式
    OperationMode currentMode() const;

    //设置操作模式
    void setMode(OperationMode mode);

    //设置放置元器件类型
    void setPlaceComponentType(ComponentType type);

    //元器件管理
    QVector<CircuitComponent*> components() const;
    QVector<Wire*> wires() const;

    //在指定位置放置元器件
    CircuitComponent* placeComponent(ComponentType type, const QPointF& pos);

    //删除选中的元器件或导线
    void deleteSelected();

    //电路求解
    bool solveCircuit();

    //获取上次求解的验证结果
    QVector<QPair<QString, QString>> verificationResults() const;

protected:
    //鼠标事件
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;


signals:

    void componentClicked(QVector<QPair<QString, QString>> data);

    void circuitSolved(bool success, const QString& message);

};
#endif // CIRCUITSCENE_H
