cmake_minimum_required(VERSION 3.10)

project(FirstOpenCV)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(first_opencv
    first_opencv.cpp
)

target_link_libraries(first_opencv ${OpenCV_LIBS})

add_executable(orb_matching
    orb_matching.cpp
)

target_link_libraries(orb_matching ${OpenCV_LIBS})

add_executable(visual_odometry
    visual_odometry.cpp
)

target_link_libraries(visual_odometry ${OpenCV_LIBS})