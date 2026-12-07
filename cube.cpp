#include <math.h>
#include <iostream>
#include <numbers>
#include <climits>
#include <stdexcept>
#include <utility>
#include <cstddef>
#include "base.cpp"

class Cube : public Base3D {
    double edge_;

public:

    Cube(double a = 1.0) { 
        if (a <= 0) throw std::invalid_argument("Invalid radius"); 
        edge_ = a; 
    }

    double edge() const {
        return edge_;
    }

    double metric() const override {
        return pow(edge_, 3);
    }

    double surfaceArea() const override {
        return 6 * pow(edge_, 2);
    }

    void read(std::istream& is) override {
        double a;
        is >> a;
        if(a <= 0) throw std::invalid_argument("Invalid edge");
        else edge_ = a;
    }

    void print(std::ostream& os) const override {
        os << "Cube:" << '\n';
        os << "edge = " << edge_ << '\n';
        os << "metric = " << metric() << '\n';
    }

    Base3D* clone() const override {
        return new Cube(*this);
    }
};
