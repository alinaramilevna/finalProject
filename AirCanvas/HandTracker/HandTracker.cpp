//
//  HandTracker.cpp
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#include "HandTracker.h"
#include "ImageConverter.h"
#include "mediapipe/framework/formats/image_frame.h"
#include "mediapipe/framework/port/file_helpers.h"
#include "mediapipe/framework/port/parse_text_proto.h"

#include "google/protobuf/text_format.h"

#include <string>
#include <stdexcept>
#include <utility>
#include <array>


HandTracker::HandTracker(std::string path_of_config)
    : path_of_config_(std::move(path_of_config)) {}

HandTracker::~HandTracker() {
    if (running_) {
        // деструктор не бросает исключения
        graph_.CloseAllInputStreams().IgnoreError();
        graph_.WaitUntilDone().IgnoreError();
    }
}

absl::Status HandTracker::convertToHand(
    const PendingResult& result,
    std::vector<Hand>& hands
) const {

    if (result.landmarks.size() != result.handedness.size()) {
        return absl::InternalError("Landmarks and handedness count mismatch");
    }

    for (std::size_t i = 0; i < result.landmarks.size(); ++i) {
        const auto& landmark_list = result.landmarks[i];
        const auto& classification_list = result.handedness[i];

        if (landmark_list.landmark_size() != 21 ||
            classification_list.classification_size() == 0) {
            return absl::InternalError("Invalid hand data");
        }

        std::array<Point, 21> points;

        for (std::size_t j = 0; j < 21; ++j) {
            const auto& landmark = landmark_list.landmark(
                static_cast<int>(j)
            );

            points[j] = Point(
                landmark.x() * width_,
                landmark.y() * height_,
                landmark.z() * width_
            );
        }

        const auto& classification =
            classification_list.classification(0);

        Handedness handedness = Handedness::Unknown;

        if (classification.label() == "Left") {
            handedness = Handedness::Left;
        } else if (classification.label() == "Right") {
            handedness = Handedness::Right;
        }

        hands.emplace_back(
            points,
            handedness,
            classification.score()
        );
    }

    return absl::OkStatus();
}

// получение и извлечение пакетов от обработчика
template <typename T>
absl::Status HandTracker::processPacket(
    const mediapipe::Packet& packet,
    T PendingResult::* data_field,
    bool PendingResult::* received_flag
) {
    absl::Status status = packet.ValidateAsType<T>();
    if (!status.ok()) {
        return status;
    }

    const int64_t timestamp = packet.Timestamp().Value();
    const auto& data = packet.Get<T>();

    std::lock_guard<std::mutex> lock(results_mutex_);
  
    PendingResult& result = pending_results_[timestamp];
    result.*data_field = data;
    result.*received_flag = true;
  
    // если для текущего timestamp пришли все данные
    if (result.has_landmarks && result.has_handedness) {
      std::vector<Hand> current_hands;

      const absl::Status converted = convertToHand(result, current_hands);
      if (!converted.ok()) {
        return converted;
      }

      last_hands_ = std::move(current_hands);
      pending_results_.erase(timestamp);
    }

    return absl::OkStatus();
}

absl::Status HandTracker::processLandmarks(
    const mediapipe::Packet& packet
) {
    return processPacket(
        packet,
        &PendingResult::landmarks,
        &PendingResult::has_landmarks
    );
}

absl::Status HandTracker::processHandedness(
    const mediapipe::Packet& packet
) {
    return processPacket(
        packet,
        &PendingResult::handedness,
        &PendingResult::has_handedness
    );
}

// initialize должен делать:
// 1) прочитать конфигурацию графa из .pbtxt
// 2) зарегистрировать callback для выходных потоков landmarks и handedness
// 3) запустить граф

void HandTracker::initialize() {
  // считываем содержимое конфига
  std::string calculator_graph_config_contents;
  absl::Status status = mediapipe::file::GetContents(path_of_config_, &calculator_graph_config_contents);
  
  if (!status.ok()) {
      throw std::runtime_error(
          "Cannot load graph config: " +  std::string(status.message())
      );
  }
  
  // переводим текст в protobuf
  mediapipe::CalculatorGraphConfig config;
  if (!google::protobuf::TextFormat::ParseFromString(calculator_graph_config_contents, &config)) {
      throw std::runtime_error("Invalid graph config: " + path_of_config_);
  }
  
  // передаём конфиг графу
  status = graph_.Initialize(config);

  if (!status.ok()) {
      throw std::runtime_error(
          "Cannot initialize graph: " +  std::string(status.message())
      );
  }
  
  status = graph_.ObserveOutputStream(
      "landmarks",
      [this](const mediapipe::Packet& packet) {
          return processLandmarks(packet);
      }
  );

  if (!status.ok()) {
      throw std::runtime_error(
          "Cannot observe landmarks: " + std::string(status.message())
      );
  }
  
  status = graph_.ObserveOutputStream(
      "handedness",
      [this](const mediapipe::Packet& packet) {
          return processHandedness(packet);
      }
  );

  if (!status.ok()) {
      throw std::runtime_error(
          "Cannot observe handedness: " +  std::string(status.message())
      );
  }
  
  status = graph_.StartRun({});

  if (!status.ok()) {
      throw std::runtime_error(
          "Cannot start graph: " +  std::string(status.message())
      );
  }
  running_ = true;
}

std::vector<Hand> HandTracker::process(const cv::Mat& frame) {
  auto image = ImageConverter::convert(frame);
  if (!image) {
    return {};
  }
  
  // если рук в кадре нет, callback не вызовется,
  // поэтому заранее очищаем прошлый результат
  {
    std::lock_guard<std::mutex> lock(results_mutex_);
    pending_results_.clear();
    last_hands_.clear();
  }
  
  width_ = frame.cols;
  height_ = frame.rows;

  absl::Status status = graph_.AddPacketToInputStream(
      "input_video",
      mediapipe::Adopt(image.release()).At(mediapipe::Timestamp(next_timestamp_++)));

  if (status.ok()) {
    status = graph_.WaitUntilIdle();
  }

  if (!status.ok()) {
    throw std::runtime_error(
        "Cannot process frame: " + std::string(status.message()));
  }

  std::lock_guard<std::mutex> lock(results_mutex_);
  return last_hands_;
}
