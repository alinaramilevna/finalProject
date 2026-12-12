//
//  HoldDetector.cpp
//  AirCanvas
//
//  Created by user on 12.12.2026.
//

#include "HoldDetector.h"

#include <algorithm>

HoldDetector::HoldDetector(Pose target,
             std::chrono::milliseconds holdTime,
                           std::chrono::milliseconds gracePeriod) : target_(target), holdTime_(holdTime), gracePeriod_(gracePeriod) {};

void HoldDetector::reset() {
  startTime_.reset();
  isTriggered_ = false;
}

HoldResult HoldDetector::update(Pose pose, Clock::time_point now) {
  using std::chrono::duration_cast;
  using std::chrono::milliseconds;

  // если целевую позу не видели дольше допуска, прошлое удержание закончилось,
  // даже если update() в это время не вызывали
  if (startTime_ && duration_cast<milliseconds>(now - lastSeen_) > gracePeriod_) {
    reset();
  }

  if (pose == target_) {
    if (!startTime_) {
      startTime_ = now;
    }
    lastSeen_ = now;

    const auto held = duration_cast<milliseconds>(now - *startTime_);

    if (!isTriggered_ && held >= holdTime_) {
      isTriggered_ = true;
      return HoldResult{true, 1.0};
    }
    return HoldResult{false, progressOf(held)};
  }

  // поза другая
  if (!startTime_) {
    return HoldResult{false, 0.0};
  }

  // мигание - состояние не трогаем, прогресс замираем на последнем значении
  return HoldResult{false, progressOf(duration_cast<milliseconds>(lastSeen_ - *startTime_))};
}

double HoldDetector::progressOf(std::chrono::milliseconds held) const {
  if (holdTime_.count() == 0) {
    return 1.0;
  }
  return std::min(static_cast<double> (held.count()) / holdTime_.count(), 1.0);
}
