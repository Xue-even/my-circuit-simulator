#include "CircuitEditor.h"
#include "CircuitScene.h"

#include <QGraphicsView>
#include <QToolBar>
#include <QDockWidget>
#include <QScrollArea>
#include <QGridLayout>
#include <QLabel>
#include <QTextEdit>
#include <QStatusBar>
#include <QMessageBox>
#include <QSplitter>
#include <QPixmap>
#include <QIcon>

CircuitEditor::CircuitEditor(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle(QString::fromUtf8("电路图组装 - 简易电路图生成器"));
    resize(1200, 800);

    initCanvas();
    initToolBar();
    initPropertyPanel();
    initStatusBar();

    //信号连接
    connect(m_scene, &CircuitScene::componentClicked,this, &CircuitEditor::onComponentClicked);
    connect(m_scene, &CircuitScene::circuitSolved,this, &CircuitEditor::onCircuitSolved);
}

CircuitEditor::~CircuitEditor()
{
}

//初始化工具栏
void CircuitEditor::initToolBar()
{
    m_toolBar = addToolBar(QString::fromUtf8("元器件工具栏"));
    m_toolBar->setMovable(false);
    m_toolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    m_toolBar->setIconSize(QSize(32, 32));

    // 【工具栏按钮图标路径说明】 为了简约我们不插入图片 后续使用者可以根据下方需求插入图片 贴合路径要求即可
    // 以下每个 createComponentAction 调用中，第二个参数为图标资源路径，格式 ":/images/xxx.png"
    // 对应的图片文件应放在 resources/images/ 目录下，并在 resources/resources.qrc 中注册

    //元器件按钮
    m_powerSupplyAction = createComponentAction(QString::fromUtf8("电源"),QString::fromUtf8(":/images/power_supply.png"),QString::fromUtf8("点击放置电源"));

    connect(m_powerSupplyAction, &QAction::triggered,this, &CircuitEditor::onPlacePowerSupply);
    m_toolBar->addAction(m_powerSupplyAction);

    m_switchAction = createComponentAction(QString::fromUtf8("开关"),QString::fromUtf8(":/images/switch.png"),QString::fromUtf8("点击放置开关"));

    connect(m_switchAction, &QAction::triggered,this, &CircuitEditor::onPlaceSwitch);
    m_toolBar->addAction(m_switchAction);

    m_rheostatAction = createComponentAction(QString::fromUtf8("滑动变阻器"),QString::fromUtf8(":/images/rheostat.png"),QString::fromUtf8("点击放置滑动变阻器"));

    connect(m_rheostatAction, &QAction::triggered,this, &CircuitEditor::onPlaceRheostat);
    m_toolBar->addAction(m_rheostatAction);

    m_voltmeterAction = createComponentAction(QString::fromUtf8("电压表"),QString::fromUtf8(":/images/voltmeter.png"),QString::fromUtf8("点击放置电压表"));

    connect(m_voltmeterAction, &QAction::triggered,this, &CircuitEditor::onPlaceVoltmeter);
    m_toolBar->addAction(m_voltmeterAction);

    m_ammeterAction = createComponentAction(QString::fromUtf8("电流表"),QString::fromUtf8(":/images/ammeter.png"),QString::fromUtf8("点击放置电流表"));

    connect(m_ammeterAction, &QAction::triggered,this, &CircuitEditor::onPlaceAmmeter);
    m_toolBar->addAction(m_ammeterAction);

    m_lightBulbAction = createComponentAction(QString::fromUtf8("小灯泡"),QString::fromUtf8(":/images/lightbulb.png"),QString::fromUtf8("点击放置小灯泡"));

    connect(m_lightBulbAction, &QAction::triggered,this, &CircuitEditor::onPlaceLightBulb);
    m_toolBar->addAction(m_lightBulbAction);

    m_toolBar->addSeparator();

    //操作模式按钮
    m_selectModeAction = createComponentAction(QString::fromUtf8("选择"),QString::fromUtf8(":/images/icon_select.png"),QString::fromUtf8("选择/移动元器件"));

    connect(m_selectModeAction, &QAction::triggered,this, &CircuitEditor::onSelectMode);
    m_toolBar->addAction(m_selectModeAction);

    m_wireModeAction = createComponentAction(QString::fromUtf8("连线"),QString::fromUtf8(":/images/icon_wire.png"),QString::fromUtf8("连接导线"));

    connect(m_wireModeAction, &QAction::triggered,this, &CircuitEditor::onWireMode);
    m_toolBar->addAction(m_wireModeAction);

    m_toolBar->addSeparator();

    //功能按钮
    m_solveAction = createComponentAction(QString::fromUtf8("求解"),QString::fromUtf8(":/images/icon_solve.png"),QString::fromUtf8("求解电路并验证规律"));

    connect(m_solveAction, &QAction::triggered,this, &CircuitEditor::onSolveCircuit);
    m_toolBar->addAction(m_solveAction);

    m_deleteAction = createComponentAction(QString::fromUtf8("删除"),QString::fromUtf8(":/images/icon_delete.png"),QString::fromUtf8("删除选中元素"));

    connect(m_deleteAction, &QAction::triggered,this, &CircuitEditor::onDeleteSelected);
    m_toolBar->addAction(m_deleteAction);

    m_toolBar->addSeparator();

    m_backAction = createComponentAction(QString::fromUtf8("返回"),QString::fromUtf8(":/images/icon_back.png"),QString::fromUtf8("返回主界面"));

    connect(m_backAction, &QAction::triggered,this, &CircuitEditor::onBackToMain);
    m_toolBar->addAction(m_backAction);
}

