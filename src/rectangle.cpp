#include <cmath>
#include "../include/rectangle.h"

static inline Point vec(Point a, Point b) { return Point(b.x_ - a.x_, b.y_ - a.y_); }
static inline double len(Point v) { return std::sqrt(v.x_ * v.x_ + v.y_ * v.y_); }
static inline double dot(Point a, Point b) { return a.x_ * b.x_ + a.y_ * b.y_; }

Rectangle::Rectangle() : points{Point(), Point(), Point(), Point()} {}
Rectangle::Rectangle(Point p1, Point p2, Point p3, Point p4) : points{p1, p2, p3, p4} {}
Rectangle::Rectangle(const Rectangle& o) : points{o.points[0], o.points[1], o.points[2], o.points[3]} {}
Rectangle::Rectangle(Rectangle&& o) noexcept : points{o.points[0], o.points[1], o.points[2], o.points[3]} {}
Rectangle& Rectangle::operator=(const Rectangle& o) {
    if (this != &o) for (int i = 0; i < 4; ++i) points[i] = o.points[i];
    return *this;
}
Rectangle& Rectangle::operator=(Rectangle&& o) noexcept {
    if (this != &o) for (int i = 0; i < 4; ++i) points[i] = o.points[i];
    return *this;
}

bool Rectangle::operator==(const Rectangle& other) const noexcept {
    for (int i = 0; i < 4; ++i) if (points[i] != other.points[i]) return false;
    return true;
}

Point Rectangle::get_center() const noexcept {
    double x = 0, y = 0; for (int i = 0; i < 4; ++i) { x += points[i].x_; y += points[i].y_; }
    return Point(x / 4.0, y / 4.0);
}

double Rectangle::length(Point v) noexcept { return std::sqrt(v.x_ * v.x_ + v.y_ * v.y_); }

bool Rectangle::is_rectangle() const noexcept {
    Point a = vec(points[0], points[1]);
    Point b = vec(points[1], points[2]);
    Point c = vec(points[2], points[3]);
    Point d = vec(points[3], points[0]);
    const bool right1  = (dot(a, b) == 0.0);
    const bool right2  = (dot(b, c) == 0.0);
    const bool opp_eq1 = (length(a) == length(c));
    const bool opp_eq2 = (length(b) == length(d));
    return right1 && right2 && opp_eq1 && opp_eq2;
}

double Rectangle::get_square() const noexcept {
    if (is_rectangle()) {
        const double ab = len(vec(points[0], points[1]));
        const double bc = len(vec(points[1], points[2]));
        return ab * bc;
    }
    double s = 0.0;
    for (int i = 0; i < 4; ++i) {
        const Point& p = points[i];
        const Point& q = points[(i + 1) % 4];
        s += p.x_ * q.y_ - q.x_ * p.y_;
    }
    return std::abs(s) * 0.5;
}

Rectangle::operator double() const noexcept { return get_square(); }

std::ostream& operator<<(std::ostream& os, const Rectangle& r) {
    for (int i = 0; i < 4; ++i) os << r.points[i] << (i + 1 == 4 ? "" : " ");
    return os;
}
std::istream& operator>>(std::istream& is, Rectangle& r) {
    for (int i = 0; i < 4; ++i) is >> r.points[i];
    return is;
}