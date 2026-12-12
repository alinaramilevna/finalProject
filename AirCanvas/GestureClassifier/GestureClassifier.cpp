//
//  GestureClassifier.cpp
//  AirCanvas
//
//  Created by user on 09.12.2026.
//

#include "GestureClassifier.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <array>
#include <map>



namespace  {

constexpr std::array<Finger, 5> allFingers{
  Finger::ThumbFinger,
  Finger::IndexFinger,
  Finger::MiddleFinger,
  Finger::RingFinger,
  Finger::PinkyFinger
};

const std::map<std::array<bool, 5>, Pose> stateToPose {
  {{true, false, false, false, false}, Pose::Erase},
  {{false, true, true, false, false}, Pose::ChangeColor},
  {{false, true, false, false, false}, Pose::Draw}
};

// трешхолды для определения состояние "палец согнут - разогнут"
// выведено экспериментальным путем
const long double angleThreshold = std::acos(-1.0L) * 7 / 8;
}



GestureResult GestureClassifier::classify(const Hand& hand) const {
  std::array<bool, 5> states = getFingerStates(hand);
  
  auto it = stateToPose.find(states);
  
  if (it != stateToPose.end()) {
    
    if (it->second == Pose::Erase) {
      // действие и координаты кончика большого пальца
      return GestureResult{it->second, hand.getLandmark(LandmarkType::ThumbTIP)};
      
    } else if (it->second == Pose::Draw) {
      // действие и координаты кончика указательного пальца
      return GestureResult{it->second, hand.getLandmark(LandmarkType::IndexFingerTIP)};
      
    } else {
      return GestureResult{it->second};
    }
    
  }
  
  return GestureResult();
}


bool GestureClassifier::isFingerExtended(const Hand& hand, Finger finger) const {
  
  GestureClassifier::FingerJoints joints =  getJoints(finger);
  
  Point base = hand.getLandmark(joints.base); // точка C
  Point joint = hand.getLandmark(joints.joint); // точка B
  Point tip = hand.getLandmark(joints.tip); // точка A
  
  Vector BC = base - joint;
  Vector BA = tip - joint;
  
  // совпавшие точки: угол не определён, считаем палец согнутым
  if (BC.getLength() == 0.0L || BA.getLength() == 0.0L) return false;

  auto angle = BC.getAngle(BA);
  return (angle >= angleThreshold);
}

std::array<bool, 5> GestureClassifier::getFingerStates(const Hand& hand) const {
  std::array<bool, 5> states;
  std::transform(allFingers.begin(), allFingers.end(), states.begin(),
                 [this, &hand](Finger finger) { return isFingerExtended(hand, finger); });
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
