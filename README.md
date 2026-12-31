# GISClientLite

## 项目目标

学习 Qt/C++ 桌面客户端开发，先实现一个单机地图小项目。

## 当前功能

- QWebEngineView 加载 qrc 内的地图 HTML；
- Canvas 绘制网格；
- 点击画布，把像素坐标换算成经纬度；
- 自定义 QWebEnginePage 把 JS 的 console 日志输出到 Qt Application Output。

## 开发环境

- Qt 6.8.3 MSVC2022 64-bit
- Qt WebEngine
- CMake + Ninja
- Windows

## 构建和运行

1. 用 Qt Creator 打开 CMakeLists.txt；
2. 选择 Qt 6.8.3 MSVC2022 64-bit Kit；
3. 构建并运行。

## 下一步

- QWebChannel 实现 C++ 和 JS 双向通信；
- 点位增删和表格显示；
- SQLite 本地持久化。
