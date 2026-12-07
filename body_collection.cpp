#include <math.h>
#include <iostream>
#include <numbers>
#include <climits>
#include <stdexcept>
#include <utility>
#include <cstddef>
#include "base.cpp"

class BodyCollection {
    Base3D** items_ = nullptr;
    size_t size_ = 0;
    size_t cap_ = 0;

    void grow() {
        size_t new_cap = (cap_ == 0) ? 2 : cap_ * 2;
        Base3D** next = new Base3D*[new_cap]{};
        for (size_t i = 0; i < size_; ++i) {
            next[i] = items_[i];
        }
        delete[] items_;
        items_ = next;
        cap_ = new_cap;
    }

public:
    BodyCollection() = default;

    void clear() {
        for (size_t i = 0; i < size_; ++i) {
            delete items_[i];
            items_[i] = nullptr;
        }
        size_ = 0;
    }

    ~BodyCollection() {
        clear();
        delete[] items_;
    }

    BodyCollection(const BodyCollection& other) : size_(other.size_), cap_(other.cap_) {
        items_ = (cap_ > 0) ? new Base3D*[cap_]{} : nullptr;
        for (size_t i = 0; i < size_; ++i) {
            items_[i] = other.items_[i] ? other.items_[i]->clone() : nullptr;
        }
    }

    BodyCollection& operator=(const BodyCollection& other) {
        if (this == &other) return *this;
        BodyCollection tmp(other);
        swap(tmp);
        return *this;
    }

    BodyCollection(BodyCollection&& other) noexcept
        : items_(other.items_), size_(other.size_), cap_(other.cap_) {
        other.items_ = nullptr;
        other.size_ = 0;
        other.cap_ = 0;
    }

    BodyCollection& operator=(BodyCollection&& other) noexcept {
        if (this == &other) return *this;
        clear();
        delete[] items_;
        items_ = other.items_;
        size_ = other.size_;
        cap_ = other.cap_;
        other.items_ = nullptr;
        other.size_ = 0;
        other.cap_ = 0;
        return *this;
    }

    void swap(BodyCollection& other) noexcept {
        std::swap(items_, other.items_);
        std::swap(size_, other.size_);
        std::swap(cap_, other.cap_);
    }

    void add(Base3D* body) {
        if (!body) return;
        if (size_ == cap_) grow();
        items_[size_++] = body;
    }

    size_t size() const { return size_; }

    Base3D* operator[](size_t i) { return items_[i]; }
    const Base3D* operator[](size_t i) const { return items_[i]; }

    double totalMetric() const {
        double sum = 0.0;
        for (size_t i = 0; i < size_; ++i) {
            if (items_[i]) sum += items_[i]->metric();
        }
        return sum;
    }
};