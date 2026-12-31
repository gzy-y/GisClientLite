const canvas = document.getElementById("map");
const ctx = canvas.getContext("2d");
// 地图经度、纬度范围，与点击时的换算保持一致
const LNG_MIN = 113.0;
const LNG_MAX = 113.2;
const LAT_MIN = 34.0;
const LAT_MAX = 34.2;
let bridge = null;
let points = [];

// 在画布上绘制 10×10 的网格
function drawGrid() {
    ctx.strokeStyle = "#cbd5e1";
    ctx.lineWidth = 1;

    // 竖线：11 条，x = 0, 96, 192, ..., 960
    for (let i = 0; i <= 10; i++) {
        const x = i * canvas.width / 10;

        ctx.beginPath();
        ctx.moveTo(x, 0);
        ctx.lineTo(x, canvas.height);
        ctx.stroke();
    }

    // 横线：11 条，y = 0, 60, 120, ..., 600
    for (let i = 0; i <= 10; i++) {
        const y = i * canvas.height / 10;
        ctx.beginPath();
        ctx.moveTo(0, y);
        ctx.lineTo(canvas.width, y);
        ctx.stroke();
    }
}

redraw();

// 初始化 QWebChannel，并监听 C++ 发来的信号
new QWebChannel(qt.webChannelTransport, function (channel) {
    bridge = channel.objects.bridge;

    bridge.drawPoint.connect(function (id, lng, lat) {
        points.push({ id: id, lng: lng, lat: lat });
        redraw();
    });

    bridge.clearPoints.connect(function () {
        points = [];
        redraw();
    });

    console.log("[JS] channel ready");
});

// 点击画布：把像素坐标换算成经纬度，再调用 C++ 的槽函数
canvas.addEventListener("click", function (event) {
    const rect = canvas.getBoundingClientRect();

    const x = event.clientX - rect.left;
    const y = event.clientY - rect.top;

    const lng = LNG_MIN + (x / canvas.width) * (LNG_MAX - LNG_MIN);
    const lat = LAT_MAX - (y / canvas.height) * (LAT_MAX - LAT_MIN);

    console.log(
        "[JS] click x=" + x +
        " y=" + y +
        " lng=" + lng.toFixed(6) +
        " lat=" + lat.toFixed(6)
    );
    if (!bridge) {
        console.warn("bridge not ready");
        return;
    }
    bridge.handleMapClick(lng, lat);
});

// 把经纬度换算成画布上的像素坐标
function toCanvas(lng, lat) {
    return {
        x: (lng - LNG_MIN) / (LNG_MAX - LNG_MIN) * canvas.width,
        y: (LAT_MAX - lat) / (LAT_MAX - LAT_MIN) * canvas.height
    };
}

// 在画布上画一个带编号的点位标记
function drawMarker(point) {
    const pos = toCanvas(point.lng, point.lat);

    ctx.beginPath();
    ctx.arc(pos.x, pos.y, 5, 0, Math.PI * 2);
    ctx.fillStyle = "#e11d48";
    ctx.fill();

    ctx.font = "12px sans-serif";
    ctx.fillStyle = "#111827";
    ctx.fillText(String(point.id), pos.x + 8, pos.y - 8);
}

// 清空画布，重新绘制网格和全部点位
function redraw() {
    ctx.clearRect(0, 0, canvas.width, canvas.height);
    drawGrid();

    for (const point of points) {
        drawMarker(point);
    }
}
