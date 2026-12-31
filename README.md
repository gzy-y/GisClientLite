# GISClientLite

基于 Qt 6、C++17、QWebEngine 和 QWebChannel 的单机版 GIS 客户端练习项目。目标是以 [学长的 GISClient](https://github.com/xyhez/GISClient) 为学习对象，一步一步做出一个 Qt/C++ 桌面客户端：从地图点击拿到经纬度，到地图上新增点位，再到后面的表格、SQLite 持久化、网络通信。

当前进度：**阶段二（第 2 周）已完成**。

## 运行效果

![阶段二运行效果：三个带编号的红色点位](docs/stage2-three-points.png)

## 当前功能

- Qt Widgets 主窗口，中央区域嵌入 `QWebEngineView` 加载本地地图页面；
- 本地 `canvas` 绘制 10×10 网格，作为暂时替代真实地图的练习页面；
- 点击画布，把像素坐标换算成经纬度；
- 通过 `QWebChannel` 调用 C++ 的 `Bridge` 槽函数，把经纬度传给 C++；
- C++ 收到坐标后打印日志、更新状态栏，并分配递增的点位 id；
- C++ 发出 `drawPoint(id, lng, lat)` 信号，网页收到后在对应位置画出红点和 id；
- 工具栏“清空点位”按钮：C++ 发出 `clearPoints()`，网页清空所有点位并重绘网格；
- 自定义 `QWebEnginePage`：把 JS 的 `console.log` 输出转发到 Qt 的 Application Output，方便调试网页。

## 技术栈

- 语言：C++17、JavaScript、HTML/CSS
- GUI：Qt 6.8.3 Widgets
- 网页：Qt WebEngine（`QWebEngineView`、`QWebEnginePage`）
- C++ ↔ JS：Qt WebChannel（`QWebChannel`、`QWebEnginePage::setWebChannel`）
- 构建：CMake + Ninja，MSVC 2022 64-bit
- 平台：Windows 10/11

> 注意：Qt WebEngine 在 Windows 上需要 MSVC 工具链，不能使用 MinGW 套件。

## 目录结构

```text
GisClientLite/
├─ main.cpp                 # 程序入口
├─ mainwindow.h/.cpp        # 主窗口、QWebEngineView、QWebChannel、工具栏
├─ bridge.h/.cpp            # QWebChannel 桥接对象：槽、信号、点位编号
├─ webpage.h/.cpp           # 自定义 QWebEnginePage：转发 JS console 日志
├─ map.qrc                  # 把网页资源打包进程序
├─ web/
│  ├─ map.html              # 地图页面
│  ├─ map.js                # 点击坐标换算、QWebChannel 初始化、绘制点位
│  └─ qwebchannel.js        # Qt WebChannel 的 JS 端库
├─ docs/
│  └─ stage2-three-points.png
├─ README.md
└─ 开发日志.md               # 按步骤记录项目是怎么做出来的
```

## 核心数据流

### 新增点位

```text
点击画布（map.js）
  → 像素坐标换算成 lng / lat
  → bridge.handleMapClick(lng, lat)            [JS 调用 C++ 槽]
  → Bridge::handleMapClick
      ├─ emit coordinateReceived(lng, lat)     [通知 MainWindow]
      │    → qDebug 输出 + 状态栏显示
      └─ 分配 id，emit drawPoint(id, lng, lat) [通知网页]
           → JS 把点存入 points 数组
           → redraw()：清空画布 → 画网格 → 遍历 points 画标记
```

### 清空点位

```text
点击工具栏“清空点位”
  → Bridge::requestClear()                     [Qt 按钮触发槽]
  → emit clearPoints()                         [通知网页]
  → JS: points = [] → redraw()
```

这样分工的好处：**JS 负责感知输入和显示，C++ 负责决定数据和分配 id**。后面做表格、SQLite、服务端时，都以 C++ 中的数据为准。

## 构建和运行

### 环境要求

- Qt 6.8.3 MSVC2022 64-bit
- Qt WebEngine、Qt WebChannel
- Visual Studio Build Tools 2022（MSVC v143 + Windows SDK）
- CMake、Ninja（Qt Creator 自带）

### Qt Creator 步骤

1. 打开 Qt Creator，选择 `文件 → 打开文件或项目`，打开本目录的 `CMakeLists.txt`；
2. 选择 **Qt 6.8.3 MSVC2022 64-bit** 套件；
3. 完成 CMake 配置；
4. 构建并运行。

### 注意事项

- `map.js`、`map.html` 通过 qrc 打包进程序，修改网页代码后要**重新构建**才会生效；
- 如果在头文件里增加了类的成员变量，遇到奇怪的内存错误或崩溃，请执行一次**清理后重新构建**，避免旧的目标文件和新的头文件布局不一致；
- `qwebchannel.js` 是 Qt 提供的 JS 端库，不要从网上随意换版本；
- 程序依赖 Qt WebEngine，直接双击构建目录里的 exe 需要先部署 Qt 运行时（例如 `windeployqt`），或者在 Qt Creator 中运行。

## 当前限制

- 经纬度是画布线性映射出来的模拟范围（经度 113.0–113.2，纬度 34.0–34.2），还没有接入百度地图或真实 GPS；
- 点位只保存在 JS 的 `points` 数组和 `Bridge` 的 `m_nextId` 中，关闭程序后不会保存；
- 还没有点位表格、SQLite 数据库、服务端、登录注册、坐标转换、矩形区域等功能；
- 点位 id 目前由客户端 C++ 生成，接服务端后会调整为服务器返回 id。

## 开发过程

按阶段逐步完成，详细步骤、遇到的问题和验证结果见 [开发日志.md](开发日志.md)。

| 阶段 | 完成内容 | 结果 |
|---|---|---|
| 阶段一（第 1 周） | 配好 MSVC + Qt WebEngine 环境；创建 CMake 工程；`QWebEngineView` 加载本地网页；canvas 网格；点击打印经纬度 | 点击画布，Qt 输出 JS 日志和坐标 |
| 阶段二（第 2 周） | 引入 `qwebchannel.js`；新增 `Bridge`；在主窗口注册 `QWebChannel`；JS 初始化通道；C++ 接收点击并回传 `drawPoint`；画红点、显示 id；清空点位 | 点击生成点位，清空按钮生效，关闭程序不再出现栈破坏 |

## 下一步

1. 第 3 周：定义 C++ 点位结构，增加点位表格，实现添加、删除以及地图与表格同步；
2. 第 4 周：接入 SQLite，实现点位持久化和启动恢复；
3. 之后：登录注册、TCP + JSON 协议、心跳重连、最小服务端、MySQL，再进入 GISManager 管理端。
