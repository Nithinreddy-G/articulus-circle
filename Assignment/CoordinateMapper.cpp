#include "CoordinateMapper.h"

const double CoordinateMapper::LogicalSize = 400.0;

double CoordinateMapper::mouseToLogicalX(int mouseX, int viewportX, unsigned int viewportWidth) {
    if (viewportWidth == 0)
        return 0.0;
    return LogicalSize * static_cast<double>(mouseX - viewportX) /
           static_cast<double>(viewportWidth);
}

double CoordinateMapper::mouseToLogicalY(int mouseY, unsigned int windowHeight, int viewportY,
                                         unsigned int viewportHeight) {
    if (viewportHeight == 0)
        return 0.0;
    const double fromBottom = static_cast<double>(windowHeight) - mouseY - viewportY;
    return LogicalSize * fromBottom / static_cast<double>(viewportHeight);
}
