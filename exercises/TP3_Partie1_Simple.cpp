//#include <opencv2/opencv.hpp>
//#include <opencv2/features2d.hpp>
//#include <iostream>
//#include <vector>
//#include <string>
//#include <io.h>
//
//using namespace cv;
//using std::cout;
//using std::endl;
//using std::string;
//using std::vector;
//using std::to_string;
//
//// Structure simple pour la Partie 1
//struct ReferenceImage {
//    Mat image;
//    vector<KeyPoint> keypoints;
//    Mat descriptors;
//    string filename;
//};
//
//// Variables globales pour la Partie 1 uniquement
//vector<ReferenceImage> referenceImages;
//Ptr<ORB> detector;
//
//// Fonction utilitaire
//bool fileExists(const string& filename) {
//    return _access(filename.c_str(), 0) == 0;
//}
//
//// PARTIE 1.1: Chargement des images de référence
//bool loadReferenceImages(const string& folderPath) {
//    cout << "=== PARTIE 1.1: Chargement des images ===" << endl;
//    
//    // Liste exacte de vos images
//    vector<string> imageNames = {
//        "2007_003711.jpg", "2007_006277.jpg", "2007_006832.jpg", "2007_009030.jpg",
//        "2007_009082.jpg", "2007_009348.jpg", "2007_009597.jpg", "2007_009788.jpg",
//        "2007_009794.jpg", "2007_009807.jpg", "2007_009832.jpg", "2007_009889.jpg",
//        "2007_009897.jpg", "2008_000149.jpg", "2008_000177.jpg", "2008_000181.jpg",
//        "2008_000183.jpg", "2008_000185.jpg", "2008_000189.jpg", "2009_000012.jpg"
//    };
//    
//    cout << "Dossier: " << folderPath << endl;
//    cout << "Recherche de " << imageNames.size() << " images..." << endl << endl;
//    
//    int loaded = 0;
//    for (const string& name : imageNames) {
//        string fullPath = folderPath + "/" + name;
//        
//        if (fileExists(fullPath)) {
//            Mat img = imread(fullPath);
//            if (!img.empty()) {
//                ReferenceImage ref;
//                ref.image = img;
//                ref.filename = name;
//                referenceImages.push_back(ref);
//                loaded++;
//                cout << "[" << loaded << "] " << name << " - " << img.cols << "x" << img.rows << endl;
//            }
//        } else {
//            cout << "[X] " << name << " - NON TROUVÉE" << endl;
//        }
//    }
//    
//    cout << endl << "RÉSULTAT: " << loaded << "/" << imageNames.size() << " images chargées" << endl;
//    return loaded > 0;
//}
//
//// PARTIE 1.2: Calcul des descripteurs ORB
//void computeReferenceDescriptors() {
//    cout << endl << "=== PARTIE 1.2: Calcul des descripteurs ORB ===" << endl;
//    
//    // Initialiser ORB
//    detector = ORB::create(1000);
//    cout << "Détecteur ORB créé (max 1000 features)" << endl << endl;
//    
//    int totalKeypoints = 0;
//    
//    for (size_t i = 0; i < referenceImages.size(); i++) {
//        auto& ref = referenceImages[i];
//        
//        // Conversion en niveaux de gris
//        Mat gray;
//        cvtColor(ref.image, gray, COLOR_BGR2GRAY);
//        
//        // Détection et calcul des descripteurs
//        detector->detectAndCompute(gray, noArray(), ref.keypoints, ref.descriptors);
//        
//        int numKeys = static_cast<int>(ref.keypoints.size());
//        totalKeypoints += numKeys;
//        
//        cout << "[" << (i+1) << "] " << ref.filename << endl;
//        cout << "    Points d'intérêt: " << numKeys << endl;
//        cout << "    Descripteurs: " << ref.descriptors.rows << "x" << ref.descriptors.cols << endl;
//        
//        if (numKeys < 50) {
//            cout << "    ⚠ Peu de points détectés!" << endl;
//        }
//        cout << endl;
//    }
//    
//    cout << "RÉSULTAT TOTAL:" << endl;
//    cout << "- Points d'intérêt: " << totalKeypoints << endl;
//    cout << "- Moyenne par image: " << (totalKeypoints / referenceImages.size()) << endl;
//}
//
//// Fonction principale pour la Partie 1
//int main() {
//    cout << "================================================================" << endl;
//    cout << "               TP3 - PARTIE 1 SEULEMENT" << endl;
//    cout << "    Détection de points d'intérêt et descripteurs ORB" << endl;
//    cout << "================================================================" << endl << endl;
//    
//    string imagesPath = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/images";
//    
//    // Étape 1.1: Charger les images
//    if (!loadReferenceImages(imagesPath)) {
//        cout << "ÉCHEC: Impossible de charger les images!" << endl;
//        return -1;
//    }
//    
//    // Étape 1.2: Calculer les descripteurs
//    computeReferenceDescriptors();
//    
//    // Résumé final
//    cout << endl << "================================================================" << endl;
//    cout << "                    PARTIE 1 TERMINÉE" << endl;
//    cout << "================================================================" << endl;
//    cout << "✓ Images en mémoire: " << referenceImages.size() << endl;
//    cout << "✓ Descripteurs ORB calculés pour toutes les images" << endl;
//    cout << "✓ Base de données prête pour l'appariement (Partie 2)" << endl << endl;
//    
//    cout << "Appuyez sur Entrée pour terminer...";
//    std::cin.get();
//    
//    return 0;
//}