//
//  Canvas.h
//  AirCanvas
//
//  Created by user on 12.12.2026.
//

#ifndef CANVAS_HPP
#define CANVAS_HPP

#include <optional>
#include <string>

#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>

#include "Geometry.h"

class Canvas final {
public:
  Canvas(int width, int height,
         int brushThickness = 5,
         int eraserRadius = 30,
         double smoothing = 0.5);

  int width() const;
  int height() const;

  void setColor(const cv::Scalar& color);   // BGR

  void addPoint(const Point& point);

  void erase(const Point& point);

  void endStroke();

  void clear();

  void save(const std::string& path) const;
  void load(const std::string& path);

  bool isPainted(int x, int y) const;

  void overlayOn(cv::Mat& frame) const;

private:
  int brushThickness_;
  int eraserRadius_;
  double smoothing_;
  cv::Scalar color_;

  cv::Mat image_; 
  cv::Mat mask_;  

  std::optional<cv::Point2d> lastDrawPoint_;  
  std::optional<cv::Point> lastErasePoint_;    
};

#endif // !CANVAS_HPP
