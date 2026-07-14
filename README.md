# Mini Visual Odometry using OpenCV

A beginner-friendly implementation of a **Visual Odometry pipeline** using OpenCV and C++.

This project focuses on understanding how a camera estimates its motion by analyzing visual features from images.

## 📌 Project Overview

Visual Odometry is a computer vision technique used to estimate the movement of a camera by analyzing changes between consecutive image frames.

This project implements the fundamental steps of a feature-based visual odometry pipeline:

```
Image Input
      ↓
ORB Feature Detection
      ↓
ORB Feature Description
      ↓
Feature Matching
      ↓
Essential Matrix Estimation
      ↓
Camera Pose Recovery
      ↓
Motion Estimation
```

## 🚀 Features Implemented

* Image loading and preprocessing using OpenCV
* ORB feature detection
* ORB descriptor extraction
* Feature matching using BFMatcher
* Feature match visualization
* Essential matrix computation
* Camera pose estimation using `recoverPose()`
* Basic visual motion estimation

## 🛠️ Technologies Used

* C++
* OpenCV
* CMake
* Ubuntu Linux
* Git & GitHub

## 📂 Project Structure

```
Mini-Visual-Odometry-OpenCV/
│
├── build/
│
├── images/
│   └── Input images used for testing
│
├── output/
│   └── Generated results and visualizations
│
├── image.png
│   └── Sample project image
│
├── first_opencv/
│   └── Basic OpenCV experiments and image processing
│
├── orb_matching/
│   └── ORB feature detection and feature matching implementation
│
├── visual_odometry/
│   └── Main visual odometry pipeline
│
├── CMakeLists.txt
├── README.md
├── LICENSE
└── .gitignore
```

## ⚙️ Installation and Setup

### Install OpenCV

```bash
sudo apt update
sudo apt install libopencv-dev
```

### Clone Repository

```bash
git clone https://github.com/suryapsrathore339-hue/Mini-Visual-Odometry-OpenCV.git
```

### Build Project

```bash
mkdir build
cd build
cmake ..
make
```

### Run

```bash
./visual_odometry
```

## 📚 Concepts Learned

Through this project, I explored:

* Computer vision fundamentals
* ORB (Oriented FAST and Rotated BRIEF)
* Feature extraction and matching
* Epipolar geometry basics
* Essential matrix estimation
* Camera pose recovery
* Visual odometry pipeline

## 🔮 Future Improvements

* Add real-time webcam input
* Implement feature tracking
* Estimate complete camera trajectory
* Add trajectory visualization
* Explore stereo visual odometry
* Study ORB-SLAM architecture

## 👨‍💻 Author

**Surya Pratap Singh Rathore**

B.Tech Student | AI/ML & Robotics Enthusiast

GitHub:
https://github.com/suryapsrathore339-hue

```
```
