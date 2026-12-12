//
//  Camera.h
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <opencv2/videoio.hpp>
#include <opencv2/core/mat.hpp>

#include "Interfaces.h"

class Camera final : public ICamera {
public:
  // получаем номер камеры, захватываем ее
  // захватываем ресурсы камеры, если что то не так - exception
  void open(int camera);
  
  // пытаемся получить кадр и отдаем его если все ок
  cv::Mat read() override;
  
  
  // закрываем камеру, освобождаем ресурс
  void close();

private:
  cv::VideoCapture capture_;
};

#endif // !CAMERA_HPP
