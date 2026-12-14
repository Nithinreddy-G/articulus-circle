import {
  CANVAS_SIZE,
  createGrid,
  findNearestPoint,
  fitCircle,
  gridSpacing,
  rasterizeCircle,
} from "./geometry.js";

const canvas = document.querySelector("#geometry");
const context = canvas.getContext("2d");
const status = document.querySelector("#status");
const modeRaster = document.querySelector("#mode-raster");
const modeFit = document.querySelector("#mode-fit");
const clearButton = document.querySelector("#clear");
const instructionTitle = document.querySelector("#instruction-title");
const instructionCopy = document.querySelector("#instruction-copy");
const keyHint = document.querySelector("#key-hint");
const points = createGrid();
let mode = "raster";
let dragging = false;
let center = null;
let radius = 0;
let rasterResult = null;
let fitResult = null;

function resizeCanvas() {
  const size = canvas.getBoundingClientRect().width;
  const pixelRatio = window.devicePixelRatio || 1;
  canvas.width = Math.round(size * pixelRatio);
  canvas.height = Math.round(size * pixelRatio);
  context.setTransform(pixelRatio * size / CANVAS_SIZE, 0, 0,
    pixelRatio * size / CANVAS_SIZE, 0, 0);
  draw();
}

function draw() {
  context.clearRect(0, 0, CANVAS_SIZE, CANVAS_SIZE);
  for (const point of points) {
    context.beginPath();
    context.arc(point.x, CANVAS_SIZE - point.y, 2.45, 0, Math.PI * 2);
    context.fillStyle = point.selected ? "#62a2ff" : "#7a8391";
    context.fill();
  }

  if (mode === "raster" && center && (dragging || rasterResult)) {
    if (!dragging && rasterResult) {
      drawCircle(center.x, center.y, radius, "#5d9fff", 2.7);
      if (rasterResult.innerRadius !== null) {
        drawCircle(center.x, center.y, rasterResult.innerRadius, "#ff6d74", 1.25);
        drawCircle(center.x, center.y, rasterResult.outerRadius, "#ff6d74", 1.25);
      }
    } else {
      drawCircle(center.x, center.y, radius, "#6da9ff", 1.6);
    }
  } else if (mode === "fit" && fitResult?.valid) {
    drawCircle(fitResult.centerX, fitResult.centerY, fitResult.radius, "#ff6d74", 2);
  }
}

function drawCircle(x, y, circleRadius, color, lineWidth) {
  context.beginPath();
  context.arc(x, CANVAS_SIZE - y, Math.max(0, circleRadius), 0, Math.PI * 2);
  context.strokeStyle = color;
  context.lineWidth = lineWidth;
  context.stroke();
}

function pointerPosition(event) {
  const bounds = canvas.getBoundingClientRect();
  return {
    x: CANVAS_SIZE * (event.clientX - bounds.left) / bounds.width,
    y: CANVAS_SIZE * (1 - (event.clientY - bounds.top) / bounds.height),
  };
}

function clearState() {
  for (const point of points) point.selected = false;
  center = null;
  radius = 0;
  rasterResult = null;
  fitResult = null;
  dragging = false;
  status.textContent = mode === "raster"
    ? "Drag on the grid to draw a circle."
    : "Selection cleared.";
  draw();
}

function setMode(nextMode) {
  mode = nextMode;
  clearState();
  const isRaster = mode === "raster";
  modeRaster.classList.toggle("active", isRaster);
  modeFit.classList.toggle("active", !isRaster);
  modeRaster.setAttribute("aria-selected", String(isRaster));
  modeFit.setAttribute("aria-selected", String(!isRaster));
  instructionTitle.textContent = isRaster ? "Draw a circle" : "Choose your points";
  instructionCopy.textContent = isRaster
    ? "Click and drag from any point to set the center and radius. Release to see the nearest grid points and their inner/outer circles."
    : "Click grid points to toggle them blue, then press G to calculate a least-squares circle. Press C to clear.";
  keyHint.textContent = isRaster ? "DRAG TO DRAW" : "G FITS · C CLEARS";
  status.textContent = isRaster
    ? "Drag on the grid to draw a circle."
    : "Select points, then press G to fit.";
  draw();
}

canvas.addEventListener("pointerdown", event => {
  if (event.button !== 0) return;
  event.preventDefault();
  const position = pointerPosition(event);
  if (mode === "raster") {
    for (const point of points) point.selected = false;
    rasterResult = null;
    fitResult = null;
    center = position;
    radius = 0;
    dragging = true;
    canvas.setPointerCapture(event.pointerId);
    status.textContent = "Drawing circle…";
  } else {
    const index = findNearestPoint(points, position.x, position.y, gridSpacing() * 0.55);
    if (index >= 0) {
      points[index].selected = !points[index].selected;
      fitResult = null;
      status.textContent = "Selection changed. Press G to fit.";
    } else {
      status.textContent = "No grid point near click.";
    }
  }
  draw();
});

canvas.addEventListener("pointermove", event => {
  if (mode !== "raster" || !dragging) return;
  const position = pointerPosition(event);
  radius = Math.hypot(position.x - center.x, position.y - center.y);
  draw();
});

function finishDrag(event) {
  if (!dragging) return;
  const position = pointerPosition(event);
  radius = Math.hypot(position.x - center.x, position.y - center.y);
  dragging = false;
  rasterResult = rasterizeCircle(points, center.x, center.y, radius);
  for (const index of rasterResult.pointIndices) points[index].selected = true;
  status.textContent = rasterResult.pointIndices.length
    ? `${rasterResult.pointIndices.length} circumference points selected.`
    : "No grid point met the radial tolerance.";
  draw();
}

canvas.addEventListener("pointerup", finishDrag);
canvas.addEventListener("pointercancel", finishDrag);

function calculateFit() {
  const selected = points.filter(point => point.selected);
  fitResult = fitCircle(selected);
  status.textContent = fitResult.status;
  draw();
}

modeRaster.addEventListener("click", () => setMode("raster"));
modeFit.addEventListener("click", () => setMode("fit"));
clearButton.addEventListener("click", clearState);
document.addEventListener("keydown", event => {
  if (mode !== "fit" || event.altKey || event.ctrlKey || event.metaKey) return;
  if (event.key.toLowerCase() === "g") calculateFit();
  if (event.key.toLowerCase() === "c") clearState();
});
window.addEventListener("resize", resizeCanvas);
resizeCanvas();
