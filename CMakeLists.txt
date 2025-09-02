cmake_minimum_required(VERSION 3.16)
project(GestureWindowManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
find_package(PkgConfig REQUIRED)

#X11 need this for window management on linux
find_package(X11 REQUIRED)


set(ONNXRUNTIME_ROOT_PATH "/usr/local/onnxruntime")
find_library(ONNXRUNTIME_LIB onnxruntime HINTS ${ONNXRUNTIME_ROOT_PATH}/lib)

include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(${ONNXRUNTIME_ROOT_PATH}/include)
include_directories(${X11_INCLUDE_DIR})
include_directories(include)

set(SOURCES
        src/main.cpp

        src/GestureDetector.cpp
        src/WindowManager.cpp
        src/HandTracker.cpp
        src/GestureDetector.h
        src/WindowManager.h
        src/HandTracker.h
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME}
        ${OpenCV_LIBS}
        ${ONNXRUNTIME_LIB}
        ${X11_LIBRARIES}
        ${X11_Xrandr_LIB}
        pthread
)

file(COPY assets/ DESTINATION ${CMAKE_BINARY_DIR}/assets/)
