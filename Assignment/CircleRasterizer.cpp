#include "CircleRasterizer.h"
#include <algorithm>
#include <cmath>
#include <limits>

CircleResult CircleRasterizer::rasterize(const GridModel& grid, double centerX,
                                         double centerY, double radius) const {
    CircleResult result;
    result.hasInnerOuter = false;
    result.innerRadius = 0.0;
    result.outerRadius = 0.0;

    if (!std::isfinite(centerX) || !std::isfinite(centerY) ||
        !std::isfinite(radius) || radius < 0.0)
        return result;

    const double tolerance = 0.45 * grid.spacing();
    const double binAngle = 2.0 * 3.14159265358979323846 / 16.0;
    double bestError[16];
    int bestIndex[16];
    for (int i = 0; i < 16; ++i) {
        bestError[i] = std::numeric_limits<double>::infinity();
        bestIndex[i] = -1;
    }

    for (int i = 0; i < GridModel::Count; ++i) {
        const GridPoint& point = grid.point(i);
        const double dx = point.x - centerX;
        const double dy = point.y - centerY;
        const double distance = std::sqrt(dx * dx + dy * dy);
        const double error = std::abs(distance - radius);
        if (error <= tolerance) {
            double angle = std::atan2(dy, dx);
            if (angle < 0.0)
                angle += 2.0 * 3.14159265358979323846;
            int bin = static_cast<int>(std::floor(angle / binAngle)) % 16;
            if (error < bestError[bin]) {
                bestError[bin] = error;
                bestIndex[bin] = i;
            }
        }
    }

    double inner = std::numeric_limits<double>::infinity();
    double outer = 0.0;
    for (int i = 0; i < 16; ++i) {
        if (bestIndex[i] >= 0) {
            result.pointIndices.push_back(bestIndex[i]);
            const GridPoint& point = grid.point(bestIndex[i]);
            const double dx = point.x - centerX;
            const double dy = point.y - centerY;
            const double distance = std::sqrt(dx * dx + dy * dy);
            inner = std::min(inner, distance);
            outer = std::max(outer, distance);
        }
    }

    if (!result.pointIndices.empty()) {
        result.hasInnerOuter = true;
        result.innerRadius = inner;
        result.outerRadius = outer;
    }
    return result;
}
