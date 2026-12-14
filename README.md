# Articulus C++ Assignment

## Project overview

This Visual Studio C++/OpenGL/GLUT project implements the two mandatory Articulus problems:

1. Circle rasterization: drag to define an exact circle, then highlight grid points on the circumference.
2. Best-fit circle: click grid points to toggle selection, then calculate a least-squares circle.

The optional ellipse implementation is not included.

The repository also includes a dependency-free browser version of both problems in `web/`. Browse the [public GitHub repository](https://github.com/Nithinreddy-G/articulus-circle), the live [Vercel deployment](https://web-gamma-lovat-23.vercel.app/), or the [GitHub Pages deployment](https://nithinreddy-g.github.io/articulus-circle/).

## Requirements

- Windows
- Visual Studio 2013 or a newer Visual Studio installation with C++ desktop tools
- A Windows 10/11 SDK and UCRT headers installed through Visual Studio Installer
- Win32 configuration
- The supplied `glut32.dll`, `glut32.lib`, and `glut.h`

No external math or graphics library is used.

## Open, build, and run

1. Open `Assignment.sln` in Visual Studio.
2. Select `Debug|Win32` or `Release|Win32`.
3. Build the solution.
4. Run `Assignment.exe`.

Problem 1 is selected by default or explicitly with command-line argument `1`:

```text
Assignment.exe 1
```

Problem 2 is selected with `2`, `p2`, or `best-fit`:

```text
Assignment.exe 2
```

## Controls

### Problem 1

- Hold the left mouse button and drag: set the exact circle center and live radius.
- Release the left mouse button: rasterize and draw the original, inner, and outer circles.
- Start another left-button drag: clear the previous result and start a new circle.
- ESC: exit.

### Problem 2

- Left click near a grid point: toggle it gray/blue.
- `G` or `g`: fit the currently selected points.
- `C` or `c`: clear every selection and remove the fitted circle.
- ESC: exit.

Changing a selection clears the displayed fitted circle so the screen never shows a stale fit.

## Grid and coordinate mapping

The project uses a fixed logical coordinate size of 400 by 400. The grid contains exactly 20 rows and 20 columns, for 400 points, with 40 logical units of margin and 320 logical units of horizontal and vertical extent. Mouse coordinates are normalized from the window pixel size into logical coordinates. Logical Y is converted from GLUT's top-origin mouse position to the bottom-origin OpenGL logical coordinate system.

The fixed logical grid is projected into a centered square viewport with `gluOrtho2D`. Mouse conversion accounts for the viewport offset and GLUT's top-origin Y, preserving circle proportions and alignment even when the window is resized to a non-square shape.

## Circle rasterization rule

For each grid point, the rasterizer computes the Euclidean distance from the exact, unsnapped user center and the radial error `abs(distance - radius)`. A point is candidate only when its error is at most `0.45 * gridSpacing`, where the grid spacing is approximately `16.84` logical units. To prevent thick or one-sided clustering, the 360-degree angle around the center is divided into 16 bins and the lowest-error candidate in each bin is retained.

The original circle remains visible if no point qualifies. Otherwise the selected points are blue and the exact original circle is blue with a 3-pixel line width. The inner and outer circles are thin red circles whose radii are the minimum and maximum center-to-selected-point distances.

## Circle fitting

The fitter uses the algebraic circle equation:

```text
u^2 + v^2 + A*u + B*v + C = 0
```

Coordinates are shifted by the centroid to improve numerical conditioning. The least-squares normal equations are solved as a 3 by 3 system with Gaussian elimination and partial pivoting. A pivot smaller than `1e-10` times the largest normal-matrix coefficient is treated as singular or ill-conditioned.

The center is returned as `(centroidX - A/2, centroidY - B/2)`, and the radius is `sqrt((A^2 + B^2)/4 - C)`.

## Invalid input

The fit requires at least four distinct, selected, finite points with geometric spread. No fit is produced for fewer than four points, duplicate-only selections, collinear or nearly collinear points, singular systems, or non-positive radius squared. A short status message is shown instead.

The minimum geometry condition is a non-degenerate set spanning both axes; the implemented Gaussian-pivot and radius checks are conservative.

## Browser demo and automated tests

The no-dependency browser version is deployed at [web-gamma-lovat-23.vercel.app](https://web-gamma-lovat-23.vercel.app/) and [nithinreddy-g.github.io/articulus-circle](https://nithinreddy-g.github.io/articulus-circle/). The Vercel project is connected to this GitHub repository and uses `web/` as its root directory. Choose either mode using the tabs; rasterization uses click-drag and best-fit uses point clicks with `G`/`C` controls. The static site has no server-side service or external runtime dependency.

Run its geometry tests from the project root with:

```text
npm --prefix web test
```

The deployed site is served from the repository's `gh-pages` branch. Run the tests before publishing updated `web/` files.

## Non-Windows platforms

The supplied project is Windows/GLUT-specific. Building on another platform is not supported by the starter dependencies. A Windows Visual Studio build is the intended verification method.
