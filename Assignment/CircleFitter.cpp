#include "CircleFitter.h"
#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>
#include <set>

namespace {
bool solveGaussian(double matrix[3][4], double solution[3]) {
    double matrixScale = 0.0;
    for (int row = 0; row < 3; ++row)
        for (int column = 0; column < 3; ++column)
            matrixScale = std::max(matrixScale, std::abs(matrix[row][column]));
    const double pivotThreshold = 1e-10 * std::max(1.0, matrixScale);
    for (int column = 0; column < 3; ++column) {
        int pivot = column;
        for (int row = column + 1; row < 3; ++row)
            if (std::abs(matrix[row][column]) > std::abs(matrix[pivot][column]))
                pivot = row;
        if (std::abs(matrix[pivot][column]) < pivotThreshold)
            return false;
        if (pivot != column)
            for (int k = column; k < 4; ++k)
                std::swap(matrix[pivot][k], matrix[column][k]);
        const double pivotValue = matrix[column][column];
        for (int k = column; k < 4; ++k)
            matrix[column][k] /= pivotValue;
        for (int row = 0; row < 3; ++row) {
            if (row == column)
                continue;
            const double factor = matrix[row][column];
            for (int k = column; k < 4; ++k)
                matrix[row][k] -= factor * matrix[column][k];
        }
    }
    for (int i = 0; i < 3; ++i)
        solution[i] = matrix[i][3];
    return true;
}
}

CircleFit CircleFitter::fit(const GridModel& grid) const {
    CircleFit fit;
    fit.valid = false;
    fit.centerX = 0.0;
    fit.centerY = 0.0;
    fit.radius = 0.0;

    std::vector<const GridPoint*> points;
    std::set<unsigned long long> uniquePositions;
    for (int i = 0; i < GridModel::Count; ++i) {
        if (!grid.point(i).selected)
            continue;
        const GridPoint& point = grid.point(i);
        if (!std::isfinite(point.x) || !std::isfinite(point.y)) {
            fit.status = "Fit unavailable: non-finite point.";
            return fit;
        }
        unsigned long long key = static_cast<unsigned long long>(static_cast<int>(point.x * 1000.0)) * 1000003ULL +
                                 static_cast<unsigned long long>(static_cast<int>(point.y * 1000.0));
        if (uniquePositions.insert(key).second)
            points.push_back(&point);
    }

    if (points.empty()) {
        fit.status = "No points selected.";
        return fit;
    }
    if (points.size() < 4) {
        fit.status = "Select at least 4 non-collinear points.";
        return fit;
    }

    double centroidX = 0.0;
    double centroidY = 0.0;
    for (std::vector<const GridPoint*>::const_iterator it = points.begin(); it != points.end(); ++it) {
        centroidX += (*it)->x;
        centroidY += (*it)->y;
    }
    centroidX /= static_cast<double>(points.size());
    centroidY /= static_cast<double>(points.size());

    double minX = 1e300, maxX = -1e300, minY = 1e300, maxY = -1e300;
    for (std::vector<const GridPoint*>::const_iterator it = points.begin(); it != points.end(); ++it) {
        minX = std::min(minX, (*it)->x);
        maxX = std::max(maxX, (*it)->x);
        minY = std::min(minY, (*it)->y);
        maxY = std::max(maxY, (*it)->y);
    }
    if (std::abs(maxX - minX) < 1e-7 || std::abs(maxY - minY) < 1e-7) {
        fit.status = "Fit unavailable: insufficient geometric spread.";
        return fit;
    }

    double matrix[3][4] = {{0}};
    for (std::vector<const GridPoint*>::const_iterator it = points.begin(); it != points.end(); ++it) {
        const double u = (*it)->x - centroidX;
        const double v = (*it)->y - centroidY;
        const double r2 = u * u + v * v;
        matrix[0][0] += u * u;
        matrix[0][1] += u * v;
        matrix[0][2] += u;
        matrix[1][0] += u * v;
        matrix[1][1] += v * v;
        matrix[1][2] += v;
        matrix[2][0] += u;
        matrix[2][1] += v;
        matrix[2][2] += 1.0;
        matrix[0][3] -= u * r2;
        matrix[1][3] -= v * r2;
        matrix[2][3] -= r2;
    }

    double coefficients[3] = {0};
    if (!solveGaussian(matrix, coefficients)) {
        fit.status = "Fit unavailable: singular or ill-conditioned system.";
        return fit;
    }

    const double a = coefficients[0];
    const double b = coefficients[1];
    const double c = coefficients[2];
    const double radiusSquared = (a * a + b * b) * 0.25 - c;
    if (!std::isfinite(radiusSquared) || radiusSquared <= 1e-10) {
        fit.status = "Fit unavailable: invalid radius.";
        return fit;
    }

    fit.valid = true;
    fit.centerX = centroidX - 0.5 * a;
    fit.centerY = centroidY - 0.5 * b;
    fit.radius = std::sqrt(radiusSquared);
    if (!std::isfinite(fit.centerX) || !std::isfinite(fit.centerY) ||
        !std::isfinite(fit.radius)) {
        fit.valid = false;
        fit.status = "Fit unavailable: non-finite result.";
        return fit;
    }
    fit.status = "Valid least-squares circle.";
    return fit;
}
