//
//  Geometry.h
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <array>


class Coordinates3D {
public:
  Coordinates3D() = default;
  Coordinates3D(long double x, long double y, long double z);
  
  std::array<long double, 3> getCoordinates() const;
  
protected:
  long double x;
  long double y;
  long double z;
};

class Vector: public Coordinates3D {
  // Vector должен уметь:
  // складываться, вычитаться
  // скалярно перемножаться
  // отдавать длину
  // считать угол между собой и другим вектором
  // остальные операции (не) будут добавляться
  // по мере необходимости
public:
  using Coordinates3D::Coordinates3D;
  
  Vector operator+(const Vector& other) const;
  Vector operator-(const Vector& other) const;
  
  long double operator*(const Vector& other) const;
  
  long double getLength() const;
  
  // результат в радинах
  long double getAngle(const Vector& other) const;
  
private:
  template <typename Operation>
      Vector applyOperation(const Vector& other, Operation operation) const;
};

class Point : public Coordinates3D {
  // Point должна уметь:
  // вычитаться (образует вектор)
  // остальные операции (не) будут добавляться
  // по мере необходимости
public:
  using Coordinates3D::Coordinates3D;
  
  Vector operator-(const Point& other) const;
  
};

#endif // !GEOMETRY_HPP
