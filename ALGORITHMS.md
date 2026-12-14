# Algorithms

## Shared grid

`GridModel` creates 20 by 20 points in a fixed 320 by 320 logical region inside a 400 by 400 logical canvas. The spacing is computed as `320 / 19`, giving 400 unique, evenly spaced points. Selection is stored by index and is not tied to window dimensions.

## Coordinate mapping

`CoordinateMapper::mouseToLogicalX` maps GLUT window X to logical X. `mouseToLogicalY` flips GLUT's top-origin Y coordinate into logical bottom-origin Y:

```text
logicalX = 400 * mouseX / windowWidth
logicalY = 400 * (1 - mouseY / windowHeight)
```

Window resize changes only the mapping/projection; it does not move or renumber the logical grid.
The native window uses a centered square viewport (letterboxing the longer axis) to keep geometric circles circular. The browser canvas is always square and scales its logical drawing surface to its displayed size.

## Rasterization

For every grid point P:

1. Compute `d = hypot(P.x - centerX, P.y - centerY)`.
2. Compute `error = abs(d - radius)`.
3. Retain P if `error <= 0.45 * spacing`.
4. Place P into one of 16 angular bins and retain its bin's lowest-error point.

The angular bin step avoids a cluster of nearby points dominating the circumference representation. The tolerance is wide enough for the 20 by 20 grid but narrow enough to avoid a thick interior band.

For the result:

- Inner radius is `min(d)` across selected points.
- Outer radius is `max(d)` across selected points.

If no bin contains a qualifying point, no inner or outer circles are drawn and the original circle remains visible.

## Least-squares circle fitting

For each selected point `(x, y)`, shift to `(u=x-centroidX, v=y-centroidY)`. Solve:

```text
u^2 + v^2 + A*u + B*v + C = 0
```

The normal equations are assembled from:

```text
sum(u^2) A + sum(u*v) B + sum(u) C = -sum(u*r2)
sum(u*v) A + sum(v^2) B + sum(v) C = -sum(v*r2)
sum(u) A   + sum(v)   B + sum(1) C = -sum(r2)
```

Gaussian elimination uses partial pivoting and swaps the row with the largest absolute pivot. It rejects pivots below `1e-10` times the largest coefficient in the normal matrix. Then:

```text
centerX = centroidX - A/2
centerY = centroidY - B/2
radiusSquared = (A^2 + B^2)/4 - C
```

The fit is valid only when the radius squared is finite and greater than `1e-10`.

The browser demo implements the same grid, radial tolerance, angular sampling, and algebraic least-squares method in `web/geometry.js`, so the core behavior can be tested without a graphics or math dependency.
