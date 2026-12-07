//
//  Hand.cpp
//  AirCanvas
//
//  Created by user on 08.12.2026.
//

#include <cstddef>

#include "Hand.h"

Hand::Hand(const std::array<Point, 21>& landmarks,
     const Handedness handedness,
     const double confidence): landmarks_(landmarks), handedness_(handedness), confidence_(confidence) {}



Point Hand::getLandmark(LandmarkType type) const {
  return landmarks_[static_cast<std::size_t>(type)];
}

double Hand::getConfidence() const {
  return confidence_;
}

Handedness Hand::getHandedness() const {
  return handedness_;
}
