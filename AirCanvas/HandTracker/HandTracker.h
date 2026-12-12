//
//  HandTracker.h
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#ifndef HANDTRACKER_HPP
#define HANDTRACKER_HPP


#include <mutex>
#include <vector>
#include <string>

#include <map>
#include <cstdint>

#include "mediapipe/framework/formats/landmark.pb.h"
#include "mediapipe/framework/formats/classification.pb.h"
#include "mediapipe/framework/calculator_graph.h"

#include "absl/status/status.h"
#include <opencv2/core/mat.hpp>

#include "Hand.h"


// Так как landmarks и handedness приходят асинхронно,
// нужно отслеживать, чтобы кадры синхронизировались
// сделаем мапу для каждого таймстампа,
// в которой будем хранить вектор рук и вектор точек.
// как только приходит что то одно, обновляем структуру
// если пришли оба, обрабатываем их дальше
struct PendingResult {
    std::vector<mediapipe::NormalizedLandmarkList> landmarks;
    std::vector<mediapipe::ClassificationList> handedness;

    bool has_landmarks = false;
    bool has_handedness = false;
};

class HandTracker {
public:
  explicit HandTracker(std::string path_of_config);
                  
  void initialize();
  
  // отправляет кадр в граф и ждёт результат
  std::vector<Hand> process(const cv::Mat& frame);
  
  std::vector<Hand> convertToHand(const PendingResult& result);
  
private:
  std::string path_of_config_;
  int64_t next_timestamp_ = 0;
  mediapipe::CalculatorGraph graph_;
  std::vector<Hand> last_hands_;
  std::mutex results_mutex_;
  
  // размер кадра, чтобы из нормированных координат получать пиксельные
  int height_ = 1;
  int width_ = 1;
  
  std::map<int64_t, PendingResult> pending_results_;
  
  // получение  пакетов с Landmarks и Handedness со стороны апи выглядит одинаково
  // поэтому чтобы не дублировать код делаем шаблонный метод
  template <typename T>
  absl::Status processPacket(
      const mediapipe::Packet& packet,
      T PendingResult::* data_field,
      bool PendingResult::* received_flag
  );
  
  absl::Status processLandmarks(const mediapipe::Packet& packet);
  absl::Status processHandedness(const mediapipe::Packet& packet);
};


#endif // !HANDTRACKER_HPP
