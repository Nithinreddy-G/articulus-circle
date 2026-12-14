# Testing Report

## Environment

- Workspace: `C:\Users\user\OneDrive\Desktop\Articulus`
- Operating system: Windows
- Visual Studio: Visual Studio 18 Community, MSBuild 18.13.1, MSVC 14.52
- Windows SDK: not installed; `WindowsSDKDir` is undefined and no Windows Kits include directory is present
- GLUT starter dependencies: copied with the project
- Node.js: available

The native Debug|Win32 build was attempted using the installed compiler toolset override `/p:PlatformToolset=v145`. The compiler starts, but the build is blocked because the Windows SDK/UCRT headers are missing (`ctype.h` and `math.h` cannot be found). This install is not yet sufficient to produce or launch the native application. The Windows SDK installer attempt was cancelled by the installer (exit code `0x80070642`); no SDK was installed. No native build success or runtime pass is claimed.
The browser demo is live at https://nithinreddy-g.github.io/articulus-circle/ and https://web-gamma-lovat-23.vercel.app/. Both pages were exercised in the integrated browser. Source: https://github.com/Nithinreddy-G/articulus-circle.

## Source/build verification

| Check | Result | Notes |
|---|---|---|
| Starter project copied into workspace | Passed | Solution and project remain in `Articulus` |
| `Assignment.sln` and `.vcxproj` include new files | Passed, source-level | Project entries updated; native build blocked by missing SDK |
| Native Debug|Win32 build | Blocked | Visual Studio 18/MSVC 14.52 found; missing Windows SDK/UCRT headers |
| Motion callback forwarding | Implemented | `glutMotionFunc` and `onMouseMotion` added |
| Coordinate mapper and grid model | Implemented | Fixed 400 logical canvas; 400 grid points |
| Rasterizer and fitter separation | Implemented | Focused source/header modules |
| Optional ellipse | Not implemented | Mandatory problems prioritized |
| Browser geometry unit tests | Passed | `npm --prefix web test`; 6 tests passed |

## Problem 1 manual tests

| Test | Actual outcome | Required manual result |
|---|---|---|
| Launch, 400 gray points | Not executed: no C++ build toolchain/GLUT window available | Could not run in this environment |
| Small circle | Could not run | Launch with `Assignment.exe 1` |
| Large circle | Could not run | Launch with `Assignment.exe 1` |
| Center between grid points | Could not run | Verify center is mouse exact, not snapped |
| Circle passes between rows/columns | Could not run | Check selected circumference points |
| Zero/near-zero radius | Could not run | Verify no crash and safe empty/small result |
| Circle near edge | Could not run | Verify original circle remains visible |
| Second circle | Could not run | Verify previous circles/blue points disappear on drag-down |
| Resize and redraw | Could not run | Verify fixed logical grid remains aligned |
| Inner/outer radii | Could not run | Verify inner <= outer and both use exact center |

## Problem 2 manual tests

| Test | Actual outcome | Required manual result |
|---|---|---|
| Launch, 400 gray points | Could not run | Launch with `Assignment.exe 2` |
| Select/toggle point | Could not run | Click close to point |
| Empty-space click | Could not run | No point should change |
| G with no points | Could not run | Status: `No points selected.` |
| G with fewer than four points | Could not run | Status should explain minimum geometry |
| Approximately circular points | Could not run | Valid red fitted circle |
| Collinear points | Could not run | Rejected without crash |
| Repeated G | Could not run | Safe recomputation |
| C clears | Could not run | All points gray and fit removed |
| Lowercase g/c | Could not run | Same behavior as uppercase |
| Resize | Could not run | Selection and fit alignment preserved |

## Recommended Visual Studio verification command

After installing the Windows 10/11 SDK and C++ desktop components in Visual Studio Installer, run from a Visual Studio Developer Command Prompt:

```bat
msbuild Assignment.sln /t:Build /p:Configuration=Debug /p:Platform=Win32 /p:PlatformToolset=v145
```

Then launch each executable mode from the project output directory.

## Browser automated results

Command run: `npm --prefix web test`

| Test | Result |
|---|---|
| 400 evenly-spaced unselected grid points | Passed |
| Nearest-point hit test and empty-space rejection | Passed |
| Circumference selection and inner/outer radius ordering | Passed |
| Invalid radius handling | Passed |
| Known-circle least-squares recovery | Passed |
| Insufficient, duplicate, collinear, and non-finite fit input | Passed |

These are geometry unit tests, not a substitute for native GUI or hosted-browser interaction testing.

## Hosted browser interaction checks

| Test | Result | Actual outcome |
|---|---|---|
| Load hosted page and show initial grid | Passed | Page title and interactive canvas loaded; UI reports 400 grid points |
| Rasterize by dragging | Passed | Drag/release selected 16 circumference points and rendered the circle layers |
| Select four points and press lowercase `g` | Passed | Status displayed `Valid least-squares circle.` |
| Clear fit and reject empty-space click | Passed | `C` cleared selection; an empty click did not select a point |
| Resize browser to a narrow viewport and select | Passed | At 390 px viewport width, grid-point selection and empty-space rejection remained aligned |
| Vercel deployment | Passed | Production deployment reports READY; public page returns HTTP 200 and displays the interactive app |

Screenshots of the hosted browser results were captured during verification. Native Visual Studio screenshots remain unavailable because the C++ project could not be built/launched in this environment.
