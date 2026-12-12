//
//  ImageConverter.cpp
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#include "ImageConverter.h"
#include "Errors.h"

#include "mediapipe/framework/formats/image_frame.h"
#include "mediapipe/framework/formats/image_frame_opencv.h"

#include <memory>
#include <opencv2/core/mat.hpp>
#include <opencv2/imgproc.hpp>

std::unique_ptr<mediapipe::ImageFrame> ImageConverter::convert(const cv::Mat& frame) {
  if (frame.empty()) {
    return nullptr;
  }
  
  if (frame.type() != CV_8UC3) {
    throw FrameTypeError("CV_8UC3 frame type required");
  }
  
  // исходная матрица из opencv приходит в формате BGR
  // конвертируем в RGB
  cv::Mat rgb;
  cv::cvtColor(frame, rgb, cv::COLOR_BGR2RGB);
  
  // Создаём ImageFrame с собственной памятью MediaPipe
  auto image = std::make_unique<mediapipe::ImageFrame>(
      mediapipe::ImageFormat::SRGB,
      rgb.cols,
      rgb.rows,
      mediapipe::ImageFrame::kDefaultAlignmentBoundary
  );

  cv::Mat destination = mediapipe::formats::MatView(image.get());
  rgb.copyTo(destination);

  return image;
}
