//
//  ImageConverter.h
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#ifndef IMAGECONVERTER_HPP
#define IMAGECONVERTER_HPP

#include <memory>
#include <opencv2/core/mat.hpp>

namespace mediapipe {
    class ImageFrame;
}

class ImageConverter {
public:
  static std::unique_ptr<mediapipe::ImageFrame> convert(const cv::Mat& frame);
};


#endif // !IMAGECONVERTER_HPP
