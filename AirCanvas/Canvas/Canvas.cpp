//
//  Canvas.cpp
//  AirCanvas
//
//  Created by user on 12.12.2026.
//

#include "Canvas.h"
#include "../Errors.h"

#include <algorithm>
#include <cmath>
#include <vector>
#include <stdexcept>

#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>

namespace {

cv::Point toPixel(const Point& point) {
  const auto c = point.getCoordinates();
  return cv::Point(static_cast<int>(std::lround(c[0])),
                   static_cast<int>(std::lround(c[1])));
}

}  // namespace

Canvas::Canvas(int width, int height, int brushThickness, int eraserRadius,
               double smoothing)
    : brushThickness_(brushThickness),
      eraserRadius_(eraserRadius),
      smoothing_(smoothing),
      color_(0, 0, 255),
      image_(height > 0 ? height : 0, width > 0 ? width : 0, CV_8UC3, cv::Scalar::all(0)),
      mask_(height > 0 ? height : 0, width > 0 ? width : 0, CV_8UC1, cv::Scalar(0)) {
  if (width <= 0 || height <= 0) {
    throw std::invalid_argument("Canvas size must be positive");
  }
  if (brushThickness <= 0 || eraserRadius <= 0) {
    throw std::invalid_argument("Brush thickness and eraser radius must be positive");
  }
  if (smoothing < 0.0 || smoothing >= 1.0) {
    throw std::invalid_argument("Smoothing must be in [0, 1)");
  }
}

int Canvas::width() const { return image_.cols; }

int Canvas::height() const { return image_.rows; }

void Canvas::setColor(const cv::Scalar& color) { color_ = color; }

void Canvas::addPoint(const Point& point) {
  lastErasePoint_.reset(); 

  const cv::Point2d raw(toPixel(point));
  const cv::Point2d smoothed = lastDrawPoint_
      ? smoothing_ * *lastDrawPoint_ + (1.0 - smoothing_) * raw
      : raw;             

  const cv::Point to(static_cast<int>(std::lround(smoothed.x)),
                     static_cast<int>(std::lround(smoothed.y)));

  if (lastDrawPoint_) {
    const cv::Point from(static_cast<int>(std::lround(lastDrawPoint_->x)),
                         static_cast<int>(std::lround(lastDrawPoint_->y)));
    cv::line(image_, from, to, color_, brushThickness_, cv::LINE_8);
    cv::line(mask_, from, to, cv::Scalar(255), brushThickness_, cv::LINE_8);
  } else {

    const int r = std::max(1, brushThickness_ / 2);
    cv::circle(image_, to, r, color_, cv::FILLED, cv::LINE_8);
    cv::circle(mask_, to, r, cv::Scalar(255), cv::FILLED, cv::LINE_8);
  }

  lastDrawPoint_ = smoothed;
}

void Canvas::erase(const Point& point) {
  lastDrawPoint_.reset();  

  const cv::Point to = toPixel(point);

  if (lastErasePoint_) {
    cv::line(image_, *lastErasePoint_, to, cv::Scalar::all(0), 2 * eraserRadius_, cv::LINE_8);
    cv::line(mask_, *lastErasePoint_, to, cv::Scalar(0), 2 * eraserRadius_, cv::LINE_8);
  }
  cv::circle(image_, to, eraserRadius_, cv::Scalar::all(0), cv::FILLED, cv::LINE_8);
  cv::circle(mask_, to, eraserRadius_, cv::Scalar(0), cv::FILLED, cv::LINE_8);

  lastErasePoint_ = to;
}

void Canvas::endStroke() {
  lastDrawPoint_.reset();
  lastErasePoint_.reset();
}

void Canvas::clear() {
  image_.setTo(cv::Scalar::all(0));
  mask_.setTo(cv::Scalar(0));
  endStroke();
}

void Canvas::save(const std::string& path) const {
  std::vector<cv::Mat> channels;
  cv::split(image_, channels);
  channels.push_back(mask_);
  cv::Mat bgra;
  cv::merge(channels, bgra);
  if (!cv::imwrite(path, bgra)) {
    throw CanvasFileError("Cannot save " + path);
  }
}

void Canvas::load(const std::string& path) {
  const cv::Mat bgra = cv::imread(path, cv::IMREAD_UNCHANGED);
  if (bgra.empty() || bgra.type() != CV_8UC4 || bgra.size() != image_.size()) {
    throw CanvasFileError("Cannot load " + path);
  }
  std::vector<cv::Mat> channels;
  cv::split(bgra, channels);
  cv::Mat mask = std::move(channels.back());
  channels.pop_back();
  cv::Mat image;
  cv::merge(channels, image);

  image_ = std::move(image);
  mask_ = std::move(mask);
  endStroke();
}

bool Canvas::isPainted(int x, int y) const {
  if (x < 0 || y < 0 || x >= mask_.cols || y >= mask_.rows) {
    return false;
  }
  return mask_.at<unsigned char>(y, x) != 0;
}

void Canvas::overlayOn(cv::Mat& frame) const {
  if (frame.size() != image_.size() || frame.type() != CV_8UC3) {
    throw std::invalid_argument("Frame must be CV_8UC3 with the same size as the canvas");
  }
  image_.copyTo(frame, mask_);
}
