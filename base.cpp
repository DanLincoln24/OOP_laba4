#ifndef BASE3D_CPP
#define BASE3D_CPP

#include <math.h>
#include <iostream>
#include <numbers>
#include <climits>
#include <stdexcept>
#include <utility>
#include <cstddef>

class Base3D {
protected:
    double pi = std::numbers::pi;
public:
    virtual double metric() const = 0;

    operator double() const { return metric(); }

    virtual double surfaceArea() const = 0;

    virtual ~Base3D() = default;
    
    virtual void print(std::ostream& os) const = 0;

    virtual void read(std::istream& is) = 0;

    virtual Base3D* clone() const = 0;

    friend std::ostream& operator<<(std::ostream& os, const Base3D& body) {
        body.print(os);
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Base3D& body) {
        body.read(is);
        return is;
    }

    bool operator==(const Base3D& other) const {
        if(std::abs(metric() - other.metric()) < 1e-6) return true;
        return false;
    }
};

#endif