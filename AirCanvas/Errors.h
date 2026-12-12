//
//  Errors.h
//  AirCanvas
//
//  Created by user on 07.12.2026.
//

#ifndef ERRORS_HPP
#define ERRORS_HPP

#include <stdexcept>

class BaseError : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

template <typename Tag> class TypedLabError : public BaseError {
public:
  using BaseError::BaseError;
};


struct CameraOpenTag {};
struct FrameReadTag {};
struct InvalidFrameType {};
struct CanvasFileTag {};

using CameraOpenError = TypedLabError<CameraOpenTag>;
using FrameReadError = TypedLabError<FrameReadTag>;
using FrameTypeError = TypedLabError<InvalidFrameType>;
using CanvasFileError = TypedLabError<CanvasFileTag>;


#endif // !ERRORS_HPP
