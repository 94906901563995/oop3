#include "../include/point.h"

Point::Point() : x_(0.0), y_(0.0) {}
Point::Point(double x, double y) : x_(x), y_(y) {}
Point::Point(const Point& other) : x_(other.x_), y_(other.y_) {}

Point& Point::operator=(const Point& other) {
    if (this != &other) {
        x_ = other.x_;
        y_ = other.y_;
    }
    return *this;
}

Point operator+(const Point& a, const Point& b) {
    return Point(a.x_ + b.x_, a.y_ + b.y_);
}

Point operator-(const Point& a, const Point& b) {
    return Point(a.x_ - b.x_, a.y_ - b.y_);
}

bool operator==(const Point& a, const Point& b) {
    return a.x_ == b.x_ && a.y_ == b.y_;
}

bool operator!=(const Point& a, const Point& b) {
    return !(a == b);
}

std::istream& operator>>(std::istream& is, Point& p) {
    is >> p.x_ >> p.y_;
    return is;
}

std::ostream& operator<<(std::ostream& os, const Point& p) {
    os << "(" << p.x_ << ", " << p.y_ << ")";
    return os;
}