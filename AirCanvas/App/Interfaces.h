#ifndef INTERFACES_HPP
#define INTERFACES_HPP

#include <vector>

#include <opencv2/core/mat.hpp>

#include "Hand.h"

class ICamera {
public:
  virtual ~ICamera() = default;
  virtual cv::Mat read() = 0;
};

class IHandTracker {
public:
  virtual ~IHandTracker() = default;
  virtual std::vector<Hand> process(const cv::Mat& frame) = 0;
};

#endif
