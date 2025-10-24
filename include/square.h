#pragma once

#include "rectangle.h"

class Square : public Rectangle {
    friend std::ostream& operator<<(std::ostream& os, const Square& s);
    friend std::istream& operator>>(std::istream& is, Square& s);
public:
    Square();
    Square(Point p1, Point p2, Point p3, Point p4);
    Square(const Square& other);
    Square(Square&& other) noexcept;
    Square& operator=(const Square& other);
    Square& operator=(Square&& other) noexcept;
    bool operator==(const Square& other) const noexcept;
private:
    bool is_square() const noexcept;
};