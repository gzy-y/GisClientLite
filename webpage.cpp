#include "webpage.h"
#include <QDebug>

WebPage::WebPage(QObject *parent)
    : QWebEnginePage{parent}
{

}

void WebPage::javaScriptConsoleMessage(
        JavaScriptConsoleMessageLevel level,
        const QString &Message,
        int lineNumber,
        const QString &sourceID){
    qDebug()<<"[js]"<<Message<<lineNumber<<sourceID;
};
