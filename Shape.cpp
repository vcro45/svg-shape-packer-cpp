// Shape.cpp

#include "Shape.h"
#include <iostream>

// Rectangle's member functions

Rectangle::~Rectangle() {}

void Rectangle::draw() const {
    std::cout << "<rect x=\"" << position.x << "\" y=\"" << position.y << "\" width=\"" << width << "\" height=\"" << height << "\"/>" << std::endl;
}

bool Rectangle::overlaps(const Shape& shape) const {
    return shape.overlaps(*this);
}

bool Rectangle::overlaps(const Circle& circle) const {
    int closest_x = std::max(position.x, std::min(circle.center.x, position.x + width));
    int closest_y = std::max(position.y, std::min(circle.center.y, position.y + height));

    Point closest_point(closest_x, closest_y);
    Point circle_center = circle.center;
    Point diff = closest_point - circle_center;
    return diff.norm2() < circle.radius * circle.radius;
}

bool Rectangle::overlaps(const Rectangle& rectangle) const {
    return position.x < rectangle.position.x + rectangle.width &&
           position.x + width > rectangle.position.x &&
           position.y < rectangle.position.y + rectangle.height &&
           position.y + height > rectangle.position.y;
}

bool Rectangle::fits_in(const Rectangle& rectangle) const {
    return position.x >= 0 && position.y >= 0 &&
           position.x + width <= rectangle.width &&
           position.y + height <= rectangle.height;
}

// Circle's member functions

Circle::~Circle() {}

void Circle::draw() const {
    std::cout << "<circle cx=\"" << center.x << "\" cy=\"" << center.y << "\" r=\"" << radius << "\"/>" << std::endl;
}

bool Circle::overlaps(const Shape& shape) const {
    return shape.overlaps(*this);
}

bool Circle::overlaps(const Circle& circle) const {
    int dx = center.x - circle.center.x;
    int dy = center.y - circle.center.y;
    int distance_squared = dx * dx + dy * dy;
    int radius_sum = radius + circle.radius;
    return distance_squared < radius_sum * radius_sum;
}

bool Circle::overlaps(const Rectangle& rectangle) const {
    return rectangle.overlaps(*this);
}

bool Circle::fits_in(const Rectangle& rectangle) const {
    int x_max = center.x + radius;
    int x_min = center.x - radius;
    int y_max = center.y + radius;
    int y_min = center.y - radius;
    return x_min >= 0 && y_min >= 0 && x_max <= rectangle.width && y_max <= rectangle.height;
}

//END
