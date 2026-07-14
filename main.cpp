#include "MainWindow.h"

#include <QApplication>
#include <QFont>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    // ---- 应用程序信息 ----
    app.setApplicationName(QString::fromUtf8("简易电路图的生成系统"));
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName(QString::fromUtf8("CircuitGenerator"));

    // ---- 全局字体设置 ----
    QFont font = app.font();
    font.setFamily("SimSun");
    font.setPointSize(10);
    app.setFont(font);

    // ---- 创建并显示主界面 ----
    // ================================================================
    // 【应用图标路径】 为了简约我们不插入图片 后续使用者可以根据下方需求插入图片 贴合路径要求即可
    // 应用窗口图标，建议放在 resources/images/icon_app.png
    // 尺寸: 256x256, PNG 格式, 透明背景
    // 设置方式:
       app.setWindowIcon(QIcon(":/images/icon_app.png"));
    // 或在 MainWindow 构造函数中:
    //   setWindowIcon(QIcon(":/images/icon_app.png"));
    // ================================================================

    MainWindow mainWindow;
    mainWindow.show();

    return app.exec();
}
