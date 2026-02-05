//#include <opencv2/opencv.hpp>
//#include <iostream>
//#include <atomic>
//#include <fstream>
//
//using namespace std;
//
//static std::atomic<int> seekFrame(-1); // safe seek requested by trackbar
//
//static void Partie1() {
//    cv::VideoCapture cap("C:/Users/abdal/source/repos/TP1_exo1/x64/Release/data/videoTuto2.MOV");
//    if (!cap.isOpened()) {
//        cout << "Erreur : impossible d'ouvrir le flux vidéo !" << endl;
//        return;
//    }
//    cv::Mat frame, frame_resized, frame_hsv, mask, result;
//    while (true) {
//        cap >> frame;
//        if (frame.empty()) break;
//        //Redimensionner l'image à 320x240
//        cv::resize(frame, frame_resized, cv::Size(320, 240), 0, 0, cv::INTER_LINEAR);
//        //Conversion en HSV
//        cv::cvtColor(frame_resized, frame_hsv, cv::COLOR_BGR2HSV);
//        //Définir les intervalles de la couleur rouge (en deux parties dans l'espace HSV)
//        cv::Scalar lower_red1(0, 100, 100);
//        cv::Scalar upper_red1(10, 255, 255);
//        cv::Scalar lower_red2(160, 100, 100);
//        cv::Scalar upper_red2(179, 255, 255);
//        //Créer deux masques et les combiner
//        cv::Mat mask1, mask2;
//        cv::inRange(frame_hsv, lower_red1, upper_red1, mask1);
//        cv::inRange(frame_hsv, lower_red2, upper_red2, mask2);
//        mask = mask1 | mask2;
//        //Appliquer le masque sur l'image originale
//        cv::bitwise_and(frame_resized, frame_resized, result, mask);
//        //Afficher le flux vidéo et le résultat
//        cv::imshow("Flux vidéo (redimensionné)", frame_resized);
//        cv::imshow("Segmentation rouge", result);
//        //Quitter avec 'q' ou ESC
//        char c = (char)cv::waitKey(30);
//        if (c == 'q' || c == 27) break;
//    }
//    //Sauvegarder le résultat final dans le dossier Release
//    cv::imwrite("C:/Users/abdal/source/repos/TP1_exo1/x64/Release/data/red_segmented.png", result);
//    cap.release();
//    cv::destroyAllWindows();
//}
//
//static void Partie2() {
//    cv::Mat segmented = cv::imread("C:/Users/abdal/source/repos/TP1_exo1/x64/Release/data/red_segmented.png");
//    if (segmented.empty()) {
//        cout << "Erreur : impossible de charger red_segmented.png !" << endl;
//        return;
//    }
//    cv::Mat gray, closed, edges, dilated;
//    //Conversion en niveaux de gris
//    cv::cvtColor(segmented, gray, cv::COLOR_BGR2GRAY);
//    //Appliquer une fermeture morphologique (élément carré 7x7, ancrage (3,3))
//    cv::Mat element = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(7, 7), cv::Point(3, 3));
//    cv::morphologyEx(gray, closed, cv::MORPH_CLOSE, element);
//    //Détection des contours avec Canny (seuils 100 et 200, opérateur ouverture = 3)
//    cv::Canny(closed, edges, 100, 200, 3);
//    //Dilater pour fermer les discontinuités (élément carré 7x7)
//    cv::dilate(edges, dilated, element);
//    //Trouver les contours externes avec approx. Teh-Chin
//    vector<vector<cv::Point>> contours;
//    vector<cv::Vec4i> hierarchy;
//    cv::findContours(dilated, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_TC89_L1);
//    //Dessiner les contours détectés
//    cv::Mat contourImage = cv::Mat::zeros(segmented.size(), CV_8UC3);
//    for (size_t i = 0; i < contours.size(); i++) {
//        cv::drawContours(contourImage, contours, static_cast<int>(i), cv::Scalar(0, 255, 0), 2);
//    }
//    //Afficher les images
//    cv::imshow("Image segmentée (Partie1)", segmented);
//    cv::imshow("Contours détectés", edges);
//    cv::imshow("Contours reconstitués", contourImage);
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
//static void Partie3() {
//    cv::Mat segmented = cv::imread("C:/Users/abdal/source/repos/TP1_exo1/x64/Release/data/red_segmented.png");
//    if (segmented.empty()) {
//        cout << "Erreur : impossible de charger red_segmented.png !" << endl;
//        return;
//    }
//    cv::Mat gray, closed, edges, dilated;
//    cv::cvtColor(segmented, gray, cv::COLOR_BGR2GRAY);
//    //Fermeture morphologique pour uniformiser les régions
//    cv::Mat element = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(7, 7), cv::Point(3, 3));
//    cv::morphologyEx(gray, closed, cv::MORPH_CLOSE, element);
//    //Détection des contours
//    cv::Canny(closed, edges, 100, 200, 3);
//    cv::dilate(edges, dilated, element);
//    //Trouver tous les contours externes
//    vector<vector<cv::Point>> contours;
//    vector<cv::Vec4i> hierarchy;
//    cv::findContours(dilated, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
//    //Filtrer les contours par surface (>500)
//    vector<vector<cv::Point>> filteredContours;
//    for (const auto& c : contours) {
//        double area = cv::contourArea(c);
//        if (area >= 500) {
//            filteredContours.push_back(c);
//        }
//    }
//    cv::Mat filteredImage = cv::Mat::zeros(segmented.size(), CV_8UC3);
//    for (size_t i = 0; i < filteredContours.size(); ++i) {
//        cv::drawContours(filteredImage, filteredContours, static_cast<int>(i), cv::Scalar(0, 255, 0), 2);
//    }
//    cv::imshow("Contours filtrés par surface", filteredImage);
//    //Calculer l'enveloppe convexe des contours filtrés
//    vector<vector<cv::Point>> convexHulls(filteredContours.size());
//    for (size_t i = 0; i < filteredContours.size(); i++) {
//        cv::convexHull(filteredContours[i], convexHulls[i]);
//    }
//    cv::Mat hullImage = cv::Mat::zeros(segmented.size(), CV_8UC3);
//    for (const auto& hull : convexHulls) {
//        cv::polylines(hullImage, hull, true, cv::Scalar(0, 255, 255), 2);
//    }
//    cv::imshow("Enveloppe convexe", hullImage);
//    //Remplir l'objet détecté avec la couleur rouge
//    cv::Mat finalImage = segmented.clone();
//    for (const auto& hull : convexHulls) {
//        cv::fillPoly(finalImage, vector<vector<cv::Point>>{hull}, cv::Scalar(0, 0, 255));
//    }
//    cv::imshow("Objet recadré et rempli en rouge", finalImage);
//    cv::waitKey(0);
//    cv::destroyAllWindows();
//}
//
////Callback pour le trackbar: request a seek by storing position in atomic
//static void onTrackbar(int pos, void* userdata) {
//    seekFrame.store(pos);
//}
//
//static void Partie4() {
//    string videoPath = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/data/videoTuto2.MOV";
//    cv::VideoCapture cap(videoPath);
//    if (!cap.isOpened()) {
//        cout << "Erreur : impossible d'ouvrir le flux vidéo !" << endl;
//        return;
//    }
//
//    int totalFrames = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_COUNT));
//    double fps = cap.get(cv::CAP_PROP_FPS);
//    int delay = (fps > 0) ? (int)(1000.0 / fps) : 40;
//    
//    string windowName = "Partie 4 - Contrôle vidéo avec curseur";
//    cv::namedWindow(windowName, cv::WINDOW_AUTOSIZE);
//
//    // Créer le trackbar seulement si on a des frames valides
//    bool useTrackbar = (totalFrames > 1);
//    if (useTrackbar) {
//        cv::createTrackbar("Progression", windowName, nullptr, totalFrames - 1, onTrackbar, nullptr);
//    }
//
//    cout << "Appuyez sur une touche pour démarrer la vidéo..." << endl;
//    cv::waitKey(0);
//
//    cap.set(cv::CAP_PROP_POS_FRAMES, 0);
//    cv::Mat frame;
//
//    while (true) {
//        // Vérifier les demandes de seek du trackbar
//        int requested = seekFrame.exchange(-1);
//        if (useTrackbar && requested >= 0) {
//            cap.set(cv::CAP_PROP_POS_FRAMES, requested);
//        }
//
//        // Lire la frame
//        cap >> frame;
//        if (frame.empty()) {
//            // Fin de vidéo - remettre à zéro
//            cap.set(cv::CAP_PROP_POS_FRAMES, 0);
//            if (useTrackbar) {
//                cv::setTrackbarPos("Progression", windowName, 0);
//            }
//            cout << "Fin de la vidéo. Appuyez sur une touche pour redémarrer ou ESC pour quitter." << endl;
//            char c = (char)cv::waitKey(0);
//            if (c == 27) break;
//            continue;
//        }
//
//        // Obtenir le numéro de frame actuel
//        int currentFrame = static_cast<int>(cap.get(cv::CAP_PROP_POS_FRAMES));
//        
//        // Ajouter le texte du numéro de frame
//        string frameText = "Frame: " + to_string(currentFrame);
//        cv::putText(frame, frameText, cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 1.0, cv::Scalar(0, 255, 0), 2);
//
//        // Afficher la frame
//        cv::imshow(windowName, frame);
//
//        // Mettre à jour le trackbar de manière sécurisée
//        if (useTrackbar) {
//            cv::setTrackbarPos("Progression", windowName, currentFrame);
//        }
//
//        // Attendre la prochaine frame ou une touche
//        char c = (char)cv::waitKey(delay);
//        if (c == 'q' || c == 27) break;
//    }
//
//    cap.release();
//    cv::destroyAllWindows();
//}
//
//int main() {
//    //Partie1();
//    //Partie2();
//    Partie3();        
//    //Partie4();
//}
