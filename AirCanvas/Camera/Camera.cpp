//
//  Camera.cpp
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#include "Camera.h"
#include "Errors.h"

#include <string>
#include <utility>

void Camera::open(int camera) {
  cv::VideoCapture capture(camera);
  if (!capture.isOpened()) {
    throw CameraOpenError("Cannot open camera " + std::to_string(camera));
  }
  capture_ = std::move(capture);
}

void Camera::close() {
  capture_.release();
}

cv::Mat Camera::read() {
  cv::Mat frame;
  if (!capture_.isOpened() || !capture_.read(frame) || frame.empty()) {
    throw FrameReadError("Cannot read a frame from the camera");
  }
  return frame;
}
