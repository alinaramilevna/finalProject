#include "Hand.h"

#include <cmath>
#include <iostream>

int failed = 0;

void check(bool ok, const char* name) {
  std::cout << (ok ? "OK   " : "FAIL ") << name << '\n';
  if (!ok) ++failed;
}

bool near(long double a, long double b) { return std::fabs(a - b) < 1e-9L; }

int main() {
  Vector a{3, 4, 0}, b{-4, 3, 0};
  check(near(a.getLength(), 5), "length");
  check(near(a * b, 0), "dot product");
  check(near(a.getAngle(b), std::acos(-1.0L) / 2), "angle 90");
  check(near((Point{4, 5, 0} - Point{1, 1, 0}).getLength(), 5), "point - point");

  std::array<Point, 21> points;
  points[8] = Point{1, 2, 3};
  Hand hand(points, Handedness::Right, 0.9);
  auto tip = hand.getLandmark(LandmarkType::IndexFingerTIP).getCoordinates();
  check(near(tip[0], 1) && near(tip[1], 2) && near(tip[2], 3), "landmark index");

  return failed == 0 ? 0 : 1;
}
