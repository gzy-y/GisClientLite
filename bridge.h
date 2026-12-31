#ifndef BRIDGE_H
#define BRIDGE_H

#include <QObject>

class Bridge : public QObject
{
    Q_OBJECT

public:
    // 构造函数：保存父对象，由父对象管理 Bridge 的生命周期
    explicit Bridge(QObject *parent = nullptr);

public slots:
    // 槽函数：接收网页地图点击的经纬度，通知 C++ 侧并让网页绘制点位
    void handleMapClick(double lng, double lat);

    // 槽函数：响应 Qt 界面的清空操作，通知网页清空所有点位
    void requestClear();

signals:
    // 信号：地图点击后通知 C++ 侧当前经纬度
    void coordinateReceived(double lng, double lat);

    // 信号：通知网页在指定经纬度绘制一个带 id 的点位
    void drawPoint(int id, double lng, double lat);

    // 信号：通知网页清空所有点位标记
    void clearPoints();

private:
    // 下一个点位使用的递增编号，从 1 开始
    int m_nextId = 1;
};

#endif // BRIDGE_H
