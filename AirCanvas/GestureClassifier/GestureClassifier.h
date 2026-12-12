//
//  GestureClassifier.h
//  AirCanvas
//
//  Created by user on 09.12.2026.
//

#ifndef GESTURECLASSIFIER_HPP
#define GESTURECLASSIFIER_HPP

#include "Landmarks.h"
#include "Geometry.h"
#include "Hand.h"

#include <array>
#include <optional>

enum class Finger {
  ThumbFinger, // большой
  IndexFinger, // указательный
  MiddleFinger, // средний
  RingFinger, // безымянный
  PinkyFinger // мизинец
};

enum class Pose {
  Nothing,
  Erase,
  Draw,
  ChangeColor
};


// результат классификации одного кадра
struct GestureResult {  
  Pose pose = Pose::Nothing;
  std::optional<Point> cursor;
};


class GestureClassifier final {
public:
  // какая поза у руки в этом кадре
  GestureResult classify(const Hand& hand) const;
  
  // вытянут ли конкретный палец
  bool isFingerExtended(const Hand& hand, Finger finger) const;
  
private:
  // состояние каждого пальца
  std::array<bool, 5> getFingerStates(const Hand& hand) const;
  
  // три точки пальца - основание, средний сустав, кончик
  struct FingerJoints {
    LandmarkType base;
    LandmarkType joint;
    LandmarkType tip;
  };
  
  static FingerJoints getJoints(Finger finger);
  
};

#endif // !GESTURECLASSIFIER_HPP
