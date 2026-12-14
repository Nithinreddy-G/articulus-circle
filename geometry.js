export const CANVAS_SIZE = 400;
export const GRID_ROWS = 20;
export const GRID_COLUMNS = 20;
export const GRID_MARGIN = 40;
export const GRID_EXTENT = 320;
export const RASTER_TOLERANCE_SPACING = 0.45;
export const ANGULAR_BINS = 16;
const PIVOT_TOLERANCE = 1e-10;

export function createGrid() {
  const points = [];
  for (let row = 0; row < GRID_ROWS; row += 1) {
    for (let column = 0; column < GRID_COLUMNS; column += 1) {
      points.push({
        x: GRID_MARGIN + GRID_EXTENT * column / (GRID_COLUMNS - 1),
        y: GRID_MARGIN + GRID_EXTENT * row / (GRID_ROWS - 1),
        selected: false,
      });
    }
  }
  return points;
}

export function gridSpacing() {
  return GRID_EXTENT / (GRID_COLUMNS - 1);
}

export function findNearestPoint(points, x, y, threshold) {
  let nearest = -1;
  let nearestDistanceSquared = threshold * threshold;
  for (let index = 0; index < points.length; index += 1) {
    const dx = points[index].x - x;
    const dy = points[index].y - y;
    const distanceSquared = dx * dx + dy * dy;
    if (distanceSquared <= nearestDistanceSquared) {
      nearest = index;
      nearestDistanceSquared = distanceSquared;
    }
  }
  return nearest;
}

export function rasterizeCircle(points, centerX, centerY, radius) {
  if (![centerX, centerY, radius].every(Number.isFinite) || radius < 0) {
    return { pointIndices: [], innerRadius: null, outerRadius: null };
  }

  const angleStep = Math.PI * 2 / ANGULAR_BINS;
  const best = Array(ANGULAR_BINS).fill(null);
  const tolerance = RASTER_TOLERANCE_SPACING * gridSpacing();
  for (let index = 0; index < points.length; index += 1) {
    const dx = points[index].x - centerX;
    const dy = points[index].y - centerY;
    const distance = Math.hypot(dx, dy);
    const error = Math.abs(distance - radius);
    if (error > tolerance) continue;

    const angle = (Math.atan2(dy, dx) + Math.PI * 2) % (Math.PI * 2);
    const bin = Math.floor(angle / angleStep);
    if (best[bin] === null || error < best[bin].error) {
      best[bin] = { index, error, distance };
    }
  }

  const candidates = best.filter(Boolean);
  if (candidates.length === 0) {
    return { pointIndices: [], innerRadius: null, outerRadius: null };
  }
  const distances = candidates.map(candidate => candidate.distance);
  return {
    pointIndices: candidates.map(candidate => candidate.index),
    innerRadius: Math.min(...distances),
    outerRadius: Math.max(...distances),
  };
}

function solveLinearSystem(matrix) {
  const matrixScale = Math.max(...matrix.slice(0, 3).flatMap(row => row.slice(0, 3).map(Math.abs)));
  const pivotThreshold = PIVOT_TOLERANCE * Math.max(1, matrixScale);
  for (let column = 0; column < 3; column += 1) {
    let pivot = column;
    for (let row = column + 1; row < 3; row += 1) {
      if (Math.abs(matrix[row][column]) > Math.abs(matrix[pivot][column])) pivot = row;
    }
    if (Math.abs(matrix[pivot][column]) < pivotThreshold) return null;
    [matrix[column], matrix[pivot]] = [matrix[pivot], matrix[column]];

    const divisor = matrix[column][column];
    for (let k = column; k < 4; k += 1) matrix[column][k] /= divisor;
    for (let row = 0; row < 3; row += 1) {
      if (row === column) continue;
      const factor = matrix[row][column];
      for (let k = column; k < 4; k += 1) matrix[row][k] -= factor * matrix[column][k];
    }
  }
  return [matrix[0][3], matrix[1][3], matrix[2][3]];
}

export function fitCircle(inputPoints) {
  const unique = new Map();
  for (const point of inputPoints) {
    if (!Number.isFinite(point.x) || !Number.isFinite(point.y)) {
      return { valid: false, status: "Fit unavailable: non-finite point." };
    }
    unique.set(`${point.x},${point.y}`, point);
  }
  const points = [...unique.values()];
  if (points.length === 0) return { valid: false, status: "No points selected." };
  if (points.length < 4) {
    return { valid: false, status: "Select at least 4 distinct points." };
  }

  const centroidX = points.reduce((sum, point) => sum + point.x, 0) / points.length;
  const centroidY = points.reduce((sum, point) => sum + point.y, 0) / points.length;
  const matrix = Array.from({ length: 3 }, () => [0, 0, 0, 0]);
  for (const point of points) {
    const u = point.x - centroidX;
    const v = point.y - centroidY;
    const radiusSquared = u * u + v * v;
    matrix[0][0] += u * u;
    matrix[0][1] += u * v;
    matrix[0][2] += u;
    matrix[1][0] += u * v;
    matrix[1][1] += v * v;
    matrix[1][2] += v;
    matrix[2][0] += u;
    matrix[2][1] += v;
    matrix[2][2] += 1;
    matrix[0][3] -= u * radiusSquared;
    matrix[1][3] -= v * radiusSquared;
    matrix[2][3] -= radiusSquared;
  }

  const coefficients = solveLinearSystem(matrix);
  if (!coefficients) {
    return { valid: false, status: "Fit unavailable: singular or ill-conditioned points." };
  }
  const [a, b, c] = coefficients;
  const radiusSquared = (a * a + b * b) / 4 - c;
  if (!Number.isFinite(radiusSquared) || radiusSquared <= PIVOT_TOLERANCE) {
    return { valid: false, status: "Fit unavailable: invalid radius." };
  }
  const centerX = centroidX - a / 2;
  const centerY = centroidY - b / 2;
  const radius = Math.sqrt(radiusSquared);
  if (![centerX, centerY, radius].every(Number.isFinite)) {
    return { valid: false, status: "Fit unavailable: non-finite result." };
  }
  return { valid: true, centerX, centerY, radius, status: "Valid least-squares circle." };
}
