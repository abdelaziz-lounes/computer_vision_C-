//#include <opencv2/opencv.hpp>
//#include <opencv2/features2d.hpp>
//#include <opencv2/imgcodecs.hpp>
//#include <opencv2/imgproc.hpp>
//#include <opencv2/calib3d.hpp>
//#include <opencv2/video/tracking.hpp>  // Pour calcOpticalFlowPyrLK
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
//    const Mat& getReferenceImage() const { return referenceImage; }
//};
//
//// Constructeur
//ObjectTracker::ObjectTracker() : lastMatchCount(0), isTracking(false) {
//    // Initialiser le détecteur AKAZE
//    akazeFinder = AKAZE::create();
//    
//    // Initialiser le matcher BruteForce avec norme de Hamming pour AKAZE (descripteurs binaires)
//    matcher = BFMatcher::create(NORM_HAMMING, false);
//    
//    cout << "ObjectTracker initialisé avec AKAZE" << endl;
//}
//
//// Charger l'image de référence et calculer ses caractéristiques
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
//// Appariement des descripteurs avec KNN (K=2)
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
//    return goodMatches;
//}
//
//// Calculer l'homographie à partir des points appariés
//Mat ObjectTracker::findHomography(const vector<KeyPoint>& keypoints1, 
//                                  const vector<KeyPoint>& keypoints2, 
//                                  const vector<DMatch>& matches) {
//    if (matches.size() < 4) {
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
//    return homography;
//}
//
//// Traitement principal d'une frame
//bool ObjectTracker::processFrame(Mat& frame, Mat& homography) {
//    if (referenceDescriptors.empty()) {
//        return false;
//    }
//    
//    // Convertir la frame en niveaux de gris
//    Mat grayFrame;
//    cvtColor(frame, grayFrame, COLOR_BGR2GRAY);
//    
//    // Détecter les points d'intérêt et calculer les descripteurs de la frame courante
//    vector<KeyPoint> frameKeypoints;
//    Mat frameDescriptors;
//    detectAndCompute(grayFrame, frameKeypoints, frameDescriptors);
//    
//    if (frameKeypoints.empty()) {
//        return false;
//    }
//    
//    // Appariement des descripteurs
//    vector<DMatch> matches = matchDescriptors(referenceDescriptors, frameDescriptors);
//    
//    if (matches.size() < 4) {
//        return false;
//    }
//    
//    // Calculer l'homographie
//    homography = findHomography(referenceKeypoints, frameKeypoints, matches);
//    
//    if (homography.empty()) {
//        return false;
//    }
//    
//    return true;
//}
//
//// Dessiner les correspondances entre images
//void ObjectTracker::drawMatches(Mat& output, const Mat& frame, 
//                                const vector<KeyPoint>& frameKeypoints,
//                                const vector<DMatch>& matches) {
//    // Optionnel : pour debug
//}
//
//// Dessiner la boîte englobante de l'objet détecté
//void ObjectTracker::drawBoundingBox(Mat& frame, const Mat& homography) {
//    // Définir les coins de l'image de référence
//    vector<Point2f> referenceCorners(4);
//    referenceCorners[0] = Point2f(0, 0);
//    referenceCorners[1] = Point2f(referenceImage.cols, 0);
//    referenceCorners[2] = Point2f(referenceImage.cols, referenceImage.rows);
//    referenceCorners[3] = Point2f(0, referenceImage.rows);
//    
//    // Transformer les coins avec l'homographie
//    vector<Point2f> transformedCorners(4);
//    perspectiveTransform(referenceCorners, transformedCorners, homography);
//    
//    // Dessiner les lignes de la boîte englobante
//    for (int i = 0; i < 4; i++) {
//        line(frame, transformedCorners[i], transformedCorners[(i + 1) % 4], 
//             Scalar(0, 255, 0), 4);
//    }
//}
//
//// ================== PARTIE 3 : FONCTION DE RECALAGE ==================
//// Fonction pour superposer une vidéo sur l'objet détecté
//class VideoOverlay {
//private:
//    VideoCapture overlayVideo;
//    Mat currentOverlayFrame;
//    int overlayFrameCount;
//    bool isOverlayLoaded;
//    Size referenceSize;
//    
//public:
//    VideoOverlay() : overlayFrameCount(0), isOverlayLoaded(false) {}
//    
//    // 2.1 Ouvrir la vidéo de recalage
//    bool loadOverlayVideo(const string& videoPath, const Size& refSize) {
//        overlayVideo.open(videoPath);
//        
//        if (!overlayVideo.isOpened()) {
//            cout << "Erreur : Impossible d'ouvrir la vidéo de recalage : " << videoPath << endl;
//            return false;
//        }
//        
//        referenceSize = refSize;
//        isOverlayLoaded = true;
//        overlayFrameCount = 0;
//        
//        cout << "Vidéo de recalage chargée : " << videoPath << endl;
//        cout << "Taille de référence pour redimensionnement : " << refSize.width << "x" << refSize.height << endl;
//        
//        return true;
//    }
//    
//    // Lire et redimensionner la prochaine frame de la vidéo de recalage
//    bool getNextOverlayFrame() {
//        if (!isOverlayLoaded) {
//            return false;
//        }
//        
//        Mat rawFrame;
//        overlayVideo >> rawFrame;
//        
//        // Si la vidéo est terminée, la réinitialiser
//        if (rawFrame.empty()) {
//            overlayVideo.set(CAP_PROP_POS_FRAMES, 0);
//            overlayVideo >> rawFrame;
//            overlayFrameCount = 0;
//        }
//        
//        if (rawFrame.empty()) {
//            return false;
//        }
//        
//        // 2.1 Redimensionner à la taille de l'image de référence
//        resize(rawFrame, currentOverlayFrame, referenceSize);
//        overlayFrameCount++;
//        
//        return true;
//    }
//    
//    // 2.2-2.5 Appliquer le recalage 2D sur la frame
//    bool applyOverlay(Mat& frame, const Mat& homography, const Size& refSize) {
//        if (!getNextOverlayFrame()) {
//            return false;
//        }
//        
//        if (homography.empty()) {
//            return false;
//        }
//        
//        // 2.2 Définir les 4 sommets de l'image de référence
//        vector<Point2f> referenceCorners(4);
//        referenceCorners[0] = Point2f(0, 0);                    // Coin supérieur gauche
//        referenceCorners[1] = Point2f(refSize.width, 0);        // Coin supérieur droit
//        referenceCorners[2] = Point2f(refSize.width, refSize.height);  // Coin inférieur droit
//        referenceCorners[3] = Point2f(0, refSize.height);      // Coin inférieur gauche
//        
//        // 2.2 Calculer les 4 sommets transformés dans la scène avec l'homographie
//        vector<Point2f> sceneCorners(4);
//        perspectiveTransform(referenceCorners, sceneCorners, homography);
//        
//        // 2.3 Projeter l'image de la vidéo de recalage sur la scène avec l'homographie
//        Mat warpedOverlay;
//        warpPerspective(currentOverlayFrame, warpedOverlay, homography, frame.size());
//        
//        // 2.4 Remplir la zone de l'objet d'intérêt avec la valeur 0 (noir)
//        // Créer un masque pour la zone à remplacer
//        vector<Point> polygonPoints;
//        for (int i = 0; i < 4; i++) {
//            polygonPoints.push_back(Point((int)sceneCorners[i].x, (int)sceneCorners[i].y));
//        }
//        
//        // Remplir le polygone dans la frame originale avec 0
//        fillPoly(frame, vector<vector<Point>>{polygonPoints}, Scalar(0, 0, 0));
//        
//        // 2.5 Additionner l'image de recalage transformée avec l'image de la caméra
//        add(frame, warpedOverlay, frame);
//        
//        return true;
//    }
//    
//    void reset() {
//        if (isOverlayLoaded) {
//            overlayVideo.set(CAP_PROP_POS_FRAMES, 0);
//            overlayFrameCount = 0;
//        }
//    }
//    
//    int getFrameCount() const { return overlayFrameCount; }
//    bool isLoaded() const { return isOverlayLoaded; }
//};
//
//// ================== PARTIE 4 : TRACKING PAR FLOT OPTIQUE ==================
//// Classe pour gérer le suivi par flot optique des sommets
//class OpticalFlowTracker {
//private:
//    Mat previousGrayFrame;              // Image précédente en niveaux de gris
//    vector<Point2f> previousCorners;    // Position précédente des 4 sommets
//    bool isOpticalFlowActive;           // État du tracking par flot optique
//    const float ERROR_THRESHOLD = 3.0f; // Seuil d'erreur en pixels
//    
//public:
//    OpticalFlowTracker() : isOpticalFlowActive(false) {}
//    
//    // 3.1 Initialiser le tracking quand l'objet est identifié
//    bool initializeTracking(const Mat& currentGrayFrame, const Mat& homography, const Size& refSize) {
//        if (homography.empty() || currentGrayFrame.empty()) {
//            return false;
//        }
//        
//        // 3.1.1 Calculer la position des 4 sommets avec l'homographie
//        vector<Point2f> referenceCorners(4);
//        referenceCorners[0] = Point2f(0, 0);
//        referenceCorners[1] = Point2f(refSize.width, 0);
//        referenceCorners[2] = Point2f(refSize.width, refSize.height);
//        referenceCorners[3] = Point2f(0, refSize.height);
//        
//        vector<Point2f> sceneCorners(4);
//        perspectiveTransform(referenceCorners, sceneCorners, homography);
//        
//        // 3.1.2 Initialiser l'image précédente et la position des sommets
//        previousGrayFrame = currentGrayFrame.clone();
//        previousCorners = sceneCorners;
//        
//        // 3.1.3 Activer le tracking par flot optique
//        isOpticalFlowActive = true;
//        
//        return true;
//    }
//    
//    // 3.2 Effectuer le suivi par flot optique
//    bool trackWithOpticalFlow(const Mat& currentGrayFrame, vector<Point2f>& trackedCorners, float& avgError) {
//        if (!isOpticalFlowActive || previousGrayFrame.empty() || previousCorners.empty()) {
//            return false;
//        }
//        
//        // 3.2.1 Appeler calcOpticalFlowPyrLK pour suivre les sommets
//        vector<Point2f> nextCorners;
//        vector<uchar> status;
//        vector<float> errors;
//        
//        TermCriteria termCrit(TermCriteria::COUNT | TermCriteria::EPS, 30, 0.01);
//        Size winSize(21, 21);
//        int maxLevel = 3;
//        
//        calcOpticalFlowPyrLK(
//            previousGrayFrame,     // Image précédente
//            currentGrayFrame,      // Image courante
//            previousCorners,       // Points à suivre (4 sommets)
//            nextCorners,           // Positions calculées
//            status,                // Status de chaque point (trouvé ou non)
//            errors,                // Erreur pour chaque point
//            winSize,               // Taille de la fenêtre de recherche
//            maxLevel,              // Nombre de niveaux de pyramide
//            termCrit               // Critère de terminaison
//        );
//        
//        // Vérifier que tous les 4 sommets ont été trouvés
//        bool allCornersFound = true;
//        for (size_t i = 0; i < status.size(); i++) {
//            if (status[i] == 0) {
//                allCornersFound = false;
//                break;
//            }
//        }
//        
//        if (!allCornersFound || nextCorners.size() != 4) {
//            isOpticalFlowActive = false;
//            return false;
//        }
//        
//        // 3.2.2 Calculer l'erreur moyenne entre positions précédentes et actuelles
//        avgError = 0.0f;
//        for (size_t i = 0; i < 4; i++) {
//            float dx = nextCorners[i].x - previousCorners[i].x;
//            float dy = nextCorners[i].y - previousCorners[i].y;
//            float distance = sqrt(dx * dx + dy * dy);
//            avgError += distance;
//        }
//        avgError /= 4.0f;
//        
//        // Vérifier si l'erreur est acceptable
//        if (avgError < ERROR_THRESHOLD) {
//            // Tracking valide
//            trackedCorners = nextCorners;
//            
//            // Mettre à jour pour la prochaine itération
//            previousGrayFrame = currentGrayFrame.clone();
//            previousCorners = nextCorners;
//            
//            return true;
//        } else {
//            // Erreur trop grande, désactiver le flot optique
//            isOpticalFlowActive = false;
//            return false;
//        }
//    }
//    
//    // Créer une homographie à partir des 4 sommets suivis
//    Mat cornersToHomography(const vector<Point2f>& trackedCorners, const Size& refSize) {
//        if (trackedCorners.size() != 4) {
//            return Mat();
//        }
//        
//        // Points de référence (image de référence)
//        vector<Point2f> referenceCorners(4);
//        referenceCorners[0] = Point2f(0, 0);
//        referenceCorners[1] = Point2f(refSize.width, 0);
//        referenceCorners[2] = Point2f(refSize.width, refSize.height);
//        referenceCorners[3] = Point2f(0, refSize.height);
//        
//        // Calculer l'homographie entre référence et sommets suivis
//        Mat homography = cv::findHomography(referenceCorners, trackedCorners, 0);
//        
//        return homography;
//    }
//    
//    void reset() {
//        isOpticalFlowActive = false;
//        previousGrayFrame.release();
//        previousCorners.clear();
//    }
//    
//    bool isActive() const { return isOpticalFlowActive; }
//    const vector<Point2f>& getTrackedCorners() const { return previousCorners; }
//};
//
//int main() {
//    cout << "=== TP7 - Parties 3 & 4 : Augmentation 2D + Flot Optique ===" << endl;
//    cout << "Utilisation d'AKAZE pour le suivi et calcOpticalFlowPyrLK pour la stabilisation" << endl;
//    
//    // Initialiser le tracker d'objet
//    ObjectTracker tracker;
//    
//    // Charger l'image de référence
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
//    // Initialiser la vidéo de recalage (overlay)
//    VideoOverlay videoOverlay;
//    string overlayVideoPath = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/tp6_data/Mercedes-C-Class.mp4";
//    
//    // Obtenir la taille de l'image de référence
//    Size referenceSize = tracker.getReferenceImage().size();
//    
//    if (!videoOverlay.loadOverlayVideo(overlayVideoPath, referenceSize)) {
//        cout << "ATTENTION : Vidéo de recalage non chargée. Le programme continuera sans overlay." << endl;
//        cout << "Vérifiez le chemin : " << overlayVideoPath << endl;
//    }
//    
//    // Ouvrir le flux vidéo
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
//        // Obtenir le nombre total de frames pour la barre de progression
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
//    bool isPaused = false;
//    bool showOverlay = true; // Active/désactive l'overlay
//    
//    // PARTIE 4 : Initialiser le tracker par flot optique
//    OpticalFlowTracker opticalFlowTracker;
//    bool useOpticalFlow = true; // Active/désactive le flot optique
//    
//    // Créer la fenêtre et la barre de progression
//    string windowName = "TP7 - Augmentation 2D + Flot Optique";
//    namedWindow(windowName, WINDOW_AUTOSIZE);
//    
//    if (isVideoFile) {
//        createTrackbar("Position", windowName, &trackbarPosition, maxFrameCount, onTrackbarChange);
//    }
//    
//    cout << "\n=== Contrôles ===" << endl;
//    cout << "Echap (ESC) : Quitter" << endl;
//    cout << "Barre espace : Pause/Lecture" << endl;
//    cout << "O : Activer/Désactiver l'overlay vidéo" << endl;
//    cout << "F : Activer/Désactiver le flot optique" << endl;
//    cout << "R : Recharger la référence" << endl;
//    if (isVideoFile) {
//        cout << "Barre de progression : Contrôler la position (en pause)" << endl;
//    }
//    cout << "==================\n" << endl;
//    
//    while (true) {
//        // Gérer le changement de position par la trackbar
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
//                // Fin de la vidéo - réinitialiser
//                if (isVideoFile) {
//                    cout << "\n=== Fin de la vidéo ===" << endl;
//                    
//                    Mat blackFrame = Mat::zeros(480, 640, CV_8UC3);
//                    putText(blackFrame, "FIN DE LA VIDEO", Point(150, 200), 
//                            FONT_HERSHEY_SIMPLEX, 1.2, Scalar(255, 255, 255), 2);
//                    putText(blackFrame, "Appuyez sur une touche pour redemarrer", Point(80, 280), 
//                            FONT_HERSHEY_SIMPLEX, 0.7, Scalar(200, 200, 200), 1);
//                    imshow(windowName, blackFrame);
//                    
//                    waitKey(0);
//                    
//                    // Réinitialiser la vidéo
//                    cap.set(CAP_PROP_POS_FRAMES, 0);
//                    frameCount = 0;
//                    trackbarPosition = 0;
//                    setTrackbarPos("Position", windowName, 0);
//                    videoOverlay.reset();
//                    continue;
//                } else {
//                    break;
//                }
//            }
//            
//            frameCount++;
//            
//            // Mettre à jour la barre de progression
//            if (isVideoFile) {
//                trackbarPosition = frameCount;
//                setTrackbarPos("Position", windowName, trackbarPosition);
//            }
//        } else {
//            if (frame.empty()) {
//                Mat pauseFrame = Mat::zeros(480, 640, CV_8UC3);
//                putText(pauseFrame, "VIDEO EN PAUSE", Point(180, 240), 
//                        FONT_HERSHEY_SIMPLEX, 1.0, Scalar(0, 255, 255), 2);
//                imshow(windowName, pauseFrame);
//                
//                char key = waitKey(30) & 0xFF;
//                if (key == 27) break;
//                if (key == ' ') isPaused = false;
//                continue;
//            }
//        }
//        
//        // Mesurer le temps de traitement
//        auto startTime = high_resolution_clock::now();
//        
//        // PARTIE 4 : Logique de tracking avec flot optique
//        bool objectDetected = false;
//        bool usedOpticalFlow = false;
//        float opticalFlowError = 0.0f;
//        
//        // Convertir en niveaux de gris pour le flot optique
//        Mat grayFrame;
//        cvtColor(frame, grayFrame, COLOR_BGR2GRAY);
//        
//        // 3.2 Si le tracking par flot optique est actif, essayer de l'utiliser
//        if (useOpticalFlow && opticalFlowTracker.isActive()) {
//            vector<Point2f> trackedCorners;
//            
//            // 3.2.1 & 3.2.2 : Suivre les sommets avec calcOpticalFlowPyrLK et vérifier l'erreur
//            if (opticalFlowTracker.trackWithOpticalFlow(grayFrame, trackedCorners, opticalFlowError)) {
//                // Tracking par flot optique réussi
//                homography = opticalFlowTracker.cornersToHomography(trackedCorners, referenceSize);
//                objectDetected = true;
//                usedOpticalFlow = true;
//            } else {
//                // Échec du flot optique, revenir à la détection AKAZE
//                opticalFlowTracker.reset();
//                objectDetected = tracker.processFrame(frame, homography);
//                
//                // 3.1 Si objet détecté, initialiser le flot optique
//                if (objectDetected && useOpticalFlow) {
//                    opticalFlowTracker.initializeTracking(grayFrame, homography, referenceSize);
//                }
//            }
//        } else {
//            // Utiliser la détection AKAZE normale
//            objectDetected = tracker.processFrame(frame, homography);
//            
//            // 3.1 Si objet détecté, initialiser le flot optique
//            if (objectDetected && useOpticalFlow) {
//                opticalFlowTracker.initializeTracking(grayFrame, homography, referenceSize);
//            }
//        }
//        
//        // 3.2.3 Si l'objet est détecté et l'overlay est activé, appliquer le recalage
//        if (objectDetected && showOverlay && videoOverlay.isLoaded()) {
//            videoOverlay.applyOverlay(frame, homography, referenceSize);
//        } else if (objectDetected) {
//            // Dessiner seulement la boîte englobante si overlay désactivé
//            tracker.drawBoundingBox(frame, homography);
//        }
//        
//        auto endTime = high_resolution_clock::now();
//        auto duration = duration_cast<milliseconds>(endTime - startTime);
//        double processingTime = duration.count();
//        
//        // Créer une zone d'information
//        int infoHeight = 180;  // Augmenter pour afficher plus d'infos
//        Mat infoBar = Mat::zeros(infoHeight, frame.cols, CV_8UC3);
//        
//        // Afficher le mode
//        string modeText;
//        Scalar modeColor;
//        if (objectDetected) {
//            if (usedOpticalFlow) {
//                modeText = "Mode: OPTICAL FLOW (erreur: " + 
//                          to_string((int)(opticalFlowError * 100) / 100.0) + " px)";
//                modeColor = Scalar(255, 128, 0); // Orange
//            } else if (tracker.getIsTracking()) {
//                modeText = "Mode: TRACKING + OVERLAY";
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
//        putText(infoBar, modeText, Point(10, 30), FONT_HERSHEY_SIMPLEX, 0.7, modeColor, 2);
//        
//        // Afficher le temps de traitement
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
//        // Afficher l'état de l'overlay
//        string overlayText = "Overlay: " + string(showOverlay ? "ON" : "OFF");
//        if (videoOverlay.isLoaded() && showOverlay) {
//            overlayText += " (Frame: " + to_string(videoOverlay.getFrameCount()) + ")";
//        }
//        Scalar overlayColor = showOverlay ? Scalar(0, 255, 0) : Scalar(128, 128, 128);
//        putText(infoBar, overlayText, Point(10, 120), FONT_HERSHEY_SIMPLEX, 0.6, overlayColor, 1);
//        
//        // Afficher l'état du flot optique
//        string opticalFlowText = "Flot Optique: " + string(useOpticalFlow ? "ON" : "OFF");
//        if (useOpticalFlow && opticalFlowTracker.isActive()) {
//            opticalFlowText += " (ACTIF)";
//        }
//        Scalar opticalFlowColor = (useOpticalFlow && opticalFlowTracker.isActive()) ? 
//                                 Scalar(0, 255, 0) : Scalar(128, 128, 128);
//        putText(infoBar, opticalFlowText, Point(10, 150), FONT_HERSHEY_SIMPLEX, 0.6, opticalFlowColor, 1);
//        
//        // Afficher message de pause
//        if (isPaused) {
//            putText(infoBar, "PAUSE - Appuyez sur ESPACE pour continuer", 
//                    Point(frame.cols - 450, 30), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 255, 255), 2);
//        }
//        
//        // Combiner la barre d'information avec la frame
//        Mat displayFrame;
//        vconcat(infoBar, frame, displayFrame);
//        
//        // Afficher la frame
//        imshow(windowName, displayFrame);
//        
//        // Gestion des touches clavier
//        int waitTime = isPaused ? 0 : 1;
//        char key = waitKey(waitTime) & 0xFF;
//        
//        if (key == 27) { // ESC : Quitter
//            cout << "\nUtilisateur a quitté le programme (ESC)" << endl;
//            break;
//        } else if (key == ' ') { // Barre espace : Pause/Lecture
//            isPaused = !isPaused;
//            if (isPaused) {
//                cout << "Vidéo mise en pause" << endl;
//            } else {
//                cout << "Reprise de la lecture" << endl;
//            }
//        } else if (key == 'o' || key == 'O') { // O : Toggle overlay
//            showOverlay = !showOverlay;
//            cout << "Overlay " << (showOverlay ? "activé" : "désactivé") << endl;
//        } else if (key == 'f' || key == 'F') { // F : Toggle flot optique
//            useOpticalFlow = !useOpticalFlow;
//            if (!useOpticalFlow) {
//                opticalFlowTracker.reset();
//            }
//            cout << "Flot optique " << (useOpticalFlow ? "activé" : "désactivé") << endl;
//        } else if (key == 'r' || key == 'R') { // R : Recharger la référence
//            cout << "Rechargement de l'image de référence..." << endl;
//            tracker.loadReferenceImage(referencePath);
//        }
//    }
//    
//    // Libérer les ressources
//    cap.release();
//    destroyAllWindows();
//    
//    cout << "\n=== Fin du programme TP7 - Parties 3 & 4 ===" << endl;
//    cout << "Total de frames traitées : " << frameCount << endl;
//    return 0;
//}
