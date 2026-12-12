//
//  HoldDetector.h
//  AirCanvas
//
//  Created by user on 12.12.2026.
//

#ifndef HOLDDETECTOR_HPP
#define HOLDDETECTOR_HPP

#include <chrono>
#include <optional>

#include "GestureClassifier.h"

using Clock = std::chrono::steady_clock;

struct HoldResult {
  bool triggered = false;   // true ровно в тот кадр, когда прошла секунда
  double progress = 0.0;    // 0..1 для индикатора на экране
};

class HoldDetector {
public:
  HoldDetector(Pose target,
               std::chrono::milliseconds holdTime,
               std::chrono::milliseconds gracePeriod);

  // вызывается на каждом кадре; время приходит параметром,
  // чтобы класс можно было тестировать без реального ожидания
  HoldResult update(Pose pose, Clock::time_point now);

private:
  Pose target_;
  std::chrono::milliseconds holdTime_;
  std::chrono::milliseconds gracePeriod_;
  
  // время начала текущего удержания
  std::optional<Clock::time_point> startTime_;
  // когда в последний раз видели целевую позу
  // (чтобы отличать мигание от настоящей потери позы)
  Clock::time_point lastSeen_;
  // сработало ли уже в этом удержании
  bool isTriggered_ = false;
  
  double progressOf(std::chrono::milliseconds held) const;
  
  void reset();
  
};

#endif // !HOLDDETECTOR_HPP
