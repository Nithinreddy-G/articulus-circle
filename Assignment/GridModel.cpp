#include "GridModel.h"
#include <cmath>
#include <limits>

GridModel::GridModel() : points_(Count) {
    const double margin = 40.0;
    const double extent = 320.0;
    for (int row = 0; row < Rows; ++row) {
        for (int column = 0; column < Columns; ++column) {
            const int index = row * Columns + column;
            points_[index].x = margin + extent * static_cast<double>(column) / (Columns - 1);
            points_[index].y = margin + extent * static_cast<double>(row) / (Rows - 1);
            points_[index].selected = false;
        }
    }
}

void GridModel::clear() {
    for (std::vector<GridPoint>::iterator it = points_.begin(); it != points_.end(); ++it)
        it->selected = false;
}

void GridModel::toggle(int index) {
    if (index >= 0 && index < Count)
        points_[index].selected = !points_[index].selected;
}

void GridModel::setSelected(int index, bool selected) {
    if (index >= 0 && index < Count)
        points_[index].selected = selected;
}

const GridPoint& GridModel::point(int index) const { return points_[index]; }
GridPoint& GridModel::point(int index) { return points_[index]; }

int GridModel::countSelected() const {
    int count = 0;
    for (int i = 0; i < Count; ++i)
        if (points_[i].selected)
            ++count;
    return count;
}

double GridModel::spacing() const { return 320.0 / (Columns - 1); }

int GridModel::findNearest(double x, double y, double threshold) const {
    int nearest = -1;
    double nearestDistanceSquared = threshold * threshold;
    for (int i = 0; i < Count; ++i) {
        const double dx = points_[i].x - x;
        const double dy = points_[i].y - y;
        const double distanceSquared = dx * dx + dy * dy;
        if (distanceSquared <= nearestDistanceSquared) {
            nearestDistanceSquared = distanceSquared;
            nearest = i;
        }
    }
    return nearest;
}
