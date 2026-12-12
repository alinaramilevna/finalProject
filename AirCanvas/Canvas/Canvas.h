//
//  Canvas.h
//  AirCanvas
//
//  Created by user on 12.12.2026.
//

#ifndef CANVAS_HPP
#define CANVAS_HPP

#include <optional>

#include <opencv2/core/mat.hpp>
#include <opencv2/core/types.hpp>

#include "Geometry.h"

class Canvas {
public:
  // width, height: размер кадра в пикселях (должны быть > 0)
  // brushThickness: толщина линии в пикселях
  // eraserRadius: радиус ластика в пикселях
  // smoothing: сглаживание дрожания, от 0 (нет) до 1 (не включая).
  //            Новая точка = smoothing * прошлая + (1 - smoothing) * сырая.
  Canvas(int width, int height,
         int brushThickness = 5,
         int eraserRadius = 30,
         double smoothing = 0.5);

  int width() const;
  int height() const;

  void setColor(const cv::Scalar& color);   // BGR

  // Добавляет точку к текущей линии. Первая точка после endStroke()
  // начинает новую линию (рисуется точкой), следующие соединяются отрезками.
  void addPoint(const Point& point);

  // Ластик: стирает вокруг точки, а между двумя подряд идущими точками
  // стирает полосу, чтобы быстрое движение не оставляло нестёртых промежутков.
  void erase(const Point& point);

  // Текущая линия (или полоса ластика) закончилась.
  // Следующая точка не будет соединена с предыдущей.
  void endStroke();

  void clear();

  // true, если пиксель нарисован (для тестов и отладки)
  bool isPainted(int x, int y) const;

  // Накладывает нарисованное на кадр (frame: CV_8UC3 того же размера).
  void overlayOn(cv::Mat& frame) const;

private:
  int brushThickness_;
  int eraserRadius_;
  double smoothing_;
  cv::Scalar color_;

  cv::Mat image_;   // цвета нарисованного, CV_8UC3
  cv::Mat mask_;    // 255 там, где что-то нарисовано, CV_8UC1

  std::optional<cv::Point2d> lastDrawPoint_;   // сглаженная последняя точка линии
  std::optional<cv::Point> lastErasePoint_;    // последняя точка ластика
};

#endif // !CANVAS_HPP
