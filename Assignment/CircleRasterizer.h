#ifndef CircleRasterizer_h
#define CircleRasterizer_h

#include "GridModel.h"
#include <vector>

struct CircleResult {
    std::vector<int> pointIndices;
    bool hasInnerOuter;
    double innerRadius;
    double outerRadius;
};

class CircleRasterizer {
public:
    CircleResult rasterize(const GridModel& grid, double centerX, double centerY, double radius) const;
};

#endif
