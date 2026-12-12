//
//  main.cpp
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#include <algorithm>
#include <array>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>

#include "Camera.h"
#include "Canvas.h"
#include "GestureClassifier.h"
#include "HandTracker.h"
#include "HoldDetector.h"

namespace {

// главная рука - правая; если их несколько, берем ту, в которой
// модель увереннее.
// кадр отзеркален до отправки в mediapipe, поэтому метка right
// соответствует настоящей правой руке пользователя
const Hand* findMainHand(const std::vector<Hand>& hands) {
  const Hand* best = nullptr;
  for (const Hand& hand : hands) {
    if (hand.getHandedness() != Handedness::Right) continue;
    if (best == nullptr || hand.getConfidence() > best->getConfidence()) {
      best = &hand;
    }
  }
  return best;
}

std::string poseName(Pose pose) {
  switch (pose) {
    case Pose::Draw: return "Draw";
    case Pose::Erase: return "Erase";
    case Pose::ChangeColor: return "ChangeColor";
    case Pose::Nothing: return "Nothing";
  }
  return "?";
}

// палитра (BGR)
const std::array<cv::Scalar, 6> kPalette = {
    cv::Scalar(0, 0, 255),    // красный
    cv::Scalar(0, 165, 255),  // оранжевый
    cv::Scalar(0, 255, 255),  // жёлтый
    cv::Scalar(0, 200, 0),    // зелёный
    cv::Scalar(255, 128, 0),  // голубой
    cv::Scalar(255, 0, 255),  // фиолетовый
};

constexpr std::chrono::milliseconds kColorHoldTime{1000};
constexpr std::chrono::milliseconds kColorGracePeriod{200};

constexpr int kBrushThickness = 6;
constexpr int kEraserRadius = 30;
constexpr double kSmoothing = 0.5;

constexpr int kKeyEsc = 27;

}  // namespace

int main() {
  try {
    HandTracker tracker("mediapipe/graphs/hand_tracking/hand_tracking_desktop_live.pbtxt");
    tracker.initialize();

    Camera cam;
    cam.open(0);

    GestureClassifier classifier;
    HoldDetector colorHold(Pose::ChangeColor, kColorHoldTime, kColorGracePeriod);
    std::size_t colorIndex = 0;

    std::optional<Canvas> canvas;

    while (true) {
      cv::Mat frame = cam.read();
      if (frame.empty()) break;

      cv::flip(frame, frame, 1);  // зеркалим

      if (!canvas) {
        canvas.emplace(frame.cols, frame.rows, kBrushThickness, kEraserRadius, kSmoothing);
        canvas->setColor(kPalette[colorIndex]);
      }

      const std::vector<Hand> hands = tracker.process(frame);
      const Hand* mainHand = findMainHand(hands);

      // если руки нет, всё равно вызываем update с Nothing, иначе детектор
      // не узнает, что поза пропала
      GestureResult gesture;
      if (mainHand != nullptr) {
        gesture = classifier.classify(*mainHand);
      }
      const HoldResult hold = colorHold.update(gesture.pose, Clock::now());

      if (hold.triggered) {
        colorIndex = (colorIndex + 1) % kPalette.size();
        canvas->setColor(kPalette[colorIndex]);
      }
      const cv::Scalar color = kPalette[colorIndex];

      if (gesture.pose == Pose::Draw && gesture.cursor) {
        canvas->addPoint(*gesture.cursor);
      } else if (gesture.pose == Pose::Erase && gesture.cursor) {
        canvas->erase(*gesture.cursor);
      } else {
        canvas->endStroke();
      }

      // отрисовка
      canvas->overlayOn(frame);

      if (gesture.cursor) {
        const auto c = gesture.cursor->getCoordinates();   // уже в пикселях
        const cv::Point p(static_cast<int>(c[0]), static_cast<int>(c[1]));
        if (gesture.pose == Pose::Erase) {
          cv::circle(frame, p, kEraserRadius, cv::Scalar(255, 255, 255), 2);
        } else {
          cv::circle(frame, p, 10, color, cv::FILLED);
        }
      }

      cv::putText(frame, "Pose: " + poseName(gesture.pose), cv::Point(10, 30),
                  cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(255, 255, 255), 2);

      // какие пальцы считаются вытянутыми
      if (mainHand != nullptr) {
        const std::array<Finger, 5> fingers = {Finger::ThumbFinger, Finger::IndexFinger,
                                               Finger::MiddleFinger, Finger::RingFinger,
                                               Finger::PinkyFinger};
        std::string states;
        for (Finger f : fingers) {
          states += classifier.isFingerExtended(*mainHand, f) ? "1 " : "0 ";
        }
        cv::putText(frame, "Fingers (T I M R P): " + states, cv::Point(10, 60),
                    cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(255, 255, 255), 1);
      }

      // цвет кисти и индикатор удержания жеста смены цвета
      cv::rectangle(frame, cv::Rect(10, 80, 40, 40), color, cv::FILLED);
      cv::rectangle(frame, cv::Rect(60, 90, 200, 20), cv::Scalar(255, 255, 255), 1);
      cv::rectangle(frame, cv::Rect(60, 90, static_cast<int>(200 * hold.progress), 20),
                    cv::Scalar(255, 255, 255), cv::FILLED);

      cv::putText(frame, "C - clear, Esc - exit", cv::Point(10, frame.rows - 15),
                  cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(255, 255, 255), 1);

      cv::imshow("AirCanvas", frame);

      const int key = cv::waitKey(1);
      if (key == kKeyEsc) break;
      if (key == 'c' || key == 'C') canvas->clear();
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
