#pragma once

#include <iostream>

class Point {
    friend Point operator+(const Point& a, const Point& b);
    friend Point operator-(const Point& a, const Point& b);
    friend bool  operator==(const Point& a, const Point& b);
    friend bool  operator!=(const Point& a, const Point& b);
    friend std::istream& operator>>(std::istream& is, Point& p);
    friend std::ostream& operator<<(std::ostream& os, const Point& p);
public:
    Point();
    Point(double x, double y);
    Point(const Point& other);
    Point& operator=(const Point& other);
    double x_;
    double y_;
};