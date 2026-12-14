#ifndef GridModel_h
#define GridModel_h

#include <vector>

struct GridPoint {
    double x;
    double y;
    bool selected;
};

class GridModel {
public:
    static const int Rows = 20;
    static const int Columns = 20;
    static const int Count = Rows * Columns;

    GridModel();
    void clear();
    void toggle(int index);
    void setSelected(int index, bool selected);
    const GridPoint& point(int index) const;
    GridPoint& point(int index);
    int countSelected() const;
    int findNearest(double x, double y, double threshold) const;
    double spacing() const;

private:
    std::vector<GridPoint> points_;
};

#endif
