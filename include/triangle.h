#pragma once

#include "figure.h"

class Triangle : public Figure {
    friend std::ostream& operator<<(std::ostream& os, const Triangle& t);
    friend std::istream& operator>>(std::istream& is, Triangle& t);
public:
    Triangle();
    Triangle(Point p1, Point p2, Point p3);
    Triangle(const Triangle& other);
    Triangle(Triangle&& other) noexcept;
    Triangle& operator=(const Triangle& other);
    Triangle& operator=(Triangle&& other) noexcept;
    bool operator==(const Triangle& other) const noexcept;
    Point get_center() const noexcept override;
    explicit operator double() const noexcept override;
private:
    double get_square() const noexcept override;
    Point points[3];
};

