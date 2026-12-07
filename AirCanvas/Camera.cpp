//
//  Camera.cpp
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#include "Camera.h"
#include "Errors.h"

void Camera::open(int camera) {
  // если никакая камера еще не открыта,
  // пытаемся открыть переданную
  if (!this->capture.isOpened()) {
    
    bool ok = capture.open(camera);
    
    // если камера не открылась, выбрасываем исключение
    if (!ok) {
      throw CameraOpenError("");
    }
    
  } else {
    
    cv::VideoCapture new_cap;
    new_cap.open(camera);
    
    if (new_cap.isOpened()) {
      std::swap(new_cap, this->capture);
    } else {
      throw CameraOpenError("");
    }
    
  }
  
}

void Camera::close() {
  this->capture.release();
}

cv::Mat Camera::read() {
  // вызов при закрытой камере
  if (!this->capture.isOpened()) {
    throw FrameReadError("Impossible to read frame witthout opened camera");
  }
  
  cv::Mat frame;
  bool ret = this->capture.read(frame);
    
  if (!ret) {
    return cv::Mat();
  }
  
  return frame;
  
}
