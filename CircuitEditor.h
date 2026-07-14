#ifndef CIRCUITEDITOR_H
#define CIRCUITEDITOR_H
#include <QMainWindow>
#include <QToolBar>
#include <QAction>
#include <QDockWidget>
#include <QTextEdit>
#include <QLabel>
#include <QScrollArea>
#include <QGridLayout>
#include <QPushButton>
#include <QComboBox>

class CircuitScene;
class QGraphicsView;

//电路编辑器主窗口
class CircuitEditor : public QMainWindow
{
    Q_OBJECT
private:
    //初始化工具栏
    void initToolBar();

    //初始化中央画布
    void initCanvas();

    //初始化右侧属性面板
    void initPropertyPanel();

    //初始化底部状态栏
    void initStatusBar();

    //更新属性面板内容
    void updatePropertyPanel(const QVector<QPair<QString, QString>>& data);

    //更新状态栏提示
    void updateStatusTip(const QString& tip);

    //创建元器件工具栏按钮的通用方法
    QAction* createComponentAction(const QString& text,
                                   const QString& iconPath,
                                   const QString& tooltip);

    //电路场景与图形视图
    CircuitScene*   m_scene;
    QGraphicsView*  m_view;

    //主工具栏
    QToolBar*       m_toolBar;

    //工具栏按钮Action
    QAction* m_powerSupplyAction;
    QAction* m_switchAction;
    QAction* m_rheostatAction;
    QAction* m_voltmeterAction;
    QAction* m_ammeterAction;
    QAction* m_lightBulbAction;

    QAction* m_wireModeAction;
    QAction* m_selectModeAction;
    QAction* m_solveAction;
    QAction* m_deleteAction;
    QAction* m_backAction;

    //右侧属性面板
    QDockWidget* m_propertyDock;
    QScrollArea* m_propertyScroll;
    QWidget* m_propertyContent;
    QGridLayout* m_propertyLayout;
    QLabel* m_propertyTitle;

    //底部验证结果
    QDockWidget* m_resultDock;
    QTextEdit* m_resultText;

    //状态栏
    QLabel* m_statusLabel;

public:
    explicit CircuitEditor(QWidget* parent = nullptr);
    ~CircuitEditor() override;

private slots:
    //放置电源
    void onPlacePowerSupply();

    //放置开关
    void onPlaceSwitch();

    //放置滑动变阻器
    void onPlaceRheostat();

    //放置电压表
    void onPlaceVoltmeter();

    //放置电流表
    void onPlaceAmmeter();

    //放置小灯泡
    void onPlaceLightBulb();

    //进入连线模式
    void onWireMode();

    //进入选择模式
    void onSelectMode();

    //求解电路
    void onSolveCircuit();

    //删除选中元素
    void onDeleteSelected();

    //返回主界面
    void onBackToMain();

    //元器件被点击，更新右侧属性面板
    void onComponentClicked(QVector<QPair<QString, QString>> data);

    //电路求解完成
    void onCircuitSolved(bool success, const QString& message);


};

#endif // CIRCUITEDITOR_H
