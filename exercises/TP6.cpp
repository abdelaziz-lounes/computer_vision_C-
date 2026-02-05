//#include <opencv2/opencv.hpp>
//#include <opencv2/features2d.hpp>
//#include <opencv2/imgcodecs.hpp>
//#include <opencv2/imgproc.hpp>
//#include <opencv2/calib3d.hpp>
//#include <iostream>
//#include <vector>
//#include <chrono>
//
//using namespace cv;
//using namespace std;
//using namespace chrono;
//
//// Variables globales pour le contrôle de la barre de progression
//int trackbarPosition = 0;
//int maxFrameCount = 0;
//bool trackbarChanged = false;
//
//// Callback pour la barre de progression (trackbar)
//void onTrackbarChange(int pos, void* userdata) {
//    trackbarChanged = true;
//}
//
//// Classe pour gérer la reconnaissance d'objet avec AKAZE
//class ObjectTracker {
//private:
//    Mat referenceImage;                    // Image de référence
//    vector<KeyPoint> referenceKeypoints;   // Points d'intérêt de la référence
//    Mat referenceDescriptors;              // Descripteurs de la référence
//    Ptr<AKAZE> akazeFinder;               // Détecteur AKAZE
//    Ptr<BFMatcher> matcher;               // Matcher pour l'appariement
//    int lastMatchCount;                    // Nombre de correspondances du dernier traitement
//    bool isTracking;                       // Mode tracking ou détection
//    
//public:
//    ObjectTracker();
//    bool loadReferenceImage(const string& imagePath);
//    void detectAndCompute(const Mat& image, vector<KeyPoint>& keypoints, Mat& descriptors);
//    vector<DMatch> matchDescriptors(const Mat& descriptors1, const Mat& descriptors2);
//    vector<DMatch> filterMatches(const vector<vector<DMatch>>& knnMatches);
//    Mat findHomography(const vector<KeyPoint>& keypoints1, const vector<KeyPoint>& keypoints2, 
//                       const vector<DMatch>& matches);
//    bool processFrame(Mat& frame, Mat& homography);
//    void drawMatches(Mat& output, const Mat& frame, const vector<KeyPoint>& frameKeypoints,
//                     const vector<DMatch>& matches);
//    void drawBoundingBox(Mat& frame, const Mat& homography);
//    int getLastMatchCount() const { return lastMatchCount; }
//    bool getIsTracking() const { return isTracking; }
//};
//
//// Constructeur
//ObjectTracker::ObjectTracker() : lastMatchCount(0), isTracking(false) {
//    // 1.1 Initialiser le détecteur AKAZE
//    akazeFinder = AKAZE::create();
//    
//    // Initialiser le matcher BruteForce avec norme de Hamming pour AKAZE (descripteurs binaires)
//    matcher = BFMatcher::create(NORM_HAMMING, false);
//    
//    cout << "ObjectTracker initialisé avec AKAZE" << endl;
//}
//
//// 1.1 Charger l'image de référence et calculer ses caractéristiques
//bool ObjectTracker::loadReferenceImage(const string& imagePath) {
//    referenceImage = imread(imagePath, IMREAD_GRAYSCALE);
//    
//    if (referenceImage.empty()) {
//        cout << "Erreur : Impossible de charger l'image de référence : " << imagePath << endl;
//        return false;
//    }
//    
//    cout << "Image de référence chargée : " << imagePath << endl;
//    cout << "Taille de l'image : " << referenceImage.cols << "x" << referenceImage.rows << endl;
//    
//    // Détecter les points d'intérêt et calculer les descripteurs
//    detectAndCompute(referenceImage, referenceKeypoints, referenceDescriptors);
//    
//    cout << "Points d'intérêt détectés dans la référence : " << referenceKeypoints.size() << endl;
//    
//    return true;
//}
//
//// Fonction pour détecter et calculer les caractéristiques AKAZE
//void ObjectTracker::detectAndCompute(const Mat& image, vector<KeyPoint>& keypoints, Mat& descriptors) {
//    akazeFinder->detectAndCompute(image, noArray(), keypoints, descriptors);
//}
//
//// 1.3 Appariement des descripteurs avec KNN (K=2)
//vector<DMatch> ObjectTracker::matchDescriptors(const Mat& descriptors1, const Mat& descriptors2) {
//    vector<vector<DMatch>> knnMatches;
//    
//    if (descriptors1.empty() || descriptors2.empty()) {
//        return vector<DMatch>();
//    }
//    
//    // Appariement KNN avec K=2 (les 2 plus proches voisins)
//    matcher->knnMatch(descriptors1, descriptors2, knnMatches, 2);
//    
//    // Filtrer les matches avec le critère de distance (Lowe's ratio test)
//    return filterMatches(knnMatches);
//}
//
//// Filtrage des correspondances avec le test de ratio de Lowe
//vector<DMatch> ObjectTracker::filterMatches(const vector<vector<DMatch>>& knnMatches) {
//    vector<DMatch> goodMatches;
//    const float ratioThreshold = 0.7f; // Seuil pour le test de ratio
//    
//    for (const auto& match : knnMatches) {
//        // Vérifier qu'on a bien 2 matches
//        if (match.size() == 2) {
//            // Test de ratio de Lowe : distance du meilleur match / distance du second
//            if (match[0].distance < ratioThreshold * match[1].distance) {
//                goodMatches.push_back(match[0]);
//            }
//        }
//    }
//    
//    // Mettre à jour le compteur de matches et le mode
//    lastMatchCount = goodMatches.size();
//    isTracking = (lastMatchCount >= 10); // Mode tracking si assez de matches
//    
//    cout << "Matches après filtrage : " << goodMatches.size() << 
//            " sur " << knnMatches.size() << " matches KNN" << endl;
//    
//    return goodMatches;
//}
//
//// 1.4 Calculer l'homographie à partir des points appariés
//Mat ObjectTracker::findHomography(const vector<KeyPoint>& keypoints1, 
//                                  const vector<KeyPoint>& keypoints2, 
//                                  const vector<DMatch>& matches) {
//    if (matches.size() < 4) {
//        cout << "Pas assez de matches pour calculer l'homographie (minimum 4)" << endl;
//        return Mat();
//    }
//    
//    // Extraire les points correspondants
//    vector<Point2f> points1, points2;
//    
//    for (const auto& match : matches) {
//        points1.push_back(keypoints1[match.queryIdx].pt);
//        points2.push_back(keypoints2[match.trainIdx].pt);
//    }
//    
//    // Calculer l'homographie avec RANSAC
//    Mat homography = cv::findHomography(points1, points2, RANSAC, 5.0);
//    
//    if (!homography.empty()) {
//        cout << "Homographie calculée avec succès avec " << points1.size() << " points" << endl;
//    }
//    
//    return homography;
//}
//
//// Traitement principal d'une frame
//bool ObjectTracker::processFrame(Mat& frame, Mat& homography) {
//    if (referenceDescriptors.empty()) {
//        cout << "Aucune image de référence chargée !" << endl;
//        return false;
//    }
//    
//    // Convertir la frame en niveaux de gris
//    Mat grayFrame;
//    cvtColor(frame, grayFrame, COLOR_BGR2GRAY);
//    
//    // 1.2 Détecter les points d'intérêt et calculer les descripteurs de la frame courante
//    vector<KeyPoint> frameKeypoints;
//    Mat frameDescriptors;
//    detectAndCompute(grayFrame, frameKeypoints, frameDescriptors);
//    
//    if (frameKeypoints.empty()) {
//        cout << "Aucun point d'intérêt détecté dans la frame courante" << endl;
//        return false;
//    }
//    
//    // 1.3 Appariement des descripteurs
//    vector<DMatch> matches = matchDescriptors(referenceDescriptors, frameDescriptors);
//    
//    if (matches.size() < 4) {
//        cout << "Pas assez de correspondances trouvées" << endl;
//        return false;
//    }
//    
//    // 1.4 Calculer l'homographie
//    homography = findHomography(referenceKeypoints, frameKeypoints, matches);
//    
//    if (homography.empty()) {
//        return false;
//    }
//    
//    // Dessiner les correspondances pour debug (optionnel)
//    drawMatches(frame, grayFrame, frameKeypoints, matches);
//    
//    // Dessiner la boîte englobante de l'objet détecté
//    drawBoundingBox(frame, homography);
//    
//    return true;
//}
//
//// Dessiner les correspondances entre images
//void ObjectTracker::drawMatches(Mat& output, const Mat& frame, 
//                                const vector<KeyPoint>& frameKeypoints,
//                                const vector<DMatch>& matches) {
//    // Créer une image combinée pour afficher les correspondances
//    Mat matchImage;
//    cv::drawMatches(referenceImage, referenceKeypoints, frame, frameKeypoints, 
//                    matches, matchImage, Scalar::all(-1), Scalar::all(-1), 
//                    vector<char>(), DrawMatchesFlags::NOT_DRAW_SINGLE_POINTS);
//    
//    // Redimensionner pour l'affichage si nécessaire
//    if (matchImage.cols > 1200) {
//        resize(matchImage, matchImage, Size(1200, matchImage.rows * 1200 / matchImage.cols));
//    }
//    
//    imshow("Correspondances AKAZE", matchImage);
//}
//
//// Dessiner la boîte englobante de l'objet détecté
//void ObjectTracker::drawBoundingBox(Mat& frame, const Mat& homography) {
//    // Définir les coins de l'image de référence
//    vector<Point2f> referenceCorners(4);
//    referenceCorners[0] = Point2f(0, 0);                                    // Coin supérieur gauche
//    referenceCorners[1] = Point2f(referenceImage.cols, 0);                  // Coin supérieur droit
//    referenceCorners[2] = Point2f(referenceImage.cols, referenceImage.rows); // Coin inférieur droit
//    referenceCorners[3] = Point2f(0, referenceImage.rows);                  // Coin inférieur gauche
//    
//    // Transformer les coins avec l'homographie
//    vector<Point2f> transformedCorners(4);
//    perspectiveTransform(referenceCorners, transformedCorners, homography);
//    
//    // 4.6 Dessiner les lignes de la boîte englobante (contour)
//    for (int i = 0; i < 4; i++) {
//        line(frame, transformedCorners[i], transformedCorners[(i + 1) % 4], 
//             Scalar(0, 255, 0), 4); // Vert, épaisseur 4
//    }
//    
//    // 4.6 Dessiner les sommets (coins) de l'objet détecté
//    for (int i = 0; i < 4; i++) {
//        circle(frame, transformedCorners[i], 8, Scalar(255, 0, 0), -1); // Bleu, rempli
//        // Numéroter les sommets
//        putText(frame, to_string(i+1), Point(transformedCorners[i].x + 10, transformedCorners[i].y - 10),
//                FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 0, 0), 2);
//    }
//    
//    // Dessiner un point au centre de l'objet détecté
//    Point2f center = (transformedCorners[0] + transformedCorners[2]) * 0.5f;
//    circle(frame, center, 10, Scalar(0, 0, 255), -1); // Rouge, rempli
//    
//    // Afficher du texte "OBJET DETECTE"
//    putText(frame, "OBJET DETECTE", Point(center.x - 80, center.y - 20), 
//            FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0, 0, 255), 2);
//}
//
//int main() {
//    cout << "=== TP6 - Partie 1 & 2 : Reconnaissance d'objet avec interface avancée ===" << endl;
//    cout << "Utilisation d'AKAZE pour la détection et le suivi d'objets" << endl;
//    
//    // Initialiser le tracker d'objet
//    ObjectTracker tracker;
//    
//    // 1.1 Charger l'image de référence
//    string referencePath = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/tp6_data/Mercedes-C-Class.png";
//    if (!tracker.loadReferenceImage(referencePath)) {
//        cout << "Essai avec un autre nom d'image..." << endl;
//        referencePath = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/tp6_data/book.jpg";
//        if (!tracker.loadReferenceImage(referencePath)) {
//            cout << "Impossible de charger l'image de référence. Vérifiez le chemin." << endl;
//            return -1;
//        }
//    }
//    
//    // 1.2 Ouvrir le flux vidéo
//    VideoCapture cap(0); // Webcam
//    bool isVideoFile = false;
//    
//    // Essayer d'ouvrir une vidéo de test si disponible
//    string videoPath = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/tp6_data/videoTuto6.avi";
//    VideoCapture testCap(videoPath);
//    if (testCap.isOpened()) {
//        cout << "Utilisation de la vidéo de test : " << videoPath << endl;
//        cap = testCap;
//        isVideoFile = true;
//        
//        // 4.1 Obtenir le nombre total de frames pour la barre de progression
//        maxFrameCount = (int)cap.get(CAP_PROP_FRAME_COUNT);
//        cout << "Nombre total de frames : " << maxFrameCount << endl;
//    } else if (cap.isOpened()) {
//        cout << "Utilisation de la webcam" << endl;
//        isVideoFile = false;
//    } else {
//        cout << "Erreur : Impossible d'ouvrir la webcam ou la vidéo de test" << endl;
//        return -1;
//    }
//    
//    Mat frame, homography;
//    int frameCount = 0;
//    bool isPaused = false;  // 4.2b État pause/lecture
//    bool showHelpMessage = true;
//    
//    // 4.1 Créer la fenêtre et la barre de progression
//    string windowName = "TP6 - Suivi d'objet AKAZE";
//    namedWindow(windowName, WINDOW_AUTOSIZE);
//    
//    if (isVideoFile) {
//        createTrackbar("Position", windowName, &trackbarPosition, maxFrameCount, onTrackbarChange);
//    }
//    
//    cout << "\n=== Contrôles ===" << endl;
//    cout << "Echap (ESC) : Quitter" << endl;
//    cout << "Barre espace : Pause/Lecture" << endl;
//    cout << "R : Recharger la référence" << endl;
//    if (isVideoFile) {
//        cout << "Barre de progression : Contrôler la position (en pause)" << endl;
//    }
//    cout << "==================\n" << endl;
//    
//    while (true) {
//        // 4.1 Gérer le changement de position par la trackbar (en mode pause)
//        if (trackbarChanged && isPaused && isVideoFile) {
//            cap.set(CAP_PROP_POS_FRAMES, trackbarPosition);
//            frameCount = trackbarPosition;
//            trackbarChanged = false;
//        }
//        
//        // Capturer une frame si pas en pause
//        if (!isPaused) {
//            cap >> frame;
//            
//            if (frame.empty()) {
//                // 4.1 Fin de la vidéo - réinitialiser
//                if (isVideoFile) {
//                    cout << "\n=== Fin de la vidéo ===" << endl;
//                    cout << "Appuyez sur n'importe quelle touche pour redémarrer..." << endl;
//                    
//                    // Créer une image noire avec le message
//                    Mat blackFrame = Mat::zeros(480, 640, CV_8UC3);
//                    putText(blackFrame, "FIN DE LA VIDEO", Point(150, 200), 
//                            FONT_HERSHEY_SIMPLEX, 1.2, Scalar(255, 255, 255), 2);
//                    putText(blackFrame, "Appuyez sur une touche pour redemarrer", Point(80, 280), 
//                            FONT_HERSHEY_SIMPLEX, 0.7, Scalar(200, 200, 200), 1);
//                    imshow(windowName, blackFrame);
//                    
//                    waitKey(0); // Attendre une touche
//                    
//                    // Réinitialiser la vidéo
//                    cap.set(CAP_PROP_POS_FRAMES, 0);
//                    frameCount = 0;
//                    trackbarPosition = 0;
//                    setTrackbarPos("Position", windowName, 0);
//                    continue;
//                } else {
//                    cout << "Erreur de capture" << endl;
//                    break;
//                }
//            }
//            
//            frameCount++;
//            
//            // 4.1 Mettre à jour la barre de progression
//            if (isVideoFile) {
//                trackbarPosition = frameCount;
//                setTrackbarPos("Position", windowName, trackbarPosition);
//            }
//        } else {
//            // En pause, utiliser la dernière frame
//            if (frame.empty()) {
//                Mat pauseFrame = Mat::zeros(480, 640, CV_8UC3);
//                putText(pauseFrame, "VIDEO EN PAUSE", Point(180, 240), 
//                        FONT_HERSHEY_SIMPLEX, 1.0, Scalar(0, 255, 255), 2);
//                imshow(windowName, pauseFrame);
//                
//                char key = waitKey(30) & 0xFF;
//                if (key == 27) break; // ESC
//                if (key == ' ') isPaused = false; // Barre espace
//                continue;
//            }
//        }
//        
//        // 4.4 Mesurer le temps de traitement
//        auto startTime = high_resolution_clock::now();
//        
//        // Traiter la frame et détecter l'objet
//        bool objectDetected = tracker.processFrame(frame, homography);
//        
//        auto endTime = high_resolution_clock::now();
//        auto duration = duration_cast<milliseconds>(endTime - startTime);
//        double processingTime = duration.count();
//        
//        // Créer une zone d'information en haut de l'image
//        int infoHeight = 120;
//        Mat infoBar = Mat::zeros(infoHeight, frame.cols, CV_8UC3);
//        
//        // 4.5 Afficher le mode : Détection avec nombre d'appariements OU Tracking
//        string modeText;
//        Scalar modeColor;
//        if (objectDetected) {
//            if (tracker.getIsTracking()) {
//                modeText = "Mode: TRACKING";
//                modeColor = Scalar(0, 255, 0); // Vert
//            } else {
//                modeText = "Mode: DETECTION (" + to_string(tracker.getLastMatchCount()) + " appariements)";
//                modeColor = Scalar(255, 200, 0); // Cyan
//            }
//        } else {
//            modeText = "Mode: RECHERCHE (0 appariements)";
//            modeColor = Scalar(0, 0, 255); // Rouge
//        }
//        
//        // Afficher les informations
//        putText(infoBar, modeText, Point(10, 30), FONT_HERSHEY_SIMPLEX, 0.7, modeColor, 2);
//        
//        // 4.4 Afficher le temps de traitement
//        string timeText = "Temps de traitement: " + to_string((int)processingTime) + " ms";
//        putText(infoBar, timeText, Point(10, 60), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 1);
//        
//        // Afficher le numéro de frame
//        string frameText = "Frame: " + to_string(frameCount);
//        if (isVideoFile) {
//            frameText += " / " + to_string(maxFrameCount);
//        }
//        putText(infoBar, frameText, Point(10, 90), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 1);
//        
//        // 4.3 Afficher le message d'aide si en pause
//        if (isPaused) {
//            putText(infoBar, "PAUSE - Appuyez sur ESPACE pour continuer", 
//                    Point(frame.cols - 450, 30), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 255, 255), 2);
//        }
//        
//        // Combiner la barre d'information avec la frame
//        Mat displayFrame;
//        vconcat(infoBar, frame, displayFrame);
//        
//        // Afficher la frame avec toutes les informations
//        imshow(windowName, displayFrame);
//        
//        // 4.2 Gestion des touches clavier
//        int waitTime = isPaused ? 0 : 1; // Si en pause, attendre indéfiniment
//        char key = waitKey(waitTime) & 0xFF;
//        
//        if (key == 27) { // 4.2a ESC : Quitter
//            cout << "\nUtilisateur a quitté le programme (ESC)" << endl;
//            break;
//        } else if (key == ' ') { // 4.2b Barre espace : Pause/Lecture
//            isPaused = !isPaused;
//            if (isPaused) {
//                cout << "Vidéo mise en pause" << endl;
//            } else {
//                cout << "Reprise de la lecture" << endl;
//            }
//        } else if (key == 'r' || key == 'R') { // Recharger la référence
//            cout << "Rechargement de l'image de référence..." << endl;
//            tracker.loadReferenceImage(referencePath);
//        }
//    }
//    
//    // Libérer les ressources
//    cap.release();
//    destroyAllWindows();
//    
//    cout << "\n=== Fin du programme TP6 - Parties 1 & 2 ===" << endl;
//    cout << "Total de frames traitées : " << frameCount << endl;
//    return 0;
//}