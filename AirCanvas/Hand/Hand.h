//
//  Hand.h
//  AirCanvas
//
//  Created by user on 08.12.2026.
//

#ifndef HAND_HPP
#define HAND_HPP

#include <array>

#include "Geometry.h"
#include "Landmarks.h"

class Hand final {
public:
  
  Hand(const std::array<Point, 21>& landmarks,
       const Handedness handedness,
       const double confidence);
  
  Point getLandmark(LandmarkType type) const;
  
  double getConfidence() const;
  Handedness getHandedness() const;
  
  
private:
  
  std::array<Point, 21> landmarks_;
  Handedness handedness_;
  double confidence_;
  
};


#endif // !HAND_HPP