// 初始化画布
void CircuitEditor::initCanvas()
{
    m_scene = new CircuitScene(this);
    m_view = new QGraphicsView(m_scene, this);
    m_view->setRenderHint(QPainter::Antialiasing, true);
    m_view->setDragMode(QGraphicsView::NoDrag);
    m_view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    m_view->setViewportUpdateMode(QGraphicsView::FullViewportUpdate);

    // 支持滚轮缩放
    m_view->scale(1.0, 1.0);

    setCentralWidget(m_view);
}

// 初始化属性面板
void CircuitEditor::initPropertyPanel()
{
    m_propertyDock = new QDockWidget(QString::fromUtf8("元器件属性"), this);
    m_propertyDock->setAllowedAreas(Qt::RightDockWidgetArea);
    m_propertyDock->setFeatures(QDockWidget::DockWidgetMovable |QDockWidget::DockWidgetFloatable);

    // 属性面板内容
    m_propertyScroll = new QScrollArea(m_propertyDock);
    m_propertyContent = new QWidget(m_propertyScroll);
    m_propertyLayout = new QGridLayout(m_propertyContent);
    m_propertyLayout->setAlignment(Qt::AlignTop);
    m_propertyLayout->setSpacing(8);

    // 标题
    m_propertyTitle = new QLabel(QString::fromUtf8("点击元器件查看属性"), m_propertyContent);
    m_propertyTitle->setAlignment(Qt::AlignCenter);
    QFont titleFont;
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    m_propertyTitle->setFont(titleFont);
    m_propertyLayout->addWidget(m_propertyTitle, 0, 0, 1, 2);

    m_propertyContent->setLayout(m_propertyLayout);
    m_propertyScroll->setWidget(m_propertyContent);
    m_propertyScroll->setWidgetResizable(true);
    m_propertyDock->setWidget(m_propertyScroll);

    addDockWidget(Qt::RightDockWidgetArea, m_propertyDock);

    //验证结果面板
    m_resultDock = new QDockWidget(QString::fromUtf8("物理规律验证"), this);
    m_resultDock->setAllowedAreas(Qt::BottomDockWidgetArea | Qt::RightDockWidgetArea);
    m_resultDock->setFeatures(QDockWidget::DockWidgetMovable |QDockWidget::DockWidgetFloatable);

    m_resultText = new QTextEdit(m_resultDock);
    m_resultText->setReadOnly(true);
    m_resultText->setPlaceholderText(QString::fromUtf8("点击求解按钮验证电路规律..."));
    m_resultText->setMaximumHeight(200);
    m_resultDock->setWidget(m_resultText);

    addDockWidget(Qt::BottomDockWidgetArea, m_resultDock);
}

// 初始化状态栏
void CircuitEditor::initStatusBar()
{
    m_statusLabel = new QLabel(QString::fromUtf8("就绪 - 点击工具栏按钮放置元器件"), this);
    statusBar()->addWidget(m_statusLabel, 1);
}

// 工具栏槽函数
void CircuitEditor::onPlacePowerSupply()
{
    m_scene->setPlaceComponentType(ComponentType::PowerSupply);
    updateStatusTip(QString::fromUtf8("放置模式: 点击画布放置电源"));
}

void CircuitEditor::onPlaceSwitch()
{
    m_scene->setPlaceComponentType(ComponentType::Switch_);
    updateStatusTip(QString::fromUtf8("放置模式: 点击画布放置开关"));
}

