#include "MyCanvas.h"
#include <cstring>

int main(int argc, char** argv)
{
    MyCanvas::Mode mode = MyCanvas::Mode::Rasterization;
    const char* title = "Articulus - Problem 1: Circle Rasterization";
    if (argc > 1 && (std::strcmp(argv[1], "2") == 0 ||
                     std::strcmp(argv[1], "best-fit") == 0 ||
                     std::strcmp(argv[1], "p2") == 0)) {
        mode = MyCanvas::Mode::BestFit;
        title = "Articulus - Problem 2: Best-Fit Circle";
    }
    if (argc > 1 && (std::strcmp(argv[1], "1") == 0 ||
                     std::strcmp(argv[1], "2") == 0 ||
                     std::strcmp(argv[1], "best-fit") == 0 ||
                     std::strcmp(argv[1], "p2") == 0)) {
        argc = 1;
    }

    glutInit(&argc, argv);
    MyCanvas* canvas = new MyCanvas(mode);
    canvas->create(400, 400, title);
    glutMainLoop();
    return 0;
}
