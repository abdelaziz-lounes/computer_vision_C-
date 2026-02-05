//#include <opencv2/opencv.hpp>
//#include <opencv2/features2d.hpp>
//#include <opencv2/calib3d.hpp>
//#include <iostream>
//#include <vector>
//#include <string>
//#include <io.h>
//#include <direct.h>
//
//#pragma warning(disable: 4996) // Disable deprecation warnings for fopen
//
//using namespace cv;
//using std::cout;
//using std::endl;
//using std::string;
//using std::vector;
//using std::to_string;
//
//// Structure pour stocker les données d'une image de référence
//struct ReferenceImage {
//    Mat image;                      // Image originale
//    vector<KeyPoint> keypoints;     // Points d'intérêt détectés
//    Mat descriptors;                // Descripteurs ORB
//    string filename;                // Nom du fichier
//    int numKeypoints = 0;           // Nombre de points d'intérêt (initialisé)
//};
//
//// Variables globales
//vector<ReferenceImage> referenceImages;  // Base d'images de référence
//Ptr<ORB> detector;                       // Détecteur ORB
//BFMatcher matcher;                       // Matcher pour KNN
//VideoCapture cap;                        // Capture vidéo
//int videoPosition = 0;                   // Position actuelle dans la vidéo
//bool pauseVideo = false;                 // État de pause
//int currentRecognizedId = -1;            // ID de l'image actuellement reconnue
//Mat currentQueryImage;                   // Image requête actuelle pour affichage
//
//// Déclarations de fonctions pour éviter les problèmes d'ordre
//int classifyQueryImage(const vector<KeyPoint>& queryKpts, const Mat& queryDescriptors);
//void showCorrespondences(const Mat& queryImg, const Mat& refImg,
//                        const vector<KeyPoint>& queryKpts, const vector<KeyPoint>& refKpts,
//                        const vector<DMatch>& matches, const string& refName);
//void displayReferenceOverlay(Mat& displayFrame, int recognizedId);
//void onTrackbar(int value, void* userdata);
//vector<DMatch> matchDescriptors(const Mat& queryDescriptors, const Mat& refDescriptors);
//int validateMatches(const vector<KeyPoint>& queryKpts, const vector<KeyPoint>& refKpts, 
//                   const vector<DMatch>& matches, const string& refImageName);
//void processVideoStreamWithControls(const string& videoPath);
//
//// Fonction utilitaire pour vérifier si un fichier existe
//bool fileExists(const string& filename) {
//    return _access(filename.c_str(), 0) == 0;
//}
//
//// Fonction utilitaire pour créer un dossier
//bool createDirectory(const string& path) {
//    return _mkdir(path.c_str()) == 0 || errno == EEXIST;
//}
//
//// ==============================================================================
//// PARTIE 1.1: Fonction pour charger toutes les images de référence
//// ==============================================================================
//bool loadReferenceImages(const string& folderPath) {
//    cout << "=== PARTIE 1.1: Chargement des images de référence ===" << endl;
//    cout << "Dossier source: " << folderPath << endl;
//    
//    // Vérifier si le dossier existe
//    if (!fileExists(folderPath)) {
//        cout << "ERREUR: Le dossier " << folderPath << " n'existe pas!" << endl;
//        return false;
//    }
//    
//    // Liste des images spécifiques à charger (selon vos noms de fichiers)
//    vector<string> imageNames = {
//        "2007_003711.jpg", "2007_006277.jpg", "2007_006832.jpg", "2007_009030.jpg",
//        "2007_009082.jpg", "2007_009348.jpg", "2007_009597.jpg", "2007_009788.jpg",
//        "2007_009794.jpg", "2007_009807.jpg", "2007_009832.jpg", "2007_009889.jpg",
//        "2007_009897.jpg", "2008_000149.jpg", "2008_000177.jpg", "2008_000181.jpg",
//        "2008_000183.jpg", "2008_000185.jpg", "2008_000189.jpg", "2009_000012.jpg"
//    };
//    
//    cout << "Tentative de chargement de " << imageNames.size() << " images..." << endl;
//    
//    // Charger chaque image
//    int loadedCount = 0;
//    for (const string& imageName : imageNames) {
//        string fullPath = folderPath + "/" + imageName;
//        
//        if (fileExists(fullPath)) {
//            Mat img = imread(fullPath, IMREAD_COLOR);
//            
//            if (!img.empty()) {
//                ReferenceImage refImg;
//                refImg.image = img.clone();
//                refImg.filename = imageName;
//                refImg.numKeypoints = 0; // Sera calculé dans la partie 1.2
//                
//                referenceImages.push_back(refImg);
//                loadedCount++;
//                
//                cout << "? Image chargée: " << imageName 
//                     << " (taille: " << img.cols << "x" << img.rows << ")" << endl;
//            } else {
//                cout << "? Erreur de lecture: " << imageName << endl;
//            }
//        } else {
//            cout << "? Fichier non trouvé: " << imageName << endl;
//        }
//    }
//    
//    if (loadedCount == 0) {
//        cout << "ERREUR: Aucune image n'a pu être chargée!" << endl;
//        return false;
//    }
//    
//    cout << endl << "RÉSULTAT PARTIE 1.1:" << endl;
//    cout << "- Images chargées avec succès: " << loadedCount << "/" << imageNames.size() << endl;
//    cout << "- Mémoire tampon initialisé avec " << referenceImages.size() << " images" << endl;
//    cout << "- Taille totale du buffer: " << referenceImages.size() << " images en mémoire" << endl;
//    
//    return true;
//}
//
//// ==============================================================================
//// PARTIE 1.2: Calculer les points d'intérêt et descripteurs ORB
//// ==============================================================================
//void computeReferenceDescriptors() {
//    cout << endl << "=== PARTIE 1.2: Calcul des descripteurs ORB ===" << endl;
//    
//    if (referenceImages.empty()) {
//        cout << "ERREUR: Aucune image de référence chargée!" << endl;
//        return;
//    }
//    
//    // Initialiser le détecteur ORB avec des paramètres optimisés
//    int nfeatures = 500;           // RÉDUIT: Nombre maximum de points d'intérêt
//    float scaleFactor = 1.2f;      // Facteur d'échelle entre les niveaux
//    int nlevels = 8;               // Nombre de niveaux de pyramide
//    int edgeThreshold = 31;        // Seuil de détection des contours
//    int firstLevel = 0;            // Premier niveau de la pyramide
//    int WTA_K = 2;                 // Nombre de points pour WTA hash
//    ORB::ScoreType scoreType = ORB::HARRIS_SCORE;  // Type de score
//    int patchSize = 31;            // Taille du patch
//    int fastThreshold = 20;        // Seuil FAST
//    
//    detector = ORB::create(nfeatures, scaleFactor, nlevels, edgeThreshold, 
//                          firstLevel, WTA_K, scoreType, patchSize, fastThreshold);
//    
//    cout << "Détecteur ORB initialisé avec les paramètres OPTIMISÉS:" << endl;
//    cout << "- Nombre max de features: " << nfeatures << " (LIMITÉ pour performance)" << endl;
//    cout << "- Facteur d'échelle: " << scaleFactor << endl;
//    cout << "- Niveaux de pyramide: " << nlevels << endl;
//    cout << "- Seuil FAST: " << fastThreshold << endl;
//    cout << "- Stratégie: Privilégier la QUALITÉ sur la QUANTITÉ" << endl;
//    
//    int totalKeypoints = 0;
//    
//    // Traiter chaque image de référence
//    for (size_t i = 0; i < referenceImages.size(); i++) {
//        auto& refImg = referenceImages[i];
//        
//        cout << "Traitement de l'image " << (i+1) << "/" << referenceImages.size() 
//             << ": " << refImg.filename << endl;
//        
//        // Convertir en niveaux de gris
//        Mat gray;
//        cvtColor(refImg.image, gray, COLOR_BGR2GRAY);
//        
//        // Détecter les points d'intérêt et calculer les descripteurs
//        detector->detectAndCompute(gray, noArray(), refImg.keypoints, refImg.descriptors);
//        
//        refImg.numKeypoints = static_cast<int>(refImg.keypoints.size());
//        totalKeypoints += refImg.numKeypoints;
//        
//        cout << "  ? Points d'intérêt détectés: " << refImg.numKeypoints << endl;
//        cout << "  ? Descripteurs calculés: " << refImg.descriptors.rows << " x " 
//             << refImg.descriptors.cols << " (type: " << refImg.descriptors.type() << ")" << endl;
//        
//        // Vérifier la qualité des descripteurs
//        if (refImg.descriptors.empty()) {
//            cout << "  ? ATTENTION: Aucun descripteur calculé pour cette image!" << endl;
//        } else if (refImg.numKeypoints < 30) {
//            cout << "  ? ATTENTION: Très peu de points d'intérêt détectés (< 30)" << endl;
//        } else if (refImg.numKeypoints < 100) {
//            cout << "  ? INFO: Nombre de points limité (< 100) - acceptable pour ORB" << endl;
//        } else {
//            cout << "  ? EXCELLENT: Bon nombre de points d'intérêt détectés" << endl;
//        }
//        cout << endl;
//    }
//    
//    cout << "RÉSULTAT PARTIE 1.2:" << endl;
//    cout << "- Total des points d'intérêt détectés: " << totalKeypoints << endl;
//    cout << "- Moyenne par image: " << (totalKeypoints / referenceImages.size()) << " points" << endl;
//    cout << "- Images avec descripteurs valides: " << referenceImages.size() << endl;
//    cout << "- Limitation ORB: 500 features max par image (optimisé pour tracking)" << endl;
//    
//    // Statistiques détaillées
//    int minKeypoints = 10000, maxKeypoints = 0;
//    for (const auto& refImg : referenceImages) {
//        minKeypoints = std::min(minKeypoints, refImg.numKeypoints);
//        maxKeypoints = std::max(maxKeypoints, refImg.numKeypoints);
//    }
//    cout << "- Plage de points d'intérêt: [" << minKeypoints << ", " << maxKeypoints << "]" << endl;
//}
//
//// ==============================================================================
//// Fonction pour afficher les images de référence avec leurs points d'intérêt
//// ==============================================================================
//void displayReferenceImages() {
//    cout << endl << "=== AFFICHAGE DES IMAGES DE RÉFÉRENCE ===" << endl;
//    cout << "Appuyez sur une touche pour passer à l'image suivante..." << endl;
//    cout << "Appuyez sur 'q' ou Échap pour passer à la suite..." << endl << endl;
//    
//    for (size_t i = 0; i < referenceImages.size(); i++) {
//        const auto& refImg = referenceImages[i];
//        
//        string windowName = "Image " + to_string(i+1) + "/" + to_string(referenceImages.size()) 
//                           + " - " + refImg.filename;
//        namedWindow(windowName, WINDOW_AUTOSIZE);
//        
//        // Créer une copie pour dessiner les points d'intérêt
//        Mat displayImg = refImg.image.clone();
//        
//        // Dessiner les points d'intérêt
//        drawKeypoints(displayImg, refImg.keypoints, displayImg, 
//                     Scalar(0, 255, 0), DrawMatchesFlags::DRAW_RICH_KEYPOINTS);
//        
//        // Ajouter des informations textuelles
//        string info1 = "Points d'interet: " + to_string(refImg.numKeypoints);
//        string info2 = "Taille: " + to_string(refImg.image.cols) + "x" + to_string(refImg.image.rows);
//        string info3 = "Descripteurs: " + to_string(refImg.descriptors.rows) + " x " + to_string(refImg.descriptors.cols);
//        
//        putText(displayImg, info1, Point(10, 30), FONT_HERSHEY_SIMPLEX, 0.8, Scalar(255, 255, 255), 2);
//        putText(displayImg, info2, Point(10, 60), FONT_HERSHEY_SIMPLEX, 0.8, Scalar(255, 255, 255), 2);
//        putText(displayImg, info3, Point(10, 90), FONT_HERSHEY_SIMPLEX, 0.8, Scalar(255, 255, 255), 2);
//        
//        imshow(windowName, displayImg);
//        
//        char key = static_cast<char>(waitKey(0) & 0xFF);
//        destroyWindow(windowName);
//        
//        if (key == 'q' || key == 27) { // 'q' ou Échap
//            break;
//        }
//    }
//    
//    cout << "Affichage des images de référence terminé." << endl;
//}
//
//// ==============================================================================
//// PARTIE 2.2: Fonction de calcul d'appariement avec KNN
//// ==============================================================================
//vector<DMatch> matchDescriptors(const Mat& queryDescriptors, const Mat& refDescriptors) {
//    cout << "  ? Appariement KNN en cours..." << endl;
//    
//    vector<vector<DMatch>> knnMatches;
//    vector<DMatch> goodMatches;
//    
//    // Vérifier que les descripteurs ne sont pas vides
//    if (queryDescriptors.empty() || refDescriptors.empty()) {
//        cout << "  ? Descripteurs vides - aucun appariement possible" << endl;
//        return goodMatches;
//    }
//    
//    // Utiliser KNN avec k=2 pour trouver les 2 plus proches voisins
//    try {
//        matcher.knnMatch(queryDescriptors, refDescriptors, knnMatches, 2);
//        cout << "  ? KNN terminé - " << knnMatches.size() << " correspondances candidates" << endl;
//    } catch (const cv::Exception& e) {
//        cout << "  ? Erreur lors du KNN matching: " << e.what() << endl;
//        return goodMatches;
//    }
//    
//    // Test de ratio de Lowe pour filtrer les bonnes correspondances
//    const float ratioThresh = 0.75f;  // Seuil pour le test de ratio
//    int validMatches = 0;
//    
//    for (size_t i = 0; i < knnMatches.size(); i++) {
//        // Vérifier qu'on a bien 2 voisins
//        if (knnMatches[i].size() >= 2) {
//            float ratio = knnMatches[i][0].distance / knnMatches[i][1].distance;
//            
//            // Si le ratio est inférieur au seuil, c'est une bonne correspondance
//            if (ratio < ratioThresh) {
//                goodMatches.push_back(knnMatches[i][0]);
//                validMatches++;
//            }
//        }
//    }
//    
//    cout << "  ? Test de ratio terminé - " << validMatches << " bonnes correspondances" << endl;
//    if (knnMatches.size() > 0) {
//        cout << "  ? Ratio de filtrage: " << (validMatches * 100.0 / knnMatches.size()) << "%" << endl;
//    }
//    
//    return goodMatches;
//}
//
//// ==============================================================================
//// PARTIE 2.3: Fonction de validation d'appariement avec homographie
//// ==============================================================================
//int validateMatches(const vector<KeyPoint>& queryKpts, const vector<KeyPoint>& refKpts, 
//                   const vector<DMatch>& matches, const string& refImageName) {
//    cout << "  ? Validation avec homographie..." << endl;
//    
//    // Vérifier qu'on a au moins 4 correspondances (minimum pour homographie)
//    if (matches.size() < 4) {
//        cout << "  ? Pas assez de correspondances (" << matches.size() << " < 4) - pas d'homographie" << endl;
//        return 0;
//    }
//    
//    cout << "  ? " << matches.size() << " correspondances à valider" << endl;
//    
//    // Extraire les points correspondants
//    vector<Point2f> queryPoints, refPoints;
//    for (const auto& match : matches) {
//        queryPoints.push_back(queryKpts[match.queryIdx].pt);
//        refPoints.push_back(refKpts[match.trainIdx].pt);
//    }
//    
//    // Calculer l'homographie avec RANSAC
//    vector<uchar> inlierMask;
//    double ransacReprojThreshold = 3.0;  // Seuil de 3px comme demandé
//    
//    Mat homography;
//    try {
//        homography = findHomography(queryPoints, refPoints, 
//                                   RANSAC, ransacReprojThreshold, inlierMask);
//        cout << "  ? Homographie calculée avec RANSAC (seuil: " << ransacReprojThreshold << "px)" << endl;
//    } catch (const cv::Exception& e) {
//        cout << "  ? Erreur lors du calcul d'homographie: " << e.what() << endl;
//        return 0;
//    }
//    
//    // Vérifier que l'homographie est valide
//    if (homography.empty()) {
//        cout << "  ? Homographie invalide - pas de transformation cohérente" << endl;
//        return 0;
//    }
//    
//    // Compter les inliers (vrais positifs)
//    int inlierCount = 0;
//    int outlierCount = 0;
//    
//    for (size_t i = 0; i < inlierMask.size(); i++) {
//        if (inlierMask[i]) {
//            inlierCount++;
//        } else {
//            outlierCount++;
//        }
//    }
//    
//    // Calculer le pourcentage d'inliers
//    float inlierPercentage = (inlierCount * 100.0f) / matches.size();
//    
//    cout << "  ? Résultats de validation:" << endl;
//    cout << "    • Inliers (vrais positifs): " << inlierCount << endl;
//    cout << "    • Outliers (faux positifs): " << outlierCount << endl;
//    cout << "    • Pourcentage d'inliers: " << inlierPercentage << "%" << endl;
//    cout << "    • Image de référence: " << refImageName << endl;
//    
//    // Critère de validation : au moins 10 inliers et 30% d'inliers minimum
//    if (inlierCount >= 10 && inlierPercentage >= 30.0f) {
//        cout << "  ? VALIDATION RÉUSSIE - Correspondance fiable détectée!" << endl;
//    } else if (inlierCount >= 6) {
//        cout << "  ~ VALIDATION PARTIELLE - Correspondance possible mais faible" << endl;
//    } else {
//        cout << "  ? VALIDATION ÉCHOUÉE - Correspondance non fiable" << endl;
//    }
//    
//    return inlierCount;
//}
//
//// ==============================================================================
//// PARTIE 2.1: Traitement d'une image requête (détection + appariement)
//// ==============================================================================
//void processQueryImage(const Mat& queryImage, int frameNumber, bool showResults = true) {
//    currentQueryImage = queryImage.clone();  // Sauvegarder pour la Partie 3
//    
//    if (showResults) {
//        cout << endl << "=== TRAITEMENT IMAGE REQUÊTE - Frame " << frameNumber << " ===" << endl;
//    }
//    
//    // Convertir l'image requête en niveaux de gris
//    Mat queryGray;
//    cvtColor(queryImage, queryGray, COLOR_BGR2GRAY);
//    
//    // Détecter les points d'intérêt et calculer les descripteurs pour l'image requête
//    vector<KeyPoint> queryKeypoints;
//    Mat queryDescriptors;
//    
//    detector->detectAndCompute(queryGray, noArray(), queryKeypoints, queryDescriptors);
//    
//    if (showResults) {
//        cout << "? Points d'intérêt détectés dans l'image requête: " << queryKeypoints.size() << endl;
//    }
//    
//    if (queryKeypoints.empty()) {
//        currentRecognizedId = -1;
//        if (showResults) {
//            cout << "? Aucun point d'intérêt détecté dans l'image requête!" << endl;
//        }
//        return;
//    }
//    
//    // PARTIE 3.1: Classification de l'image requête
//    int recognizedId = classifyQueryImage(queryKeypoints, queryDescriptors);
//    currentRecognizedId = recognizedId;
//    
//    // Si une image est reconnue, afficher les détails et correspondances
//    if (recognizedId >= 0 && showResults) {
//        const auto& refImg = referenceImages[recognizedId];
//        
//        cout << endl << "=== RÉSULTAT FRAME " << frameNumber << " ===" << endl;
//        cout << "? IMAGE RECONNUE:" << endl;
//        cout << "  • ID: " << recognizedId << endl;
//        cout << "  • Nom: " << refImg.filename << endl;
//        cout << "  • Points de référence: " << refImg.numKeypoints << endl;
//        
//        // Note: Les correspondances seront affichées dans la boucle principale
//        
//    } else if (showResults) {
//        cout << endl << "=== RÉSULTAT FRAME " << frameNumber << " ===" << endl;
//        cout << "? AUCUNE IMAGE RECONNUE" << endl;
//        cout << "  • Vérifiez l'éclairage, l'angle ou la présence d'objets de référence" << endl;
//        
//        // Effacer la fenêtre des correspondances
//        Mat empty = Mat::zeros(300, 600, CV_8UC3);
//        putText(empty, "Aucune correspondance", Point(150, 150),
//               FONT_HERSHEY_SIMPLEX, 1, Scalar(255, 255, 255), 2);
//        putText(empty, "Presentez un objet de reference", Point(80, 200),
//               FONT_HERSHEY_SIMPLEX, 0.8, Scalar(255, 255, 0), 2);
//        namedWindow("Correspondences", WINDOW_AUTOSIZE);
//        imshow("Correspondences", empty);
//    }
//    
//    if (showResults) {
//        cout << "=============================================" << endl;
//    }
//}
//
//// ==============================================================================
//// PARTIE 3.1: Classification d'image - Trouver l'image reconnue
//// ==============================================================================
//int classifyQueryImage(const vector<KeyPoint>& queryKpts, const Mat& queryDescriptors) {
//    cout << "  ? Classification en cours..." << endl;
//    
//    int bestMatchId = -1;
//    int maxInliers = 0;
//    const int minInliers = 8;  // Seuil minimum pour considérer une reconnaissance valide
//    
//    if (queryDescriptors.empty()) {
//        return -1;
//    }
//    
//    // Tester chaque image de référence
//    for (size_t i = 0; i < referenceImages.size(); i++) {
//        // Appariement des descripteurs (Partie 2.2)
//        vector<DMatch> matches = matchDescriptors(queryDescriptors, referenceImages[i].descriptors);
//        
//        if (matches.size() < 4) {
//            continue;  // Pas assez de correspondances
//        }
//        
//        // Validation avec homographie (Partie 2.3)
//        int inliers = validateMatches(queryKpts, referenceImages[i].keypoints, matches, referenceImages[i].filename);
//        
//        // Garder la meilleure correspondance
//        if (inliers > maxInliers && inliers >= minInliers) {
//            maxInliers = inliers;
//            bestMatchId = static_cast<int>(i);
//        }
//    }
//    
//    if (bestMatchId >= 0) {
//        cout << "  ? Image reconnue: " << referenceImages[bestMatchId].filename 
//             << " (ID: " << bestMatchId << ", " << maxInliers << " inliers)" << endl;
//    } else {
//        cout << "  ? Aucune image reconnue (seuil minimum: " << minInliers << " inliers)" << endl;
//    }
//    
//    return bestMatchId;
//}
//
//// ==============================================================================
//// PARTIE 3.2: Affichage de l'image de référence sur l'image requête
//// ==============================================================================
//// ==============================================================================
//// PARTIE 3.2: Affichage de l'image de référence sur l'image requête
//// ==============================================================================
//void displayReferenceOverlay(Mat& displayFrame, int recognizedId) {
//    if (recognizedId < 0 || recognizedId >= static_cast<int>(referenceImages.size())) {
//        return;
//    }
//    
//    const auto& refImg = referenceImages[recognizedId];
//    
//    // Redimensionner l'image de référence pour l'overlay
//    int overlayWidth = 200;
//    int overlayHeight = static_cast<int>(refImg.image.rows * overlayWidth / refImg.image.cols);
//    
//    // S'assurer que l'overlay rentre dans l'image
//    if (overlayWidth > displayFrame.cols - 20 || overlayHeight > displayFrame.rows - 100) {
//        overlayWidth = std::min(displayFrame.cols - 20, 150);
//        overlayHeight = static_cast<int>(refImg.image.rows * overlayWidth / refImg.image.cols);
//    }
//    
//    Mat overlayImg;
//    resize(refImg.image, overlayImg, Size(overlayWidth, overlayHeight));
//    
//    // Position de l'overlay (coin supérieur droit)
//    int x = displayFrame.cols - overlayWidth - 10;
//    int y = 10;
//    
//    // Créer une zone avec bordure verte
//    Rect overlayRect(x - 5, y - 5, overlayWidth + 10, overlayHeight + 10);
//    if (overlayRect.x >= 0 && overlayRect.y >= 0 && 
//        overlayRect.x + overlayRect.width <= displayFrame.cols &&
//        overlayRect.y + overlayRect.height <= displayFrame.rows) {
//        
//        // Bordure verte
//        rectangle(displayFrame, overlayRect, Scalar(0, 255, 0), 3);
//        
//        // Coller l'image de référence
//        Rect imgRect(x, y, overlayWidth, overlayHeight);
//        overlayImg.copyTo(displayFrame(imgRect));
//        
//        // Ajouter le texte d'identification
//        string text = "RECONNUE: " + refImg.filename;
//        int textY = y + overlayHeight + 25;
//        
//        // Fond semi-transparent pour le texte
//        Rect textBg(x - 5, textY - 20, overlayWidth + 10, 30);
//        rectangle(displayFrame, textBg, Scalar(0, 0, 0), -1);
//        
//        putText(displayFrame, text, Point(x, textY), 
//                FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 255, 0), 2);
//        
//        // Afficher le nombre de points d'intérêt
//        string infoText = to_string(refImg.numKeypoints) + " points";
//        putText(displayFrame, infoText, Point(x, textY + 20), 
//                FONT_HERSHEY_SIMPLEX, 0.5, Scalar(255, 255, 255), 1);
//    }
//}
//
//// ==============================================================================
//// PARTIE 3.3: Fonction d'affichage des correspondances
//// ==============================================================================
//// ==============================================================================
//// PARTIE 3.3: Fonction d'affichage des correspondances
//// ==============================================================================
//void showCorrespondences(const Mat& queryImg, const Mat& refImg,
//                        const vector<KeyPoint>& queryKpts, const vector<KeyPoint>& refKpts,
//                        const vector<DMatch>& matches, const string& refName) {
//    
//    if (matches.empty()) {
//        return;
//    }
//    
//    cout << "  ? Affichage des correspondances: " << matches.size() << " matches" << endl;
//    
//    // Créer l'image de correspondances EXACTEMENT comme dans votre figure
//    Mat imgMatches;
//    drawMatches(queryImg, queryKpts, refImg, refKpts, matches, imgMatches,
//                Scalar(0, 255, 0), Scalar(0, 255, 0), vector<char>(),  // Lignes vertes
//                DrawMatchesFlags::NOT_DRAW_SINGLE_POINTS);
//    
//    // SOLUTION: Redimensionner l'image si elle est trop grande pour l'affichage
//    Mat displayImg = imgMatches.clone();
//    
//    // Calculer une taille d'affichage appropriée (largeur max 1200px)
//    int maxWidth = 1200;
//    int maxHeight = 800;
//    
//    if (displayImg.cols > maxWidth || displayImg.rows > maxHeight) {
//        double scaleX = static_cast<double>(maxWidth) / displayImg.cols;
//        double scaleY = static_cast<double>(maxHeight) / displayImg.rows;
//        double scale = std::min(scaleX, scaleY);  // Garder les proportions
//        
//        int newWidth = static_cast<int>(displayImg.cols * scale);
//        int newHeight = static_cast<int>(displayImg.rows * scale);
//        
//        Mat resizedImg;
//        resize(displayImg, resizedImg, Size(newWidth, newHeight));
//        displayImg = resizedImg;
//        
//        cout << "  ? Image redimensionnée pour l'affichage: " << newWidth << "x" << newHeight << endl;
//    }
//    
//    // Afficher dans la fenêtre "Correspondences" avec redimensionnement automatique
//    namedWindow("Correspondences", WINDOW_NORMAL);  // WINDOW_NORMAL permet le redimensionnement
//    imshow("Correspondences", displayImg);
//    
//    // Optionnel: ajuster la taille de la fenêtre automatiquement
//    resizeWindow("Correspondences", displayImg.cols, displayImg.rows);
//}
//
//// ==============================================================================
//// PARTIE 3.4: Callback pour le curseur de contrôle vidéo
//// ==============================================================================
//void onTrackbar(int value, void* userdata) {
//    VideoCapture* capture = static_cast<VideoCapture*>(userdata);
//    if (capture && capture->isOpened()) {
//        capture->set(CAP_PROP_POS_FRAMES, value);
//        videoPosition = value;
//        cout << "? Saut à la frame " << value << endl;
//    }
//}
//
//// ==============================================================================
//// PARTIE 3.4: Fonction complète de traitement vidéo avec interface comme les figures
//// ==============================================================================
//void processVideoStreamWithControls(const string& videoPath) {
//    cout << endl << "=== PARTIE 3: CLASSIFICATION ET RENDU VISUEL ===" << endl;
//    
//    // Essayer d'ouvrir la vidéo
//    bool videoOpened = false;
//    bool isVideoFile = false;
//    
//    if (!videoPath.empty() && fileExists(videoPath)) {
//        cap.open(videoPath);
//        if (cap.isOpened()) {
//            cout << "? Vidéo ouverte: " << videoPath << endl;
//            videoOpened = true;
//            isVideoFile = true;
//        }
//    }
//    
//    // Si pas de vidéo, essayer la caméra
//    if (!videoOpened) {
//        cout << "? Tentative d'ouverture de la caméra..." << endl;
//        cap.open(0);
//        if (cap.isOpened()) {
//            cout << "? Caméra ouverte avec succès" << endl;
//            videoOpened = true;
//            isVideoFile = false;
//        }
//    }
//    
//    if (!videoOpened) {
//        cout << "? ERREUR: Impossible d'ouvrir la vidéo ou la caméra!" << endl;
//        return;
//    }
//    
//    // Informations sur le flux vidéo et curseur de contrôle
//    int totalFrames = 0;
//    if (isVideoFile) {
//        totalFrames = static_cast<int>(cap.get(CAP_PROP_FRAME_COUNT));
//        double fps = cap.get(CAP_PROP_FPS);
//        cout << "? Informations vidéo:" << endl;
//        cout << "  • Frames totales: " << totalFrames << endl;
//        cout << "  • FPS: " << fps << endl;
//        
//        // PARTIE 3.4: Ajouter le curseur de défilement
//        namedWindow("Controle Video", WINDOW_AUTOSIZE);
//        createTrackbar("Position", "Controle Video", &videoPosition, totalFrames - 1, onTrackbar, &cap);
//        cout << "  • Curseur de contrôle ajouté" << endl;
//    }
//    
//    // Créer les fenêtres principales EXACTEMENT comme dans les figures
//    namedWindow("Markerless Tracking", WINDOW_AUTOSIZE);  // Nom exact de la Figure 1
//    namedWindow("Correspondences", WINDOW_AUTOSIZE);      // Nom exact de la Figure 2
//    
//    cout << endl << "? CONTRÔLES DISPONIBLES:" << endl;
//    cout << "  • 'q' ou Échap: Quitter" << endl;
//    cout << "  • Espace: Pause/Reprendre" << endl;
//    cout << "  • 'r': Redémarrer la vidéo" << endl;
//    cout << "  • 's': Mode pas à pas" << endl;
//    if (isVideoFile) {
//        cout << "  • Curseur: Navigation dans la vidéo" << endl;
//    }
//    cout << endl << "? Démarrage du tracking..." << endl;
//    
//    Mat frame;
//    int frameNumber = 0;
//    bool stepMode = false;
//    
//    // Boucle principale avec interface conforme aux figures
//    while (true) {
//        if (!pauseVideo && !stepMode) {
//            bool ret = cap.read(frame);
//            
//            if (!ret) {
//                // PARTIE 3.4: Fin de vidéo - repositionner au début
//                if (isVideoFile) {
//                    cout << endl << "? Fin de vidéo atteinte - repositionnement au début" << endl;
//                    cout << "? Appuyez sur une touche pour relancer..." << endl;
//                    
//                    // Repositionner au début
//                    cap.set(CAP_PROP_POS_FRAMES, 0);
//                    videoPosition = 0;
//                    frameNumber = 0;
//                    
//                    if (totalFrames > 0) {
//                        setTrackbarPos("Position", "Controle Video", 0);
//                    }
//                    
//                    // Attendre une touche
//                    pauseVideo = true;
//                    continue;
//                } else {
//                    cout << endl << "? Erreur de lecture caméra" << endl;
//                    break;
//                }
//            }
//            
//            frameNumber++;
//            videoPosition = static_cast<int>(cap.get(CAP_PROP_POS_FRAMES));
//            
//            // Mettre à jour le curseur
//            if (isVideoFile && totalFrames > 0) {
//                setTrackbarPos("Position", "Controle Video", videoPosition);
//            }
//        } else if (stepMode) {
//            // Mode pas à pas
//            cout << "? Mode pas à pas - Appuyez sur 's' pour la frame suivante" << endl;
//            bool ret = cap.read(frame);
//            if (!ret) {
//                cout << "? Fin de vidéo en mode pas à pas" << endl;
//                break;
//            }
//            frameNumber++;
//            stepMode = false;  // Pause après chaque frame
//        } else {
//            // En pause - lire la frame courante sans avancer
//            if (!frame.empty()) {
//                // Garder la frame actuelle
//            } else {
//                cap.read(frame);
//            }
//        }
//        
//        if (frame.empty()) {
//            continue;
//        }
//        
//        // PARTIE 2+3: Traitement de l'image requête avec classification
//        processQueryImage(frame, frameNumber, frameNumber % 30 == 0);  // Log détaillé chaque 30 frames
//        
//        // PARTIE 3.2: Créer l'affichage principal EXACT comme Figure 1
//        Mat displayFrame = frame.clone();
//        
//        // Ajouter la barre d'information en haut avec le numéro de frame
//        Rect headerRect(0, 0, displayFrame.cols, 40);
//        rectangle(displayFrame, headerRect, Scalar(200, 200, 200), -1);  // Fond gris clair
//        
//        string frameInfo = "Frames: " + to_string(frameNumber);
//        putText(displayFrame, frameInfo, Point(10, 25), 
//                FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0, 0, 0), 2);  // Texte noir
//        
//        // PARTIE 3.2: Afficher l'image de référence reconnue en overlay (coin supérieur gauche comme Figure 1)
//        if (currentRecognizedId >= 0) {
//            const auto& refImg = referenceImages[currentRecognizedId];
//            
//            // Redimensionner l'image de référence pour l'overlay
//            int overlayWidth = 150;
//            int overlayHeight = static_cast<int>(refImg.image.rows * overlayWidth / refImg.image.cols);
//            
//            // S'assurer que l'overlay rentre dans l'image
//            if (overlayHeight > displayFrame.rows - 80) {
//                overlayHeight = displayFrame.rows - 80;
//                overlayWidth = static_cast<int>(refImg.image.cols * overlayHeight / refImg.image.rows);
//            }
//            
//            Mat overlayImg;
//            resize(refImg.image, overlayImg, Size(overlayWidth, overlayHeight));
//            
//            // Position de l'overlay (coin supérieur gauche comme dans Figure 1)
//            int x = 10;
//            int y = 50;  // Sous la barre d'info
//            
//            // Créer une zone avec bordure verte épaisse
//            Rect overlayRect(x - 3, y - 3, overlayWidth + 6, overlayHeight + 6);
//            if (overlayRect.x >= 0 && overlayRect.y >= 0 && 
//                overlayRect.x + overlayRect.width <= displayFrame.cols &&
//                overlayRect.y + overlayRect.height <= displayFrame.rows) {
//                
//                // Bordure verte épaisse comme dans la figure
//                rectangle(displayFrame, overlayRect, Scalar(0, 255, 0), 4);
//                
//                // Coller l'image de référence
//                Rect imgRect(x, y, overlayWidth, overlayHeight);
//                overlayImg.copyTo(displayFrame(imgRect));
//            }
//        }
//        
//        // Afficher dans la fenêtre principale avec le nom exact de la Figure 1
//        imshow("Markerless Tracking", displayFrame);
//        
//        // PARTIE 3.3: Gérer la fenêtre des correspondances (Figure 2)
//        if (currentRecognizedId >= 0) {
//            // Recalculer les correspondances pour l'affichage
//            Mat queryGray;
//            cvtColor(frame, queryGray, COLOR_BGR2GRAY);
//            vector<KeyPoint> currentKeypoints;
//            Mat currentDescriptors;
//            detector->detectAndCompute(queryGray, noArray(), currentKeypoints, currentDescriptors);
//            
//            if (!currentDescriptors.empty()) {
//                const auto& refImg = referenceImages[currentRecognizedId];
//                vector<DMatch> finalMatches = matchDescriptors(currentDescriptors, refImg.descriptors);
//                
//                if (!finalMatches.empty()) {
//                    // Limiter le nombre de correspondances pour la clarté (comme dans Figure 2)
//                    if (finalMatches.size() > 50) {
//                        sort(finalMatches.begin(), finalMatches.end(), 
//                             [](const DMatch& a, const DMatch& b) { return a.distance < b.distance; });
//                        finalMatches.resize(50);  // Garder les 50 meilleures
//                    }
//                    
//                    // Afficher les correspondances EXACTEMENT comme dans votre figure
//                    showCorrespondences(frame, refImg.image, currentKeypoints, refImg.keypoints,
//                                      finalMatches, refImg.filename);
//                }
//            }
//        } else {
//            // Aucune correspondance - afficher un message
//            Mat empty = Mat::zeros(300, 600, CV_8UC3);
//            putText(empty, "Aucune correspondance detectee", Point(100, 150),
//                   FONT_HERSHEY_SIMPLEX, 1, Scalar(255, 255, 255), 2);
//            putText(empty, "Presentez un objet de reference", Point(80, 200),
//                   FONT_HERSHEY_SIMPLEX, 0.8, Scalar(0, 255, 255), 2);
//            imshow("Correspondences", empty);
//        }
//        
//        // Gestion des touches avec toutes les fonctionnalités
//        int waitTime = (pauseVideo || stepMode) ? 0 : 30;
//        char key = static_cast<char>(waitKey(waitTime) & 0xFF);
//        
//        if (key == 'q' || key == 27) {  // Quitter
//            break;
//        } else if (key == ' ') {  // Espace: Pause/Reprendre
//            pauseVideo = !pauseVideo;
//            stepMode = false;
//            cout << "? " << (pauseVideo ? "PAUSE" : "REPRISE") << endl;
//        } else if (key == 'r') {  // Redémarrer
//            if (isVideoFile) {
//                cap.set(CAP_PROP_POS_FRAMES, 0);
//                videoPosition = 0;
//                frameNumber = 0;
//                pauseVideo = false;
//                stepMode = false;
//                if (totalFrames > 0) {
//                    setTrackbarPos("Position", "Controle Video", 0);
//                }
//                cout << "? Vidéo redémarrée" << endl;
//            }
//        } else if (key == 's') {  // Mode pas à pas
//            stepMode = true;
//            pauseVideo = false;
//            cout << "? Mode pas à pas activé" << endl;
//        }
//        
//        // Limitation pour éviter la surcharge
//        if (!pauseVideo && !stepMode && frameNumber % 2 != 0) {
//            continue;  // Traiter 1 frame sur 2 pour de meilleures performances
//        }
//    }
//    
//    cap.release();
//    cv::destroyAllWindows();
//    cout << endl << "? Session de tracking terminée" << endl;
//    cout << "  • Total frames traitées: " << frameNumber << endl;
//    cout << "  • Dernière reconnaissance: " << 
//        (currentRecognizedId >= 0 ? referenceImages[currentRecognizedId].filename : "Aucune") << endl;
//}
//
//// ==============================================================================
//// FONCTION PRINCIPALE - PARTIES 1, 2 ET 3 COMPLÈTES
//// ==============================================================================
//int main() {
//    cout << "=====================================================================" << endl;
//    cout << "    TP3: Descripteurs locaux invariants pour le suivi d'objet 2D" << endl;
//    cout << "                    PARTIES 1, 2 ET 3 COMPLÈTES" << endl;
//    cout << "=====================================================================" << endl;
//    cout << endl;
//    
//    // Configuration des chemins
//    string imagesPath = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/images";
//    string videoPath = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/video/videoTuto3.MOV";
//    
//    // ========================================================================= =
//    // PARTIE 1: PRÉPARATION DES IMAGES DE RÉFÉRENCE
//    // ==========================================================================
//    cout << "ÉTAPE 1: Préparation de la base d'images de référence" << endl;
//    cout << "-----------------------------------------------------" << endl;
//    
//    // PARTIE 1.1: Chargement des images de référence
//    if (!loadReferenceImages(imagesPath)) {
//        cout << "ÉCHEC: Impossible de charger les images de référence." << endl;
//        cout << "Vérifiez que le dossier existe et contient les images." << endl;
//        return -1;
//    }
//    
//    // PARTIE 1.2: Calcul des descripteurs ORB
//    computeReferenceDescriptors();
//    
//    // Initialiser le matcher pour la partie 2
//    matcher = BFMatcher(NORM_HAMMING, false);  // NORM_HAMMING pour descripteurs ORB binaires
//    cout << "? Matcher BF initialisé (NORM_HAMMING pour ORB)" << endl;
//    
//    // ========================================================================= =
//    // TRANSITION ENTRE PARTIE 1 ET 2
//    // ==========================================================================
//    cout << endl << "=====================================================================" << endl;
//    cout << "                    PARTIE 1 TERMINÉE AVEC SUCCÈS" << endl;
//    cout << "=====================================================================" << endl;
//    cout << "? " << referenceImages.size() << " images de référence prêtes" << endl;
//    
//    int totalPoints = 0;
//    for (const auto& refImg : referenceImages) {
//        totalPoints += refImg.numKeypoints;
//    }
//    cout << "? " << totalPoints << " points d'intérêt au total" << endl;
//    cout << "? Matcher configuré pour l'appariement" << endl;
//    cout << endl;
//    
//    // Demander si l'utilisateur veut voir les images de référence
//    cout << "Voulez-vous visualiser les images de référence? (y/n): ";
//    char choice;
//    std::cin >> choice;
//    
//    if (choice == 'y' || choice == 'Y') {
//        displayReferenceImages();
//    }
//    
//    // ========================================================================= =
//    // PARTIE 2+3: CLASSIFICATION ET RENDU VISUEL EN TEMPS RÉEL
//    // ==========================================================================
//    cout << endl << "=====================================================================" << endl;
//    cout << "                      DÉBUT PARTIES 2 & 3" << endl;
//    cout << "        Appariement, Classification et Rendu Visuel" << endl;
//    cout << "=====================================================================" << endl;
//    
//    cout << "Voulez-vous démarrer le système de tracking complet? (y/n): ";
//    std::cin >> choice;
//    
//    if (choice == 'y' || choice == 'Y') {
//        processVideoStreamWithControls(videoPath);
//    } else {
//        cout << "? Système de tracking ignoré par l'utilisateur" << endl;
//    }
//    
//    // ========================================================================= =
//    // RÉSUMÉ FINAL
//    // ==========================================================================
//    cout << endl << "=====================================================================" << endl;
//    cout << "                 TP3 PARTIES 1, 2 ET 3 TERMINÉES" << endl;
//    cout << "=====================================================================" << endl;
//    cout << "PARTIE 1 - Préparation:" << endl;
//    cout << "? Chargement des images de référence" << endl;
//    cout << "? Calcul des descripteurs ORB" << endl;
//    cout << endl;
//    cout << "PARTIE 2 - Appariement:" << endl;
//    cout << "? Détection de points d'intérêt en temps réel (2.1)" << endl;
//    cout << "? Appariement KNN des descripteurs (2.2)" << endl;
//    cout << "? Validation par homographie (2.3)" << endl;
//    cout << endl;
//    cout << "PARTIE 3 - Classification et Rendu:" << endl;
//    cout << "? Classification d'image par seuillage (3.1)" << endl;
//    cout << "? Affichage d'overlay de l'image reconnue (3.2)" << endl;
//    cout << "? Visualisation des correspondances (3.3)" << endl;
//    cout << "? Contrôle vidéo avec curseur et navigation (3.4)" << endl;
//    cout << endl;
//    cout << "?? SYSTÈME DE TRACKING COMPLET IMPLÉMENTÉ!" << endl;
//    cout << "   Toutes les spécifications du TP3 ont été réalisées avec succès." << endl;
//    
//    return 0;
//}