#pragma once

#include <cmath>

class City {
public:
    double x;
    double y;

    City(double x, double y) : x(x), y(y) {}

    double distanceTo(const City& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return std::sqrt(dx * dx + dy * dy);
    }
};