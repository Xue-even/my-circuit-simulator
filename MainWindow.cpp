#include "MainWindow.h"
#include "CircuitEditor.h"

#include <QApplication>
#include <QFont>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_circuitEditor(nullptr)
{
    initUI();
    applyStyles();
}

MainWindow::~MainWindow()
{
}

void MainWindow::initUI()
{
    // 设置窗口属性
    setWindowTitle(QString::fromUtf8("简易电路图生成器"));
    setFixedSize(1000, 800);
    setWindowFlags(windowFlags() & ~Qt::WindowMaximizeButtonHint);

    // 创建中央控件
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // 主垂直布局
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setSpacing(20);

    // 添加弹性空间（顶部）
    mainLayout->addStretch(3);

    // ---- 标题 ----
    m_titleLabel = new QLabel(QString::fromUtf8("简易电路图生成系统"), this);
    m_titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont;
    titleFont.setPointSize(30);
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    mainLayout->addWidget(m_titleLabel);

    // ---- 副标题 ----
    m_subtitleLabel = new QLabel(
        QString::fromUtf8("拖拽元器件 · 连接导线 · 验证电路规律"), this);
    m_subtitleLabel->setAlignment(Qt::AlignCenter);
    QFont subFont;
    subFont.setPointSize(12);
    m_subtitleLabel->setFont(subFont);
    m_subtitleLabel->setStyleSheet("color: #666666;");
    mainLayout->addWidget(m_subtitleLabel);

    //制作人
    m_maker = new QLabel(
        QString::fromUtf8(" 我们很高兴为你呈上这个作品 祝使用愉快！"), this);
    m_maker->setAlignment(Qt::AlignCenter);
    QFont maker;
    maker.setPointSize(12);
    m_maker->setFont(subFont);
    m_maker->setStyleSheet("color: #666666;");
    mainLayout->addWidget(m_maker);

    // 添加间距
    mainLayout->addSpacing(120);

    // ---- 按钮区域 ----
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setAlignment(Qt::AlignCenter);
    buttonLayout->setSpacing(120);

    m_startButton = new QPushButton(QString::fromUtf8("开  始"), this);
    m_startButton->setFixedSize(160, 50);
    m_startButton->setCursor(Qt::PointingHandCursor);
    buttonLayout->addWidget(m_startButton);

    m_exitButton = new QPushButton(QString::fromUtf8("退  出"), this);
    m_exitButton->setFixedSize(160, 50);
    m_exitButton->setCursor(Qt::PointingHandCursor);
    buttonLayout->addWidget(m_exitButton);

    mainLayout->addLayout(buttonLayout);

    // 添加弹性空间（底部）
    mainLayout->addStretch(4);

    // ---- 信号连接 ----
    connect(m_startButton, &QPushButton::clicked,
            this, &MainWindow::onStartClicked);
    connect(m_exitButton, &QPushButton::clicked,
            this, &MainWindow::onExitClicked);
}


void MainWindow::applyStyles()
{

    setStyleSheet(R"(
        QMainWindow {
            background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
                                        stop:0 #FFC0CB, stop:1 #FFFFFF);
        }
    )");

    m_titleLabel->setStyleSheet("color: #1a365d;");

    // 开始按钮样式
    // ================================================================
    // 【按钮图标】 为了简约，我们不插入图片，后续使用者可以根据下方需求插入图片，贴合路径要求即可
    // 如果需要为按钮添加图标，可将图片放在:
     //  resources/images/icon_start.png  (建议 32x32, PNG, 透明背景)
     //  resources/images/icon_exit.png    (建议 32x32, PNG, 透明背景)
    // 然后使用:
       m_startButton->setIcon(QIcon(":/images/icon_start.png"));
       m_exitButton->setIcon(QIcon(":/images/icon_exit.png"));
    // ================================================================
    m_startButton->setStyleSheet(R"(
        QPushButton {
            background-color: #FFC0CB;
            color: white;
            border: none;
            border-radius: 20px;
            font-size: 38px;
            font-weight: bold;
            padding: 10px 20px;
        }
        QPushButton:hover {
            background-color: #2c5282;
        }
        QPushButton:pressed {
            background-color: #1a365d;
        }
    )");

    // 退出按钮样式
    m_exitButton->setStyleSheet(R"(
        QPushButton {
            background-color: #D3D3D3;
            color: white;
            border: none;
            border-radius: 20px;
            font-size: 38px;
            font-weight: bold;
            padding: 10px 20px;
        }
        QPushButton:hover {
            background-color: #4a5568;
        }
        QPushButton:pressed {
            background-color: #2d3748;
        }
    )");
}

void MainWindow::onStartClicked()
{
    // 创建并显示电路编辑器
    if (!m_circuitEditor) {
        m_circuitEditor = new CircuitEditor(this);
    }
    m_circuitEditor->show();
    this->hide();
}

void MainWindow::onExitClicked()
{
    QApplication::quit();
}
