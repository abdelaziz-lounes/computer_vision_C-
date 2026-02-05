#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using std::cout;
using std::endl;
using std::string;

void createTestReferenceImages() {
    string outputPath = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/images";
    cout << "Création d'images de référence de test dans: " << outputPath << endl;
    
    // Créer le dossier s'il n'existe pas
    system(("mkdir \"" + outputPath + "\" 2>nul").c_str());
    
    // Image 1: Rectangle rouge
    Mat img1 = Mat::zeros(400, 400, CV_8UC3);
    rectangle(img1, Rect(100, 100, 200, 200), Scalar(0, 0, 255), -1);
    circle(img1, Point(200, 200), 30, Scalar(255, 255, 255), -1);
    putText(img1, "REF 1", Point(160, 210), FONT_HERSHEY_SIMPLEX, 1.5, Scalar(0, 0, 0), 3);
    imwrite(outputPath + "/ref1.jpg", img1);
    
    // Image 2: Cercle vert
    Mat img2 = Mat::zeros(400, 400, CV_8UC3);
    circle(img2, Point(200, 200), 100, Scalar(0, 255, 0), -1);
    rectangle(img2, Rect(170, 170, 60, 60), Scalar(255, 255, 255), -1);
    putText(img2, "REF 2", Point(160, 210), FONT_HERSHEY_SIMPLEX, 1.5, Scalar(0, 0, 0), 3);
    imwrite(outputPath + "/ref2.jpg", img2);
    
    // Image 3: Triangle bleu
    Mat img3 = Mat::zeros(400, 400, CV_8UC3);
    vector<Point> triangle;
    triangle.push_back(Point(200, 50));
    triangle.push_back(Point(100, 300));
    triangle.push_back(Point(300, 300));
    fillPoly(img3, triangle, Scalar(255, 0, 0));
    putText(img3, "REF 3", Point(160, 210), FONT_HERSHEY_SIMPLEX, 1.5, Scalar(255, 255, 255), 3);
    imwrite(outputPath + "/ref3.jpg", img3);
    
    // Image 4: Forme complexe avec motifs
    Mat img4 = Mat::zeros(400, 400, CV_8UC3);
    rectangle(img4, Rect(50, 50, 300, 150), Scalar(255, 255, 0), -1);
    circle(img4, Point(200, 250), 75, Scalar(255, 0, 255), -1);
    // Ajouter quelques détails pour plus de points d'intérêt
    for (int i = 0; i < 5; i++) {
        circle(img4, Point(75 + i * 50, 125), 10, Scalar(0, 0, 0), -1);
    }
    putText(img4, "REF 4", Point(160, 125), FONT_HERSHEY_SIMPLEX, 1.2, Scalar(0, 0, 0), 3);
    imwrite(outputPath + "/ref4.jpg", img4);
    
    // Image 5: Motif géométrique
    Mat img5 = Mat::zeros(400, 400, CV_8UC3);
    // Créer un motif en échiquier coloré
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            Scalar color = ((i + j) % 2 == 0) ? Scalar(128, 128, 128) : Scalar(255, 255, 255);
            if (i >= 2 && i <= 5 && j >= 2 && j <= 5) {
                color = Scalar(0, 255, 255); // Zone centrale en jaune
            }
            rectangle(img5, Rect(j * 50, i * 50, 50, 50), color, -1);
        }
    }
    putText(img5, "REF 5", Point(160, 210), FONT_HERSHEY_SIMPLEX, 1.5, Scalar(255, 0, 0), 3);
    imwrite(outputPath + "/ref5.jpg", img5);
    
    cout << "Images de référence créées:" << endl;
    cout << "- ref1.jpg: Rectangle rouge avec cercle blanc" << endl;
    cout << "- ref2.jpg: Cercle vert avec carré blanc" << endl;
    cout << "- ref3.jpg: Triangle bleu" << endl;
    cout << "- ref4.jpg: Forme complexe jaune et magenta" << endl;
    cout << "- ref5.jpg: Motif géométrique en échiquier" << endl;
}

int main() {
    cout << "=== Création d'images de test pour TP3 ===" << endl << endl;
    
    createTestReferenceImages();
    
    cout << endl << "Voulez-vous visualiser les images créées ? (Appuyez sur une touche...)" << endl;
    std::cin.get();
    
    // Afficher les images créées
    string imagePath = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/images";
    for (int i = 1; i <= 5; i++) {
        string filename = imagePath + "/ref" + std::to_string(i) + ".jpg";
        Mat img = imread(filename);
        if (!img.empty()) {
            string windowName = "Image de référence " + std::to_string(i);
            namedWindow(windowName, WINDOW_AUTOSIZE);
            imshow(windowName, img);
            
            // Calculer et afficher les points d'intérêt ORB
            Ptr<ORB> detector = ORB::create(1000);
            vector<KeyPoint> keypoints;
            Mat descriptors;
            Mat gray;
            cvtColor(img, gray, COLOR_BGR2GRAY);
            detector->detectAndCompute(gray, noArray(), keypoints, descriptors);
            
            Mat imgWithKeypoints;
            drawKeypoints(img, keypoints, imgWithKeypoints, Scalar(0, 255, 0));
            string keypointWindow = "Points d'intérêt - " + std::to_string(i) + " (" + std::to_string(keypoints.size()) + " points)";
            namedWindow(keypointWindow, WINDOW_AUTOSIZE);
            imshow(keypointWindow, imgWithKeypoints);
        }
    }
    
    cout << "Appuyez sur une touche pour fermer..." << endl;
    waitKey(0);
    cv::destroyAllWindows();
    
    cout << endl << "Images créées avec succès!" << endl;
    cout << "Vous pouvez maintenant lancer TP3 pour tester le tracking." << endl;
    
    return 0;
}