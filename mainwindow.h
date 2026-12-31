#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class QWebChannel;
class Bridge;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // 构造函数：创建地图页面、QWebChannel 和 Bridge，并建立信号连接
    MainWindow(QWidget *parent = nullptr);

    // 析构函数：子对象由 Qt 的父子关系自动释放
    ~MainWindow();

private:
    // QWebChannel 对象：负责 C++ 与网页之间的通信
    QWebChannel *m_channel = nullptr;

    // Bridge 对象：提供 C++ 与 JS 交互的槽和信号
    Bridge *m_bridge = nullptr;
};
#endif // MAINWINDOW_H
