# Computer Vision with OpenCV - C++ Projects

This folder contains a comprehensive collection of Computer Vision exercises and a multi-object augmented reality mini-project using OpenCV and C++.

## ?? Folder Structure

```
computer_vision_C++/
??? exercises/          # Learning exercises (TP1-TP8)
??? mini_project/       # Augmented Reality Multi-Object Detection Project
??? README.md          # This file
```

---

## ?? Exercises Folder

The `exercises/` folder contains progressive learning exercises covering various Computer Vision topics.

### ?? **exo1.cpp**
**Purpose:** Introduction to OpenCV basics
- **Topics:**
  - Loading and displaying images
  - Creating graphics windows
  - Applying 2D linear filters (convolution)
  - Basic image manipulation
- **Key Functions:** `cv::imread()`, `cv::imshow()`, `cv::filter2D()`

---

### ?? **Tp2.cpp**
**Purpose:** Video processing and color segmentation
- **Topics:**
  - Video stream capture and processing
  - Color space conversion (BGR to HSV)
  - Color-based segmentation (red object detection)
  - Real-time video processing
  - Frame resizing
- **Key Functions:** `cv::VideoCapture`, `cv::cvtColor()`, `cv::inRange()`

---

### ?? **TP3.cpp**
**Purpose:** Feature detection and matching
- **Topics:**
  - ORB (Oriented FAST and Rotated BRIEF) feature detector
  - Reference image database creation
  - Keypoint detection and descriptor computation
  - Feature matching between images
  - Building a reference database for object recognition
- **Key Functions:** `cv::ORB::create()`, `detectAndCompute()`, `BFMatcher`

---

### ?? **TP3_Partie1_Simple.cpp**
**Purpose:** Simplified version of TP3
- **Topics:**
  - Basic feature detection with ORB
  - Simplified reference image handling
  - Introduction to keypoints and descriptors
- **Use Case:** Learning foundation for feature-based object recognition

---

### ?? **TP4.cpp**
**Purpose:** Deep Learning - Image Classification
- **Topics:**
  - Pre-trained CNN model (GoogleNet) integration
  - Loading and using `.caffemodel` and `.prototxt` files
  - Image classification with confidence scores
  - Deep neural network inference
  - Working with 1000 ImageNet classes
- **Key Functions:** `cv::dnn::readNetFromCaffe()`, `blobFromImage()`, `net.forward()`

---

### ?? **TP5.cpp**
**Purpose:** Deep Learning - Object Detection
- **Topics:**
  - YOLO (You Only Look Once) object detection
  - Real-time multi-object detection
  - Bounding box visualization
  - Confidence scoring and class labeling
  - Drawing detection results with labels
- **Key Functions:** `cv::dnn::readNetFromDarknet()`, `drawBoundingBoxes()`

---

### ?? **TP6.cpp**
**Purpose:** Advanced object tracking with AKAZE
- **Topics:**
  - AKAZE feature detector (faster and more robust than ORB)
  - Object recognition in video streams
  - Homography computation and perspective transformation
  - Real-time object tracking
  - Trackbar for video navigation
- **Key Classes:** `ObjectTracker`
- **Key Functions:** `cv::AKAZE::create()`, `findHomography()`, `perspectiveTransform()`

---

### ?? **tp7.cpp**
**Purpose:** Optical flow and advanced tracking
- **Topics:**
  - Lucas-Kanade optical flow
  - Feature point tracking across frames
  - Combining feature detection with optical flow
  - Motion-based tracking optimization
  - Faster tracking by reducing feature redetection
- **Key Functions:** `cv::calcOpticalFlowPyrLK()`

---

### ?? **tp8.cpp**
**Purpose:** Augmented Reality with QR Code and OpenGL
- **Topics:**
  - QR code detection and decoding
  - Camera pose estimation (rotation and translation vectors)
  - 3D rendering with OpenGL and GLUT
  - Augmented reality overlay (3D objects on QR codes)
  - Mouse interaction for 3D rotation
  - Camera calibration matrix usage
- **Key Functions:** `cv::QRCodeDetector`, `solvePnP()`, `Rodrigues()`, GLUT rendering

---

### ?? **create_test_images.cpp**
**Purpose:** Utility to generate test reference images
- **Topics:**
  - Programmatically creating test images
  - Drawing shapes (rectangles, circles, triangles)
  - Adding text labels
  - Saving images for testing object detection
- **Use Case:** Quickly generate reference images for testing exercises

---

## ?? Mini Project Folder

The `mini_project/` folder contains a complete **Multi-Object Augmented Reality** application.

### ?? **Mini_projet.cpp**
**Purpose:** Main application entry point
- **Description:**
  - Real-time multi-object detection and tracking
  - Video overlay on detected objects
  - Performance monitoring with FPS graphs
  - Interactive controls (pause, restart, toggle features)
  - Comprehensive AR application demo

**Features:**
- ? Multi-object detection and tracking
- ? Video overlay on detected markers
- ? Real-time performance metrics
- ? Interactive keyboard controls
- ? Configurable detection parameters

**Keyboard Controls:**
- `ESC` - Quit application
- `SPACE` - Pause/Resume videos
- `R` - Restart all videos
- `D` - Toggle detailed mode
- `G` - Toggle FPS graph
- `B` - Toggle blending
- `S` - Save performance report
- `H` - Show help

---

### ?? **ReferenceDatabase.h**
**Purpose:** Manages reference object database
- **Description:**
  - Stores reference images and their features
  - Associates videos with reference objects
  - Handles feature detector selection (ORB, AKAZE, SIFT)
  - Loads configuration from `objects.txt` file
  - Manages keypoints and descriptors for all reference objects

