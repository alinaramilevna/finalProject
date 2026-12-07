
cmake_minimum_required(VERSION 3.20)

project(AirCanvas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenCV CONFIG REQUIRED
    PATHS "$ENV{HOME}/aircanvas-deps/opencv-4.10.0/lib/cmake/opencv4"
    NO_DEFAULT_PATH
)

add_executable(AirCanvas
    main.cpp
    Camera/Camera.cpp
    Image/ImageConverter.cpp
)

target_include_directories(AirCanvas PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/Camera
    ${OpenCV_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}/Image
)

target_link_libraries(AirCanvas PRIVATE
    ${OpenCV_LIBS}
)
