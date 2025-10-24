#include <cmath>
#include "../include/triangle.h"

Triangle::Triangle() : points{Point(), Point(), Point()} {}
Triangle::Triangle(Point p1, Point p2, Point p3) : points{p1, p2, p3} {}
Triangle::Triangle(const Triangle& other)
    : points{other.points[0], other.points[1], other.points[2]} {}
Triangle::Triangle(Triangle&& other) noexcept
    : points{other.points[0], other.points[1], other.points[2]} {}
Triangle& Triangle::operator=(const Triangle& other) {
    if (this != &other)
        for (int i = 0; i < 3; ++i) points[i] = other.points[i];
    return *this;
}
Triangle& Triangle::operator=(Triangle&& other) noexcept {
    if (this != &other)
        for (int i = 0; i < 3; ++i) points[i] = other.points[i];
    return *this;
}

bool Triangle::operator==(const Triangle& other) const noexcept {
    for (int i = 0; i < 3; ++i)
        if (points[i] != other.points[i]) return false;
    return true;
}

Point Triangle::get_center() const noexcept {
    double x = 0.0, y = 0.0;
    for (int i = 0; i < 3; ++i) { x += points[i].x_; y += points[i].y_; }
    return Point(x / 3.0, y / 3.0);
}

double Triangle::get_square() const noexcept {
    auto dist = [](Point a, Point b) {
        const double dx = a.x_ - b.x_, dy = a.y_ - b.y_;
        return std::sqrt(dx*dx + dy*dy);
    };
    const double a = dist(points[0], points[1]);
    const double b = dist(points[1], points[2]);
    const double c = dist(points[0], points[2]);
    const double p = (a + b + c) / 2.0;
    const double v = p * (p - a) * (p - b) * (p - c);
    return v > 0.0 ? std::sqrt(v) : 0.0;
}

Triangle::operator double() const noexcept { return get_square(); }

std::ostream& operator<<(std::ostream& os, const Triangle& t) {
    for (int i = 0; i < 3; ++i)
        os << t.points[i] << (i == 2 ? "" : " ");
    return os;
}

std::istream& operator>>(std::istream& is, Triangle& t) {
    for (int i = 0; i < 3; ++i) is >> t.points[i];
    return is;
}
