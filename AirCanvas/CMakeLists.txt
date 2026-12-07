cmake_minimum_required(VERSION 3.20)

project(AirCanvas LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)
pkg_check_modules(OpenCV REQUIRED IMPORTED_TARGET opencv4)

add_executable(AirCanvas
    main.cpp
    Camera.cpp
)

target_include_directories(AirCanvas PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(AirCanvas PRIVATE
    PkgConfig::OpenCV
)
