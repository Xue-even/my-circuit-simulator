#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>

class CircuitEditor;

class MainWindow : public QMainWindow
{
    Q_OBJECT
private slots:
    void onStartClicked();
    void onExitClicked();

private:
    void initUI();

    void applyStyles();

    QLabel*      m_titleLabel;
    QLabel*      m_subtitleLabel;
    QLabel*      m_maker;
    QPushButton* m_startButton;
    QPushButton* m_exitButton;
    CircuitEditor* m_circuitEditor;
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

};

#endif
