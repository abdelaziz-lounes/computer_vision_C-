//#include <opencv2/opencv.hpp>
//#include <opencv2/ml.hpp>
//#include <iostream>
//#include <vector>
//#include <random>
//
//// ===== Exercise 1 =====
//void exercise1() {
//    // 1. Load the image (full path given)
//    cv::Mat img = cv::imread("C:/Users/abdal/Downloads/images/landscape.jpg");
//
//    // 2. Check if the loaded image is empty
//    if (img.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/meria/Downloads/landscape.jpg" << std::endl;
//        return;
//    }
//
//    // 3. Create a graphics window
//    cv::namedWindow("Landscape", cv::WINDOW_AUTOSIZE);
//
//    // 4. Display the image in the graphics window
//    cv::imshow("Landscape", img);
//
//    // 5. Close the window when a keyboard key is pressed
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 2 =====
//void exercise2() {
//    // 1. Declare source image, destination image, and kernel matrix
//    cv::Mat src, dst, kernel;
//
//    // 2. Initialize the 3x3 kernel with value 1/9
//    kernel = cv::Mat::ones(3, 3, CV_32F) / 9.0f;
//
//    // 3. Load the image "plane.jpg"
//    src = cv::imread("C:/Users/abdal/Downloads/images/plane.jpg");
//
//    // 4. Check if the image is not empty
//    if (src.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/abdal/Downloads/images/plane.jpg" << std::endl;
//        return;
//    }
//
//    // 5. Apply a linear 2D filter using the predefined kernel
//    cv::filter2D(src, dst, -1, kernel);
//
//    // 6. Display the source and destination images
//    cv::namedWindow("Source - plane.jpg", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Filtered - plane.jpg", cv::WINDOW_AUTOSIZE);
//    cv::imshow("Source - plane.jpg", src);
//    cv::imshow("Filtered - plane.jpg", dst);
//
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 3 =====
//void exercise3() {
//    // 1. Load and verify the image "monalisa.jpg"
//    cv::Mat src = cv::imread("C:/Users/abdal/Downloads/images/monalisa.jpg");
//    if (src.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/abdal/Downloads/images/monalisa.jpg" << std::endl;
//        return;
//    }
//
//    // 2. Apply Gaussian filter (kernel size 5x5)
//    cv::Mat gauss;
//    cv::GaussianBlur(src, gauss, cv::Size(5, 5), 0);
//
//    // 3. Apply Median filter (kernel size 5)
//    cv::Mat median;
//    cv::medianBlur(src, median, 5);
//
//    // 4. Apply Bilateral filter (diameter 15, color sigma 30, space sigma 7.5)
//    cv::Mat bilateral;
//    cv::bilateralFilter(src, bilateral, 15, 30, 7.5);
//
//    // 5. Display the three result images
//    cv::namedWindow("Gaussian Filter", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Median Filter", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Bilateral Filter", cv::WINDOW_AUTOSIZE);
//    cv::imshow("Gaussian Filter", gauss);
//    cv::imshow("Median Filter", median);
//    cv::imshow("Bilateral Filter", bilateral);
//
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 4 =====
//void exercise4() {
//    // 1. Load and verify the image "apple.png"
//    cv::Mat src = cv::imread("C:/Users/abdal/Downloads/images/apple.png");
//    if (src.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/abdal/Downloads/images/apple.png" << std::endl;
//        return;
//    }
//
//    // 2. Define a square structuring element of size 7
//    cv::Mat element = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(7, 7));
//
//    // 3. Dilate the source image using the structuring element
//    cv::Mat dilated;
//    cv::dilate(src, dilated, element);
//
//    // 4. Erode the source image using the same structuring element
//    cv::Mat eroded;
//    cv::erode(src, eroded, element);
//
//    // 5. Display the source, dilated, and eroded images
//    cv::namedWindow("Source - apple.png", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Dilated - apple.png", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Eroded - apple.png", cv::WINDOW_AUTOSIZE);
//    cv::imshow("Source - apple.png", src);
//    cv::imshow("Dilated - apple.png", dilated);
//    cv::imshow("Eroded - apple.png", eroded);
//
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 5 =====
//void exercise5() {
//    // 1. Load and verify the image "tiger.jpg"
//    cv::Mat src = cv::imread("C:/Users/abdal/Downloads/images/tiger.jpg");
//    if (src.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/abdal/Downloads/images/tiger.jpg" << std::endl;
//        return;
//    }
//
//    // 2. Convert the source image to grayscale
//    cv::Mat gray;
//    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
//
//    // 3. Apply binary thresholding (threshold=100, max=255)
//    cv::Mat thresh;
//    cv::threshold(gray, thresh, 100, 255, cv::THRESH_BINARY);
//
//    // 4. Display the source and thresholded images
//    cv::namedWindow("Source - tiger.jpg", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Thresholded - tiger.jpg", cv::WINDOW_AUTOSIZE);
//    cv::imshow("Source - tiger.jpg", src);
//    cv::imshow("Thresholded - tiger.jpg", thresh);
//
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 6 =====
//void exercise6() {
//    // 1. Load and verify the image "building.jpg"
//    cv::Mat src = cv::imread("C:/Users/abdal/Downloads/images/building.jpg");
//    if (src.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/abdal/Downloads/images/building.jpg" << std::endl;
//        return;
//    }
//
//    // 2. Convert the source image to grayscale
//    cv::Mat gray;
//    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
//
//    // 3. Apply Laplacian filter (kernel size 3, destination depth CV_16S)
//    cv::Mat laplacian16S;
//    cv::Laplacian(gray, laplacian16S, CV_16S, 3);
//
//    // 4. Scale, take absolute values, and convert to 8-bit
//    cv::Mat laplacianAbs;
//    cv::convertScaleAbs(laplacian16S, laplacianAbs);
//
//    // 5. Apply Canny edge detection (thresholds 20 and 110)
//    cv::Mat canny;
//    cv::Canny(gray, canny, 20, 110);
//
//    // 6. Display the source, Laplacian, and Canny images
//    cv::namedWindow("Source - building.jpg", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Laplacian - building.jpg", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Canny - building.jpg", cv::WINDOW_AUTOSIZE);
//    cv::imshow("Source - building.jpg", src);
//    cv::imshow("Laplacian - building.jpg", laplacianAbs);
//    cv::imshow("Canny - building.jpg", canny);
//
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 7 =====
//void exercise7() {
//    // 1. Load and verify the image "bird.jpg"
//    cv::Mat src = cv::imread("C:/Users/abdal/Downloads/images/bird.jpg");
//    if (src.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/abdal/Downloads/images/bird.jpg" << std::endl;
//        return;
//    }
//
//    // 2. Convert the image to grayscale
//    cv::Mat gray;
//    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
//
//    // 3. Call the predefined histogram equalization function
//    cv::Mat equalized;
//    cv::equalizeHist(gray, equalized);
//
//    // 4. Display the source and result images
//    cv::namedWindow("Source - bird.jpg", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Equalized - bird.jpg", cv::WINDOW_AUTOSIZE);
//    cv::imshow("Source - bird.jpg", src);
//    cv::imshow("Equalized - bird.jpg", equalized);
//
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 8 =====
//void exercise8() {
//    // 1. Load and verify the image "bus.jpg" and its template "bus_template.png"
//    cv::Mat src = cv::imread("C:/Users/abdal/Downloads/images/bus.jpg");
//    cv::Mat templ = cv::imread("C:/Users/abdal/Downloads/images/bus_template.png");
//    if (src.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/abdal/Downloads/images/bus.jpg" << std::endl;
//        return;
//    }
//    if (templ.empty()) {
//        std::cerr << "Error: Could not load template at C:/Users/abdal/Downloads/images/bus_template.png" << std::endl;
//        return;
//    }
//
//    // 2. Perform template matching using normalized squared differences
//    cv::Mat result;
//    cv::matchTemplate(src, templ, result, cv::TM_CCOEFF_NORMED);
//
//    // 3. Find the best match location
//    double minVal, maxVal;
//    cv::Point minLoc, maxLoc;
//    cv::minMaxLoc(result, &minVal, &maxVal, &minLoc, &maxLoc);
//    cv::Point matchLoc = maxLoc;
//
//    // 4. Draw a rectangle around the matched region in the source image
//    cv::Mat srcWithRect = src.clone();
//    cv::rectangle(srcWithRect, matchLoc, cv::Point(matchLoc.x + templ.cols, matchLoc.y + templ.rows), cv::Scalar(0, 255, 0), 2);
//
//    // 5. Display the source (with rectangle), result, and template images
//    cv::namedWindow("Source - bus.jpg (Matched)", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Matching Result", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Template - bus_template.png", cv::WINDOW_AUTOSIZE);
//    cv::imshow("Source - bus.jpg (Matched)", srcWithRect);
//    cv::imshow("Matching Result", result);
//    cv::imshow("Template - bus_template.png", templ);
//
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 9 =====
//void exercise9() {
//    // 1. Load and verify the image "porsche.jpg"
//    cv::Mat src = cv::imread("C:/Users/abdal/Downloads/images/porsche.jpg");
//    if (src.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/abdal/Downloads/images/porsche.jpg" << std::endl;
//        return;
//    }
//
//    // 2. Convert the image to grayscale
//    cv::Mat gray;
//    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
//
//    // 3. Apply Canny edge detection (thresholds 100 and 200)
//    cv::Mat edges;
//    cv::Canny(gray, edges, 100, 200);
//
//    // 4. Find contours from the Canny output
//    std::vector<std::vector<cv::Point>> contours;
//    std::vector<cv::Vec4i> hierarchy;
//    cv::findContours(edges, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
//
//    // 5. Draw the contours on a blank image
//    cv::Mat contourImg = cv::Mat::zeros(src.size(), src.type());
//    cv::drawContours(contourImg, contours, -1, cv::Scalar(0, 255, 0), 2);
//
//    // 6. Display the source and contour images
//    cv::namedWindow("Source - porsche.jpg", cv::WINDOW_AUTOSIZE);
//    cv::namedWindow("Contours - porsche.jpg", cv::WINDOW_AUTOSIZE);
//    cv::imshow("Source - porsche.jpg", src);
//    cv::imshow("Contours - porsche.jpg", contourImg);
//
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 10 =====
//void exercise10() {
//    const int width = 500;
//    const int height = 500;
//    const int numPoints = 30; // Number of random points per iteration
//
//    // Random number generators for x and y
//    std::random_device rd;
//    std::mt19937 gen(rd());
//    std::uniform_int_distribution<> disX(width / 4, 3 * width / 4);
//    std::uniform_int_distribution<> disY(height / 4, 3 * height / 4);
//
//    while (true) {
//        // 1. Declare a blank image
//        cv::Mat img = cv::Mat::zeros(height, width, CV_8UC3);
//
//        // 2. Create a vector of random points
//        std::vector<cv::Point> points;
//        for (int i = 0; i < numPoints; ++i) {
//            int x = disX(gen);
//            int y = disY(gen);
//            points.emplace_back(x, y);
//        }
//
//        // 3. Calculate the convex hull
//        std::vector<cv::Point> hull;
//        cv::convexHull(points, hull);
//
//        // 4. Draw all random points
//        for (const auto& pt : points) {
//            cv::circle(img, pt, 3, cv::Scalar(255, 0, 0), cv::FILLED);
//        }
//
//        // 5. Draw the convex hull
//        std::vector<std::vector<cv::Point>> hulls{ hull };
//        cv::polylines(img, hulls, true, cv::Scalar(0, 255, 0), 2);
//
//        // 6. Display the result
//        cv::imshow("Convex Hull - Random Points", img);
//
//        // Break the loop if a key is pressed
//        if (cv::waitKey(0) >= 0) break;
//    }
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 11 =====
//void exercise11() {
//    // 1. Load and verify the images
//    cv::Mat img1 = cv::imread("C:/Users/abdal/Downloads/images/box.png");
//    cv::Mat img2 = cv::imread("C:/Users/abdal/Downloads/images/box_in_scene.png");
//    if (img1.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/abdal/Downloads/images/box.png" << std::endl;
//        return;
//    }
//    if (img2.empty()) {
//        std::cerr << "Error: Could not load image at C:/Users/abdal/Downloads/images/box_in_scene.png" << std::endl;
//        return;
//    }
//
//    // 2. Declare ORB detector and detect keypoints
//    cv::Ptr<cv::ORB> orb = cv::ORB::create();
//    std::vector<cv::KeyPoint> keypoints1, keypoints2;
//    orb->detect(img1, keypoints1);
//    orb->detect(img2, keypoints2);
//
//    // 3. Compute descriptors
//    cv::Mat descriptors1, descriptors2;
//    orb->compute(img1, keypoints1, descriptors1);
//    orb->compute(img2, keypoints2, descriptors2);
//
//    // 4. Declare Brute Force matcher (L2 norm) and match descriptors
//    cv::BFMatcher matcher(cv::NORM_L2, false);
//    std::vector<cv::DMatch> matches;
//    matcher.match(descriptors1, descriptors2, matches);
//
//    // 5. Draw matches and display result
//    cv::Mat imgMatches;
//    cv::drawMatches(img1, keypoints1, img2, keypoints2, matches, imgMatches);
//
//    cv::namedWindow("ORB Descriptor Matching", cv::WINDOW_AUTOSIZE);
//    cv::imshow("ORB Descriptor Matching", imgMatches);
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 12 =====
//void exercise12() {
//    // 1. Declare a 512x512 image and initialize to 0
//    const int width = 512, height = 512;
//    cv::Mat img = cv::Mat::zeros(height, width, CV_8UC3);
//
//    // 2. Declare a vector of labels {1, 2, 3, 4}
//    cv::Mat labels = (cv::Mat_<int>(4, 1) << 1, 2, 3, 4);
//
//    // 3. Declare a training matrix with the given points
//    cv::Mat trainingData = (cv::Mat_<float>(4, 2) <<
//        501, 10,
//        255, 10,
//        501, 255,
//        10, 501
//        );
//
//    // 4. Set up SVM: C_SVC, linear kernel, termination criteria: 100 iterations
//    cv::Ptr<cv::ml::SVM> svm = cv::ml::SVM::create();
//    svm->setType(cv::ml::SVM::C_SVC);
//    svm->setKernel(cv::ml::SVM::LINEAR);
//    svm->setTermCriteria(cv::TermCriteria(cv::TermCriteria::MAX_ITER, 100, 1e-6));
//
//    // 5. Train the SVM
//    svm->train(trainingData, cv::ml::ROW_SAMPLE, labels);
//
//    // 6. Classify each pixel and color according to prediction
//    for (int y = 0; y < height; ++y) {
//        for (int x = 0; x < width; ++x) {
//            cv::Mat sample = (cv::Mat_<float>(1, 2) << x, y);
//            int response = (int)svm->predict(sample);
//            cv::Vec3b color;
//            switch (response) {
//            case 1: color = cv::Vec3b(255, 0, 0); break;   // Blue
//            case 2: color = cv::Vec3b(0, 255, 0); break;   // Green
//            case 3: color = cv::Vec3b(0, 0, 255); break;   // Red
//            case 4: color = cv::Vec3b(0, 255, 255); break; // Yellow
//            default: color = cv::Vec3b(0, 0, 0); break;
//            }
//            img.at<cv::Vec3b>(y, x) = color;
//        }
//    }
//
//    // 7. Draw training points
//    cv::circle(img, cv::Point(501, 10), 5, cv::Scalar(255, 255, 255), cv::FILLED);
//    cv::circle(img, cv::Point(255, 10), 5, cv::Scalar(255, 255, 255), cv::FILLED);
//    cv::circle(img, cv::Point(501, 255), 5, cv::Scalar(255, 255, 255), cv::FILLED);
//    cv::circle(img, cv::Point(10, 501), 5, cv::Scalar(255, 255, 255), cv::FILLED);
//
//    // Show result
//    cv::namedWindow("SVM Classification", cv::WINDOW_AUTOSIZE);
//    cv::imshow("SVM Classification", img);
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//// ===== Exercise 13 =====
//void onTrackbarSlide(int pos, void* userdata) {
//    cv::VideoCapture* cap = reinterpret_cast<cv::VideoCapture*>(userdata);
//    cap->set(cv::CAP_PROP_POS_FRAMES, pos);
//}
//
//void exercise13() {
//    std::cout << "--- EXO 13 ---" << std::endl;
//    cv::VideoCapture cap("C:/Users/abdal/Downloads/video/video.mp4");
//    if (!cap.isOpened()) {
//        std::cerr << "ERROR: Could not open video" << std::endl;
//        return;
//    }
//    const std::string window_name = "Video Player";
//    const std::string trackbar_name = "Progress";
//    cv::namedWindow(window_name, cv::WINDOW_AUTOSIZE);
//    int frame_count = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_COUNT));
//    if (frame_count <= 0) {
//        std::cerr << "Error: Video file contains no frames or frame count is invalid (" << frame_count << ")." << std::endl;
//        cap.release();
//        cv::destroyAllWindows();
//        return;
//    }
//    int sliderPos = 0;
//    cv::createTrackbar(trackbar_name, window_name, &sliderPos, frame_count - 1, onTrackbarSlide, &cap);
//    cv::Mat frame;
//    int current_frame;
//    std::cout << "Video running. Press ESC to stop..." << std::endl;
//    while (true) {
//        cap >> frame;
//        if (frame.empty()) break;
//        cv::imshow(window_name, frame);
//        current_frame = static_cast<int>(cap.get(cv::CAP_PROP_POS_FRAMES));
//        cv::setTrackbarPos(trackbar_name, window_name, current_frame);
//        if (cv::waitKey(40) == 27) break;
//    }
//    cap.release();
//    cv::destroyAllWindows();
//}
//
//
//// ===== Exercise 14 =====
//void showMenu() {
//    std::cout << "\n===== Image Processing Menu =====\n";
//    std::cout << "1. Affichage d'une image\n";
//    std::cout << "2. Filtrage lineaire\n";
//    std::cout << "3. Lissage de l'image\n";
//    std::cout << "4. Morphologie mathematique\n";
//    std::cout << "5. Seuillage de l'image\n";
//    std::cout << "6. Detection de contours (Laplacien/Canny)\n";
//    std::cout << "7. Egalisation d'histogrammes\n";
//    std::cout << "8. Appariement d'images (template matching)\n";
//    std::cout << "9. Detection de contours (segmentation)\n";
//    std::cout << "10. Enveloppe convexe\n";
//    std::cout << "11. Appariement des descripteurs (ORB)\n";
//    std::cout << "12. Classification de points avec SVM\n";
//    std::cout << "13. Lecture video et interface graphique\n";
//    std::cout << "0. Quitter\n";
//    std::cout << "Choisissez une option : ";
//}
//
//int main() {
//    int choix = -1;
//    do {
//        showMenu();
//        std::cin >> choix;
//        switch (choix) {
//        case 1: exercise1(); break;
//        case 2: exercise2(); break;
//        case 3: exercise3(); break;
//        case 4: exercise4(); break;
//        case 5: exercise5(); break;
//        case 6: exercise6(); break;
//        case 7: exercise7(); break;
//        case 8: exercise8(); break;
//        case 9: exercise9(); break;
//        case 10: exercise10(); break;
//        case 11: exercise11(); break;
//        case 12: exercise12(); break;
//        case 13: exercise13(); break;
//        case 0: std::cout << "Fin du programme.\n"; break;
//        default: std::cout << "Option invalide. Veuillez reessayer.\n"; break;
//        }
//    } while (choix != 0);
//    return 0;
//}