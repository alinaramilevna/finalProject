#include <iostream>
#include <string>

#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>

#include "AppController.h"
#include "Camera.h"
#include "Errors.h"
#include "HandTracker.h"
#include "Renderer.h"

namespace {

constexpr int kBrushThickness = 6;
constexpr int kEraserRadius = 30;
constexpr double kSmoothing = 0.5;
constexpr int kKeyEsc = 27;
const std::string kSavePath = "aircanvas.png";

}  // namespace

int main() {
  try {
    HandTracker tracker("mediapipe/graphs/hand_tracking/hand_tracking_desktop_live.pbtxt");
    tracker.initialize();

    Camera camera;
    camera.open(0);

    const cv::Mat first = camera.read();
    Canvas canvas(first.cols, first.rows, kBrushThickness, kEraserRadius, kSmoothing);
    AppController controller(canvas);
    std::string message;

    while (true) {
      cv::Mat frame = camera.read();
      cv::flip(frame, frame, 1);

      const FrameState state = controller.update(tracker.process(frame), Clock::now());
      render(frame, canvas, state, kEraserRadius, message);
      cv::imshow("AirCanvas", frame);

      const int key = cv::waitKey(1);
      if (key == kKeyEsc) break;
      try {
        if (key == 'c' || key == 'C') controller.clear();
        if (key == 's' || key == 'S') { controller.save(kSavePath); message = "Saved"; }
        if (key == 'l' || key == 'L') { controller.load(kSavePath); message = "Loaded"; }
      } catch (const CanvasFileError& e) {
        message = e.what();   // ошибка файла не закрывает программу
        std::cerr << e.what() << '\n';
      }
    }
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
