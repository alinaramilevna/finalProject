#ifndef RENDERER_HPP
#define RENDERER_HPP

#include <string>

#include "AppController.h"

// только отрисовка, без изменения состояния приложения
void render(cv::Mat& frame, const Canvas& canvas, const FrameState& state,
            int eraserRadius, const std::string& message);

#endif
