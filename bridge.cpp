#include "bridge.h"
#include <QDebug>

// 构造函数：初始化 QObject 基类，并将对象挂到父对象上
Bridge::Bridge(QObject *parent)
    : QObject(parent)
{
}

// 槽函数：处理网页地图点击，打印坐标、通知 C++ 侧，再让网页画点
void Bridge::handleMapClick(double lng, double lat)
{
    qDebug() << "[C++] handleMapClick" << lng << lat;

    emit coordinateReceived(lng, lat);

    // 读取当前编号，然后自增，保证每次点击得到的 id 都不重复
    int id = m_nextId;
    ++m_nextId;

    emit drawPoint(id, lng, lat);
}

// 槽函数：响应 Qt 的清空按钮，通知网页清空所有点位
void Bridge::requestClear()
{
    emit clearPoints();
}
