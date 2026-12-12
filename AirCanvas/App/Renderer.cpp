#include "Renderer.h"

#include <opencv2/imgproc.hpp>

namespace {

std::string poseName(Pose pose) {
  switch (pose) {
    case Pose::Draw: return "Draw";
    case Pose::Erase: return "Erase";
    case Pose::ChangeColor: return "ChangeColor";
    case Pose::Nothing: return "Nothing";
  }
  return "?";
}

}  // namespace

void render(cv::Mat& frame, const Canvas& canvas, const FrameState& state,
            int eraserRadius, const std::string& message) {
  // отрисовка
  canvas.overlayOn(frame);

  if (state.gesture.cursor) {
    const auto c = state.gesture.cursor->getCoordinates();   // уже в пикселях
    const cv::Point p(static_cast<int>(c[0]), static_cast<int>(c[1]));
    if (state.gesture.pose == Pose::Erase) {
      cv::circle(frame, p, eraserRadius, cv::Scalar(255, 255, 255), 2);
    } else {
      cv::circle(frame, p, 10, state.color, cv::FILLED);
    }
  }

  cv::putText(frame, "Pose: " + poseName(state.gesture.pose), cv::Point(10, 30),
              cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(255, 255, 255), 2);

  if (!state.fingers.empty()) {
    cv::putText(frame, "Fingers (T I M R P): " + state.fingers, cv::Point(10, 60),
                cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(255, 255, 255), 1);
  }

  // цвет кисти и индикатор удержания жеста смены цвета
  cv::rectangle(frame, cv::Rect(10, 80, 40, 40), state.color, cv::FILLED);
  cv::rectangle(frame, cv::Rect(60, 90, 200, 20), cv::Scalar(255, 255, 255), 1);
  cv::rectangle(frame, cv::Rect(60, 90, static_cast<int>(200 * state.progress), 20),
                cv::Scalar(255, 255, 255), cv::FILLED);

  cv::putText(frame, "C - clear, S - save, L - load, Esc - exit  " + message, cv::Point(10, frame.rows - 15),
              cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(255, 255, 255), 1);
}
