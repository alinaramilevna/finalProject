#include "AppController.h"

#include <algorithm>
#include <array>

namespace {

const std::array<cv::Scalar, 6> kPalette = {  // BGR
    cv::Scalar(0, 0, 255),   cv::Scalar(0, 165, 255), cv::Scalar(0, 255, 255),
    cv::Scalar(0, 200, 0),   cv::Scalar(255, 128, 0), cv::Scalar(255, 0, 255)};

constexpr std::chrono::milliseconds kColorHoldTime{1000};
constexpr std::chrono::milliseconds kColorGracePeriod{200};

// правая рука с наибольшей уверенностью (кадр уже отзеркален)
const Hand* findMainHand(const std::vector<Hand>& hands) {
  const auto rank = [](const Hand& hand) {
    return hand.getHandedness() == Handedness::Right ? hand.getConfidence() : -1.0;
  };
  const auto best = std::max_element(hands.begin(), hands.end(),
      [&rank](const Hand& a, const Hand& b) { return rank(a) < rank(b); });
  if (best == hands.end() || rank(*best) < 0.0) return nullptr;
  return &*best;
}

}  // namespace

AppController::AppController(Canvas& canvas)
    : canvas_(canvas),
      colorHold_(Pose::ChangeColor, kColorHoldTime, kColorGracePeriod) {
  canvas_.setColor(kPalette[colorIndex_]);
}

FrameState AppController::update(const std::vector<Hand>& hands, Clock::time_point now) {
  FrameState state;
  const Hand* hand = findMainHand(hands);
  if (hand != nullptr) {
    state.gesture = classifier_.classify(*hand);
    for (Finger f : {Finger::ThumbFinger, Finger::IndexFinger, Finger::MiddleFinger,
                     Finger::RingFinger, Finger::PinkyFinger}) {
      state.fingers += classifier_.isFingerExtended(*hand, f) ? "1 " : "0 ";
    }
  }

  const HoldResult hold = colorHold_.update(state.gesture.pose, now);
  if (hold.triggered) {
    colorIndex_ = (colorIndex_ + 1) % kPalette.size();
    canvas_.setColor(kPalette[colorIndex_]);
  }
  state.color = kPalette[colorIndex_];
  state.progress = hold.progress;

  const GestureResult& g = state.gesture;
  if (g.pose == Pose::Draw && g.cursor) {
    canvas_.addPoint(*g.cursor);
  } else if (g.pose == Pose::Erase && g.cursor) {
    canvas_.erase(*g.cursor);
  } else {
    canvas_.endStroke();
  }
  return state;
}

void AppController::clear() { canvas_.clear(); }
void AppController::save(const std::string& path) const { canvas_.save(path); }
void AppController::load(const std::string& path) { canvas_.load(path); }