**Key Responsibilities:**
- Load reference images from disk
- Extract and store features (keypoints + descriptors)
- Associate overlay videos with each reference object
- Provide object lookup by ID
- Support multiple feature detectors

---

### ?? **MultiObjectDetector.h**
**Purpose:** Detects and tracks multiple objects simultaneously
- **Description:**
  - Performs feature matching against all reference objects
  - Uses RANSAC for robust homography estimation
  - Implements optical flow for tracking optimization
  - Resolves overlapping detections
  - Provides match quality scores

**Key Features:**
- Full detection mode (feature matching)
- Fast tracking mode (optical flow)
- Configurable detection intervals
- Overlap resolution with confidence scoring
- Match quality metrics

**Configurable Parameters:**
- Minimum matches threshold
- Lowe ratio for feature matching
- RANSAC threshold
- Full detection interval

---

### ?? **VideoOverlayManager.h**
**Purpose:** Manages video overlay on detected objects
- **Description:**
  - Handles video playback for each detected object
  - Performs perspective transformation (homography)
  - Implements alpha blending for transparent overlays
  - Manages video synchronization and looping
  - Supports pause/resume/restart controls

**Key Features:**
- Perspective-correct video warping
- Alpha blending with configurable transparency
- Depth ordering (front-to-back rendering)
- Video state management (play/pause/restart)
- Automatic video looping

---

### ?? **PerformanceMonitor.h**
**Purpose:** Monitors and displays performance metrics
- **Description:**
  - Tracks FPS (frames per second) in real-time
  - Measures processing time for each module
  - Displays metrics overlay on video
  - Generates FPS history graphs
  - Creates detailed performance reports

**Metrics Tracked:**
- Frame rate (instant and average FPS)
- Detection time
- Tracking time
- Overlay rendering time
- Objects detected per frame
- Precision and recall (if ground truth available)

**Reporting:**
- On-screen display with customizable detail level
- Real-time FPS graph visualization
- Text report generation (`performance_report.txt`)

---

## ??? Technologies Used

- **OpenCV 4.x** - Core computer vision library
- **C++14** - Programming language
- **OpenGL/GLUT** - 3D rendering (TP8)
- **Visual Studio** - Development environment

### OpenCV Modules Used:
- `opencv_core` - Core functionality
- `opencv_imgproc` - Image processing
- `opencv_imgcodecs` - Image I/O
- `opencv_videoio` - Video capture
- `opencv_features2d` - Feature detection
- `opencv_calib3d` - Camera calibration and 3D
- `opencv_dnn` - Deep neural networks
- `opencv_video` - Video analysis (optical flow)

---

## ?? Learning Path

### Beginner Level
1. **exo1.cpp** - Image basics
2. **Tp2.cpp** - Video processing
3. **create_test_images.cpp** - Utility script

### Intermediate Level
4. **TP3_Partie1_Simple.cpp** - Basic features
5. **TP3.cpp** - Feature matching
6. **TP4.cpp** - Deep learning basics
7. **TP5.cpp** - Object detection

### Advanced Level
8. **TP6.cpp** - AKAZE tracking
9. **tp7.cpp** - Optical flow
10. **tp8.cpp** - AR with QR codes
11. **Mini Project** - Complete AR system

---

## ?? Quick Start

### Prerequisites
```cpp
// Install OpenCV 4.x
// Configure Visual Studio project with OpenCV paths
// For TP8: Install GLUT library
```

### Running an Exercise
1. Open the `.cpp` file in Visual Studio
2. Set as startup project
3. Compile in **Release x64** mode
4. Run (F5)

### Running Mini Project
1. Navigate to `mini_project/` folder
2. Prepare reference images and videos
3. Edit `objects.txt` configuration file
4. Run `Mini_projet.cpp`
5. Point camera at reference images

---

## ?? Project Progression

| Exercise | Topic | Difficulty | Key Concepts |
|----------|-------|------------|--------------|
| exo1 | Image I/O | ? | Load, display, filter |
| Tp2 | Video & Color | ?? | Video capture, HSV, segmentation |
| TP3 | Features | ??? | ORB, keypoints, matching |
| TP4 | DNN Classification | ??? | Pre-trained models, inference |
| TP5 | Object Detection | ???? | YOLO, bounding boxes |
| TP6 | AKAZE Tracking | ???? | Homography, tracking |
| tp7 | Optical Flow | ???? | Lucas-Kanade, motion |
| tp8 | AR + OpenGL | ????? | QR codes, pose, 3D rendering |
| Mini Project | Full AR System | ????? | Multi-object, video overlay, metrics |

---

## ?? Notes

- All exercises use absolute paths - update paths to match your system
- Reference images should be placed in appropriate folders
- Mini project requires camera access
- Compiled executables are in `x64/Release/` folder
- Configuration files are in `cars_dataset/` folder

---

## ????? Author

**Abdelaziz LOUNES**  
*Computer Vision Practical Work - 2025*

---

## ?? Further Reading

- [OpenCV Documentation](https://docs.opencv.org/)
- [Feature Detection Algorithms](https://docs.opencv.org/4.x/db/d27/tutorial_py_table_of_contents_feature2d.html)
- [Deep Learning with OpenCV](https://docs.opencv.org/4.x/d2/d58/tutorial_table_of_content_dnn.html)
- [Camera Calibration and 3D Reconstruction](https://docs.opencv.org/4.x/d9/db7/tutorial_py_table_of_contents_calib3d.html)

---

*This project demonstrates progressive learning in Computer Vision, from basic image operations to advanced augmented reality applications.*
