const canvas = document.getElementById("map");
const ctx = canvas.getContext("2d");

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

    //横线：11 条，y = 0, 96, 192, ..., 960
    for (let i = 0; i <= 10; i++) {
        const y = i * canvas.height / 10;
        ctx.beginPath();
        ctx.moveTo(0, y);
        ctx.lineTo(canvas.width, y);
        ctx.stroke();
    }
}

drawGrid();

canvas.addEventListener("click", function (event) {
    const rect = canvas.getBoundingClientRect();

    const x = event.clientX - rect.left;
    const y = event.clientY - rect.top;

    const lng = 113.0 + (x / canvas.width) * (113.2 - 113.0);
    const lat = 34.2 - (y / canvas.height) * (34.2 - 34.0);

    console.log(
        "[JS] click x=" + x +
        " y=" + y +
        " lng=" + lng.toFixed(6) +
        " lat=" + lat.toFixed(6)
    );
});