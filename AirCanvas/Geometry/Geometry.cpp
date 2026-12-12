//
//  Geometry.cpp
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#include "Geometry.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <stdexcept>


Coordinates3D::Coordinates3D(long double x, long double y, long double z) : x(x), y(y), z(z) {};

std::array<long double, 3> Coordinates3D::getCoordinates() const {

  return std::array<long double, 3> {x, y, z};
  
}

template <typename Operation>
Vector Vector::applyOperation(const Vector& other, Operation operation) const {
    return Vector {
        operation(x, other.x),
        operation(y, other.y),
        operation(z, other.z)
    };
}

Vector Vector::operator+(const Vector& other) const {
    return applyOperation(other, std::plus<long double>{});
}

Vector Vector::operator-(const Vector& other) const {
    return applyOperation(other, std::minus<long double>{});
}

long double Vector::operator*(const Vector& other) const {
  return (x * other.x + y * other.y + z * other.z);
}

long double Vector::getLength() const {
  return sqrt(x * x + y * y + z * z);
}

long double Vector::getAngle(const Vector& other) const {
  const long double length1 = getLength();
    const long double length2 = other.getLength();

    if (length1 == 0.0L || length2 == 0.0L) {
        throw std::domain_error(
            "Cannot calculate angle with zero-length vector"
        );
    }

    long double cosine = (*this * other) / (length1 * length2);

    // защита от погрешностей вычислений с плавающей точкой
    cosine = std::clamp(cosine, -1.0L, 1.0L);

    return std::acos(cosine);
}

Vector Point::operator-(const Point& other) const {
    return Vector {
        x - other.x,
        y - other.y,
        z - other.z
    };
}
