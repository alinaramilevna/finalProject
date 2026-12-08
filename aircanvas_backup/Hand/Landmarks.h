//
//  Landmarks.h
//  AirCanvas
//
//  Created by user on 08.12.2026.
//


#ifndef LANDMARKS_HPP
#define LANDMARKS_HPP

// в библиотеке mediapipe координаты
// ключевых точек на руке
// передаются голым массивом, и каждой части ладони
// сопоставлен i-й элемент массива с landark-ами
// использовать просто индекс, например, фаланги определенного пальца
// не совсем удобно и совсем не читаемо
// поэтому делаем enum, который сопоставляет каждому i-му
// landmark-у его значение
enum class LandmarkType {
  Wrist,
  ThumbCMC,
  ThumbMCP,
  ThumbIP,
  ThumbTIP,
  IndexFingerMCP,
  IndexFingerPIP,
  IndexFingerDIP,
  IndexFingerTIP,
  MiddleFingerMCP,
  MiddleFingerPIP,
  MiddleFingerDIP,
  MiddleFingerTIP,
  RingFingerMCP,
  RingFingerPIP,
  RingFingerDIP,
  RingFingerTIP,
  PinkyMCP,
  PinkyPIP,
  PinkyDIP,
  PinkyTIP
};

enum class Handedness {
  Left,
  Right,
  Unknown
};

#endif
