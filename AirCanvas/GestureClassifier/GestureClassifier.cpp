//
//  GestureClassifier.cpp
//  AirCanvas
//
//  Created by user on 09.12.2026.
//

#include "GestureClassifier.h"


// 120 градусов
const long double angleTreshold = std::acos(-1.0L) * 2 / 3;

GestureResult GestureClassifier::classify(const Hand& hand) const {
  
}


bool GestureClassifier::isFingerExtended(const Hand& hand, Finger finger) const {
  
  GestureClassifier::FingerJoints joints =  getJoints(finger);
  
  Point base = hand.getLandmark(joints.base); // точка C
  Point joint = hand.getLandmark(joints.joint); // точка B
  Point tip = hand.getLandmark(joints.tip); // точка A
  
  Vector BC = base - joint;
  Vector BA = tip - joint;
  
  auto angle = BC.getAngle(BA);
  return (angle >= angleTreshold);
}

std::array<bool, 5> GestureClassifier::getFingerStates(const Hand& hand) const {
  std::array<bool, 5> states;
  for (std::size_t i = 0; i < allFingers.size(); ++i) { states.at(i) = isFingerExtended(hand, allFingers.at(i)); }
  return states;
}


GestureClassifier::FingerJoints GestureClassifier::getJoints(Finger finger) {
  switch (finger) {
    case Finger::ThumbFinger: return {LandmarkType::ThumbCMC, LandmarkType::ThumbMCP, LandmarkType::ThumbTIP};
    case Finger::IndexFinger: return {LandmarkType::IndexFingerMCP, LandmarkType::IndexFingerPIP, LandmarkType::IndexFingerTIP};
    case Finger::MiddleFinger: return {LandmarkType::MiddleFingerMCP, LandmarkType::MiddleFingerPIP, LandmarkType::MiddleFingerTIP};
    case Finger::RingFinger: return {LandmarkType::RingFingerMCP, LandmarkType::RingFingerPIP, LandmarkType::RingFingerTIP};
    case Finger::PinkyFinger: return {LandmarkType::PinkyMCP, LandmarkType::PinkyPIP, LandmarkType::PinkyTIP};
  }
  throw std::invalid_argument("Invalid finger");
}
