#pragma once

#include <iostream>
#include <stdexcept>
#include "point.h"

class Figure {
public:
    Figure() = default;
    virtual Point  get_center() const noexcept = 0;
    virtual explicit operator double() const noexcept = 0;
    virtual ~Figure() = default;
private:
    virtual double get_square() const noexcept = 0;
};

class FigureVector {
public:
    FigureVector();
    void resize(int new_cap);
    int  size() const noexcept;
    void push_back(Figure* val) noexcept;
    const Figure* get(int ind) const;
    void remove(int ind);
    ~FigureVector();
private:
    Figure** buf;
    int size_;
    int cap;
    int head;
};