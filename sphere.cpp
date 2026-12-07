#include <math.h>
#include <iostream>
#include <numbers>
#include <climits>
#include <stdexcept>
#include <utility>
#include <cstddef>
#include "base.cpp"

class Sphere : public Base3D {
    double radius_;

public:
    Sphere(double r = 1.0) { 
        if (r <= 0) throw std::invalid_argument("Invalid radius"); 
        radius_ = r; 
    }

    double radius() const {
        return radius_;
    }

    double metric() const override {
        return 4.0 / 3.0 * pi * pow(radius_, 3);
    }

    double surfaceArea() const override {
        return 4 * pi * pow(radius_, 2);
    }

    void read(std::istream& is) override {
        double r;
        is >> r;
        if (r <= 0) throw std::invalid_argument("Invalid radius");
        else radius_ = r;
    }

    void print(std::ostream& os) const override {
        os << "Sphere:" << '\n';
        os << "radius = " << radius_ << '\n';
        os << "metric = " << metric() << '\n';
    }

    Base3D* clone() const override {
        return new Sphere(*this);
    }
};