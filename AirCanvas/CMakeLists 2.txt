cmake_minimum_required(VERSION 3.20)
project(AirCanvas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Эта сборка БЕЗ MediaPipe: камера и тесты.
# Распознавание рук собирается через Bazel (см. BUILD.bazel).
find_package(OpenCV CONFIG REQUIRED
    HINTS "$ENV{HOME}/aircanvas-deps/opencv-4.10.0/lib/cmake/opencv4"
)

add_executable(AirCanvas main.cpp Camera/Camera.cpp)
target_include_directories(AirCanvas PRIVATE . Camera ${OpenCV_INCLUDE_DIRS})
target_link_libraries(AirCanvas PRIVATE ${OpenCV_LIBS})

add_executable(tests tests.cpp Geometry/Geometry.cpp Hand/Hand.cpp)
target_include_directories(tests PRIVATE Geometry Hand)

enable_testing()
add_test(NAME tests COMMAND tests)
