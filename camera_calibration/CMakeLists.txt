cmake_minimum_required(VERSION 3.10)
project(CameraCalibration)
find_package(OpenCV REQUIRED)
add_executable(calibration calibration.cpp)
add_executable(camera_calibration camera_calibration.cpp)
target_link_libraries(calibration ${OpenCV_LIBS})
target_link_libraries(camera_calibration ${OpenCV_LIBS})

