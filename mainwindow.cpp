#include "mainwindow.h"
#include <QWebEngineView>
#include <QUrl>
#include "webpage.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("GISClient-lite"));
    resize(1000, 700);

    auto *m_view = new QWebEngineView(this);
    setCentralWidget(m_view);

    auto *page = new WebPage(m_view);
    m_view->setPage(page);
    m_view->load(QUrl(QStringLiteral("qrc:/web/map.html")));

}

MainWindow::~MainWindow()
{
}

