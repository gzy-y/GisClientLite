#include "mainwindow.h"
#include <QWebEngineView>
#include <QUrl>
#include <QWebChannel>
#include <QDebug>
#include <QAction>
#include <QStatusBar>
#include <QToolBar>
#include "bridge.h"
#include "webpage.h"

// 构造函数：创建地图页面、注册 QWebChannel，并连接 Bridge 的信号
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("GISClient-lite"));
    resize(1000, 700);

    // 创建网页视图并作为窗口中央控件
    auto *view = new QWebEngineView(this);
    setCentralWidget(view);

    // 使用自定义 WebPage，把 JS 的 console 输出转发到 Qt 日志
    auto *page = new WebPage(view);
    view->setPage(page);

    // 创建 QWebChannel，并把 Bridge 注册为网页可访问的 "bridge" 对象
    m_channel = new QWebChannel(this);
    m_bridge = new Bridge(this);
    m_channel->registerObject(QStringLiteral("bridge"), m_bridge);
    page->setWebChannel(m_channel);

    // 加载本地资源中的地图页面
    view->load(QUrl(QStringLiteral("qrc:/web/map.html")));

    // 地图点击后，在 C++ 日志和状态栏中显示经纬度
    connect(m_bridge, &Bridge::coordinateReceived, this,
            [this](double lng, double lat) {
                qDebug() << "[C++] handleMapClick" << lng << lat;
                statusBar()->showMessage(QString("lng=%1 lat=%2")
                    .arg(lng, 0, 'f', 6).arg(lat, 0, 'f', 6));
            });

    // 添加工具栏按钮，点击后通知网页清空所有点位
    auto *clearAction = addToolBar(QStringLiteral("点位"))->addAction(QStringLiteral("清空点位"));
    connect(clearAction, &QAction::triggered, m_bridge, &Bridge::requestClear);
}

// 析构函数：成员对象由 Qt 父子关系自动释放
MainWindow::~MainWindow()
{
}
