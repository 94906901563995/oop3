#pragma once

#include "figure.h"

class Rectangle : public Figure {
    friend std::ostream& operator<<(std::ostream& os, const Rectangle& r);
    friend std::istream& operator>>(std::istream& is, Rectangle& r);
    friend class Square;
public:
    Rectangle();
    Rectangle(Point p1, Point p2, Point p3, Point p4);
    Rectangle(const Rectangle& other);
    Rectangle(Rectangle&& other) noexcept;
    Rectangle& operator=(const Rectangle& other);
    Rectangle& operator=(Rectangle&& other) noexcept;
    bool  operator==(const Rectangle& other) const noexcept;
    Point get_center() const noexcept override;
    explicit operator double() const noexcept override;
private:
    double get_square() const noexcept override;
    bool   is_rectangle() const noexcept;
    static double length(Point v) noexcept;
    Point points[4];
};