#ifndef APPCONTROLLER_HPP
#define APPCONTROLLER_HPP

#include <optional>
#include <string>
#include <vector>

#include <opencv2/core/types.hpp>

#include "Canvas.h"
#include "GestureClassifier.h"
#include "HoldDetector.h"

struct FrameState {
  GestureResult gesture;
  std::string fingers;
  cv::Scalar color;
  double progress = 0.0;
};

class AppController final {
public:
  explicit AppController(Canvas& canvas);

  FrameState update(const std::vector<Hand>& hands, Clock::time_point now);
  void clear();
  void save(const std::string& path) const;
  void load(const std::string& path);

private:
  Canvas& canvas_;
  GestureClassifier classifier_;
  HoldDetector colorHold_;
  std::size_t colorIndex_ = 0;
};

#endif
