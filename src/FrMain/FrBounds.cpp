#include "FrBounds.h"

#include <algorithm>

AcGePoint3d FrBounds::center() const { return min_ + (max_ - min_) * 0.5; }

double FrBounds::width() const { return max_.x - min_.x; }

double FrBounds::height() const { return max_.y - min_.y; }

bool FrBounds::contains(const AcGePoint3d& point) const {
    return point.x >= min_.x && point.x <= max_.x && point.y >= min_.y &&
           point.y <= max_.y;
}

bool FrBounds::intersects(const FrBounds& bounds) const {
    return min_.x <= bounds.max_.x && max_.x >= bounds.min_.x &&
           min_.y <= bounds.max_.y && max_.y >= bounds.min_.y &&
           min_.z <= bounds.max_.z && max_.z >= bounds.min_.z;
}

AcGePoint3d FrBounds::closestPoint(const AcGePoint3d& point) const {
    return {
        std::clamp(point.x,min_.x,max_.x),
        std::clamp(point.y,min_.y,max_.y),
        point.z
    };
}
