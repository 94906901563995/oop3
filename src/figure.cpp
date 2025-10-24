#include "../include/figure.h"

FigureVector::FigureVector() : buf(nullptr), size_(0), cap(3), head(0) {
    buf = new Figure*[cap];
    for (int i = 0; i < cap; ++i) buf[i] = nullptr;
}

FigureVector::~FigureVector() {
    delete [] buf;
    buf = nullptr;
    size_ = cap = head = 0;
}

void FigureVector::resize(int new_cap) {
    Figure** tmp = new Figure*[new_cap];
    for (int i = 0; i < new_cap; ++i) tmp[i] = nullptr;
    for (int i = 0; i < size_; ++i) {
        int ind = (head + i) % cap;
        tmp[i] = buf[ind];
    }
    delete [] buf;
    buf = tmp;
    cap = new_cap;
    head = 0;
}

int FigureVector::size() const noexcept { return size_; }

void FigureVector::push_back(Figure* val) noexcept {
    if (size_ == cap) resize(cap * 2);
    int ind = (head + size_) % cap;
    buf[ind] = val;
    ++size_;
}

const Figure* FigureVector::get(int ind) const {
    if (ind >= 0 && ind < size_) {
        int real = (head + ind) % cap;
        return buf[real];
    }
    throw std::out_of_range("index out of range");
}

void FigureVector::remove(int ind) {
    if (ind < 0 || ind >= size_) throw std::invalid_argument("index out of range");
    Figure** tmp = new Figure*[cap];
    for (int i = 0; i < cap; ++i) tmp[i] = nullptr;
    for (int i = 0; i < ind; ++i) {
        int old_i = (head + i) % cap;
        tmp[i] = buf[old_i];
    }
    for (int i = ind; i < size_ - 1; ++i) {
        int old_i = (head + i + 1) % cap;
        tmp[i] = buf[old_i];
    }
    delete [] buf;
    buf = tmp;
    --size_;
    head = 0;
    if (size_ > 0 && size_ <= cap / 3) {
        int new_cap = (cap * 3) / 5;
        if (new_cap < 3) new_cap = 3;
        resize(new_cap);
    }
}