void CircuitEditor::onPlaceRheostat()
{
    m_scene->setPlaceComponentType(ComponentType::SlidingRheostat);
    updateStatusTip(QString::fromUtf8("放置模式: 点击画布放置滑动变阻器"));
}

void CircuitEditor::onPlaceVoltmeter()
{
    m_scene->setPlaceComponentType(ComponentType::Voltmeter);
    updateStatusTip(QString::fromUtf8("放置模式: 点击画布放置电压表"));
}

void CircuitEditor::onPlaceAmmeter()
{
    m_scene->setPlaceComponentType(ComponentType::Ammeter);
    updateStatusTip(QString::fromUtf8("放置模式: 点击画布放置电流表"));
}

void CircuitEditor::onPlaceLightBulb()
{
    m_scene->setPlaceComponentType(ComponentType::LightBulb);
    updateStatusTip(QString::fromUtf8("放置模式: 点击画布放置小灯泡"));
}

void CircuitEditor::onWireMode()
{
    m_scene->setMode(OperationMode::WireConnect);
    updateStatusTip(QString::fromUtf8("连线模式: 依次点击两个端子连接导线, 点击空白处取消"));
}

void CircuitEditor::onSelectMode()
{
    m_scene->setMode(OperationMode::Select);
    updateStatusTip(QString::fromUtf8("选择模式: 点击选择元器件, 拖拽移动"));
}

void CircuitEditor::onSolveCircuit()
{
    updateStatusTip(QString::fromUtf8("正在求解电路..."));
    bool ok = m_scene->solveCircuit();

    if (ok) {
        // 显示验证结果
        auto results = m_scene->verificationResults();
        QString html;
        html += QString::fromUtf8("<h3>电路求解成功</h3>");
        if (!results.isEmpty())
        {
            html += QString::fromUtf8("<h4>物理规律验证结果:</h4>");
            html += QString::fromUtf8("<table border='1' cellpadding='4' cellspacing='0'>"
                                      "<tr><th>验证项目</th><th>结果</th></tr>");
            for (auto& pair : results)
            {
                html += QString::fromUtf8("<tr><td>%1</td><td>%2</td></tr>")
                            .arg(pair.first).arg(pair.second);
            }
            html += QString::fromUtf8("</table>");
        } else
        {
            html += QString::fromUtf8("<p>未检测到典型的串并联结构</p>");
        }
        m_resultText->setHtml(html);
    }
}

void CircuitEditor::onDeleteSelected()
{
    m_scene->deleteSelected();
    updateStatusTip(QString::fromUtf8("已删除选中元素"));
}

void CircuitEditor::onBackToMain()
{
    this->hide();
    if (parentWidget())
    {
        parentWidget()->show();
    }
}

// 元器件点击 → 更新属性面板
void CircuitEditor::onComponentClicked(QVector<QPair<QString, QString>> data)
{
    updatePropertyPanel(data);
}

// 电路求解完成
void CircuitEditor::onCircuitSolved(bool success, const QString& message)
{
    if (!success)
    {
        QMessageBox::warning(this,QString::fromUtf8("求解失败"), message);
        m_resultText->setPlainText(message);
    }
    updateStatusTip(message);
}

// 更新属性面板
void CircuitEditor::updatePropertyPanel(const QVector<QPair<QString, QString>>& data)
{
    QLayoutItem* item;
    while ((item = m_propertyLayout->takeAt(1)) != nullptr)
    {
        delete item->widget();
        delete item;
    }

    int row = 1;
    for (auto& pair : data)
    {
        QLabel* keyLabel = new QLabel(pair.first + QString::fromUtf8(":"));
        keyLabel->setStyleSheet("font-weight: bold; color: #2d3748;");
        QLabel* valueLabel = new QLabel(pair.second);
        valueLabel->setStyleSheet("color: #4a5568;");

        m_propertyLayout->addWidget(keyLabel, row, 0);
        m_propertyLayout->addWidget(valueLabel, row, 1);
        row++;
    }
}

// 更新状态栏
void CircuitEditor::updateStatusTip(const QString& tip)
{
    m_statusLabel->setText(tip);
}

// 创建工具栏 Action
QAction* CircuitEditor::createComponentAction(const QString& text,const QString& iconPath,const QString& tooltip)
{
    QAction* action = new QAction(text, this);
    action->setToolTip(tooltip);

    //尝试加载图标 如果图片不存在，按钮将只显示文字
    if (!iconPath.isEmpty())
    {
        QPixmap pixmap(iconPath);
        if (!pixmap.isNull()) {
            action->setIcon(QIcon(pixmap));
        }
    }

    return action;
}
