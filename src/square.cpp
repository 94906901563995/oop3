#include <cmath>
#include "../include/square.h"

static inline Point vec(Point a, Point b) { return Point(b.x_ - a.x_, b.y_ - a.y_); }
static inline double len(Point v) { return std::sqrt(v.x_ * v.x_ + v.y_ * v.y_); }
static inline double dot(Point a, Point b) { return a.x_ * b.x_ + a.y_ * b.y_; }

Square::Square() : Rectangle() {}
Square::Square(Point p1, Point p2, Point p3, Point p4)
    : Rectangle(p1, p2, p3, p4) {}
Square::Square(const Square& other)
    : Rectangle(other) {}
Square::Square(Square&& other) noexcept
    : Rectangle(std::move(other)) {}
Square& Square::operator=(const Square& other) {
    if (this != &other) Rectangle::operator=(other);
    return *this;
}
Square& Square::operator=(Square&& other) noexcept {
    if (this != &other) Rectangle::operator=(std::move(other));
    return *this;
}

bool Square::operator==(const Square& other) const noexcept {
    const Rectangle& a = static_cast<const Rectangle&>(*this);
    const Rectangle& b = static_cast<const Rectangle&>(other);
    return a == b;
}

bool Square::is_square() const noexcept {
    const Point& p0 = this->points[0];
    const Point& p1 = this->points[1];
    const Point& p2 = this->points[2];
    const Point& p3 = this->points[3];
    const Point a = vec(p0, p1);
    const Point b = vec(p1, p2);
    const Point c = vec(p2, p3);
    const Point d = vec(p3, p0);
    const double la = len(a);
    const double lb = len(b);
    const double lc = len(c);
    const double ld = len(d);
    const bool right_angles = (dot(a, b) == 0.0) && (dot(b, c) == 0.0) && (dot(c, d) == 0.0) && (dot(d, a) == 0.0);
    const bool all_equal    = (la == lb) && (lb == lc) && (lc == ld);
    return right_angles && all_equal;
}

std::ostream& operator<<(std::ostream& os, const Square& s) {
    const Rectangle& r = static_cast<const Rectangle&>(s);
    os << r;
    return os;
}

std::istream& operator>>(std::istream& is, Square& s) {
    Rectangle& r = static_cast<Rectangle&>(s);
    is >> r;
    return is;
}
