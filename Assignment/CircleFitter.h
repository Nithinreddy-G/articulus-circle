#ifndef CircleFitter_h
#define CircleFitter_h

#include "GridModel.h"
#include <string>

struct CircleFit {
    bool valid;
    double centerX;
    double centerY;
    double radius;
    std::string status;
};

class CircleFitter {
public:
    CircleFit fit(const GridModel& grid) const;
};

#endif
