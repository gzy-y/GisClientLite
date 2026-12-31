#ifndef WEBPAGE_H
#define WEBPAGE_H

#include <QWebEnginePage>
#include <QObject>

class WebPage : public QWebEnginePage
{
    Q_OBJECT
public:
    explicit WebPage(QObject *parent = nullptr);


protected:
    //当点击后js会调用console.log函数，这个函数调用下面的虚函数
    void javaScriptConsoleMessage(
            JavaScriptConsoleMessageLevel level,
            const QString &Message,
            int lineNumber,
            const QString &sourceID) override;

};
#endif // WEBPAGE_H
