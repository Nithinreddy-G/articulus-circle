import test from "node:test";
import assert from "node:assert/strict";
import {
  createGrid,
  findNearestPoint,
  fitCircle,
  gridSpacing,
  rasterizeCircle,
} from "./geometry.js";

test("grid has 400 evenly spaced unselected points", () => {
  const points = createGrid();
  assert.equal(points.length, 400);
  assert.ok(points.every(point => !point.selected));
  assert.ok(Math.abs(points[1].x - points[0].x - gridSpacing()) < 1e-10);
  assert.ok(Math.abs(points[20].y - points[0].y - gridSpacing()) < 1e-10);
});

test("hit testing ignores empty space and chooses the nearest point", () => {
  const points = createGrid();
  assert.equal(findNearestPoint(points, 200, 200, gridSpacing() * 0.55), -1);
  assert.equal(findNearestPoint(points, points[0].x + 1, points[0].y, 10), 0);
});

test("rasterization selects a circumference band with bounded radii", () => {
  const points = createGrid();
  const result = rasterizeCircle(points, 200.3, 199.7, 100);
  assert.ok(result.pointIndices.length > 0);
  assert.ok(result.innerRadius <= result.outerRadius);
  assert.ok(result.pointIndices.length <= 16);
  assert.ok(result.pointIndices.every(index => index >= 0 && index < 400));
});

test("rasterization safely handles invalid and unmatched radii", () => {
  const points = createGrid();
  assert.equal(rasterizeCircle(points, 10, 10, -1).pointIndices.length, 0);
  assert.equal(rasterizeCircle(points, 10, 10, NaN).innerRadius, null);
});

test("least-squares fit recovers a known circle", () => {
  const result = fitCircle([
    { x: 8, y: 5 },
    { x: 2, y: 5 },
    { x: 5, y: 8 },
    { x: 5, y: 2 },
  ]);
  assert.equal(result.valid, true);
  assert.ok(Math.abs(result.centerX - 5) < 1e-9);
  assert.ok(Math.abs(result.centerY - 5) < 1e-9);
  assert.ok(Math.abs(result.radius - 3) < 1e-9);
});

test("fit rejects insufficient, duplicate, collinear, and non-finite input", () => {
  assert.equal(fitCircle([]).valid, false);
  assert.match(fitCircle([{ x: 0, y: 0 }, { x: 1, y: 0 }]).status, /4 distinct/);
  assert.equal(fitCircle([
    { x: 0, y: 0 }, { x: 1, y: 1 }, { x: 2, y: 2 }, { x: 3, y: 3 },
  ]).valid, false);
  assert.equal(fitCircle([
    { x: 0, y: 0 }, { x: 1, y: 1e-7 }, { x: 2, y: -1e-7 }, { x: 3, y: 0 },
  ]).valid, false);
  assert.equal(fitCircle([
    { x: 1, y: 1 }, { x: 1, y: 1 }, { x: 1, y: 1 }, { x: 1, y: 1 },
  ]).valid, false);
  assert.equal(fitCircle([
    { x: 0, y: 0 }, { x: 1, y: 0 }, { x: 0, y: 1 }, { x: Infinity, y: 1 },
  ]).valid, false);
});
