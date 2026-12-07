#include <math.h>
#include <iostream>
#include <numbers>
#include <climits>
#include <stdexcept>
#include <utility>
#include <cstddef>
#include "base.cpp"

class Cone : public Base3D {
    double radius_;
    double height_;

public:
    
    Cone(double r = 1.0, double h = 1.0) { 
        if (r <= 0 || h <= 0) throw std::invalid_argument("Invalid radius"); 
        radius_ = r;
        height_ = h;
    }
    double slantHeight() const {
        return sqrt(pow(radius_, 2) + pow(height_, 2));
    }

    double metric() const override {
        return 1.0 / 3.0 * pi * pow(radius_, 2) * height_;
    }

    double surfaceArea() const override {
        return pi * pow(radius_, 2) + pi * radius_ * slantHeight();
    }

    void read(std::istream& is) override {
        double r, h;
        is >> r >> h;
        if (r <= 0 || h <= 0) throw std::invalid_argument("Invalid dimensions");
        else {
            radius_ = r;
            height_ = h;
        }
    }

    void print(std::ostream& os) const override {
        os << "Cone:" << '\n';
        os << "radius = " << radius_ << '\n';
        os << "height = " << height_ << '\n';
        os << "slantheight = " << slantHeight() << '\n';
        os << "metric = " << metric() << '\n';
    }

    Base3D* clone() const override {
        return new Cone(*this);
    }
};
