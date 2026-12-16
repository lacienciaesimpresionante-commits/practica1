#include "Point2D.h"
#include <cmath>
#include <ostream>

double Point2D::distance(const Point2D &a, const Point2D &b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

bool Point2D::operator==(const Point2D &other) const {
    return x == other.x && y == other.y;
}

bool Point2D::operator!=(const Point2D &other) const {
    return x != other.x || y != other.y;
}

std::ostream& operator<<(std::ostream &out, const Point2D &p) {
    out << "(" << p.x << "," << p.y << ")";
    return out;
}
