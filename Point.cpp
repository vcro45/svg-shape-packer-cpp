// Point.cpp

#include "Point.h"
#include<iostream>

// Addition operator
Point Point::operator+(const Point& rhs) const {
    return Point(x + rhs.x, y + rhs.y);
}
// Subtraction operator
Point Point::operator-(const Point& rhs) const {
    return Point(x - rhs.x, y - rhs.y);
}
// Insertion operator
std::ostream& operator<<(std::ostream& os, const Point& p) {
    os << "(" << p.x << "," << p.y << ")";
    return os;
}
// Extraction operator
std::istream& operator>>(std::istream& is, Point& p) {
    is >> p.x >> p.y;
    return is;
}

//END
