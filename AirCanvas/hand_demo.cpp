// ДАННЫЙ ФАЙЛ БЫЛ НАНЕЙРОСЛОПЛЕН!!!!!

#include "Camera.h"
#include "HandTracker.h"

#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>

int main() {
  try {
    HandTracker tracker("mediapipe/graphs/hand_tracking/hand_tracking_desktop_live.pbtxt");
    tracker.initialize();

    Camera cam;
    cam.open(0);

    while (true) {
      cv::Mat frame = cam.read();
      if (frame.empty()) break;

      cv::flip(frame, frame, 1);  // зеркалим, как в селфи

      for (const Hand& hand : tracker.process(frame)) {
        auto tip = hand.getLandmark(LandmarkType::IndexFingerTIP).getCoordinates();
        // координаты нормализованы (0..1), переводим в пиксели
        cv::Point p(static_cast<int>(tip[0] * frame.cols),
                    static_cast<int>(tip[1] * frame.rows));
        cv::circle(frame, p, 10, cv::Scalar(0, 255, 0), cv::FILLED);
      }

      cv::imshow("AirCanvas - Hands", frame);
      if (cv::waitKey(1) == 27) break;
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
