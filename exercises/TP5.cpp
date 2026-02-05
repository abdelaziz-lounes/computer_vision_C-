//#include <opencv2/opencv.hpp>
//#include <opencv2/dnn.hpp>
//#include <iostream>
//#include <fstream>
//#include <vector>
//#include <string>
//#include <sstream>
//#include <iomanip>
//
//using namespace cv;
//using namespace cv::dnn;
//using namespace std;
//
//// Fonction pour dessiner les boîtes englobantes détectées
//void drawBoundingBoxes(Mat& frame, const vector<Rect>& boxes, const vector<float>& confidences, 
//                       const vector<int>& classIds, const vector<string>& classes)
//{
//    for (size_t i = 0; i < boxes.size(); i++)
//    {
//        // Dessiner le rectangle de la boîte englobante
//        rectangle(frame, boxes[i], Scalar(0, 255, 0), 2);
//        
//        // Préparer le texte avec le nom de la classe et le score de confiance
//        ostringstream labelOss;
//        labelOss << classes[classIds[i]] << ": " << fixed << setprecision(3) << confidences[i];
//        string label = labelOss.str();
//        
//        // Calculer la taille du texte pour le fond
//        int baseLine;
//        Size labelSize = getTextSize(label, FONT_HERSHEY_SIMPLEX, 0.5, 1, &baseLine);
//        
//        // Dessiner le fond du texte
//        rectangle(frame, Point(boxes[i].x, boxes[i].y - labelSize.height - 10),
//                  Point(boxes[i].x + labelSize.width, boxes[i].y), Scalar(0, 255, 0), FILLED);
//        
//        // Dessiner le texte
//        putText(frame, label, Point(boxes[i].x, boxes[i].y - 5), 
//                FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 0), 1);
//    }
//}
//
//// Partie 5 : Fonction d'affichage des résultats
//void drawPredictions(Mat& frame, const vector<Rect>& boxes, const vector<float>& confidences, 
//                     const vector<int>& classIds, const vector<string>& classes)
//{
//    // Couleurs pour différentes classes (optionnel)
//    vector<Scalar> colors = {
//        Scalar(255, 0, 0),   // Rouge
//        Scalar(0, 255, 0),   // Vert
//        Scalar(0, 0, 255),   // Bleu
//        Scalar(255, 255, 0), // Cyan
//        Scalar(255, 0, 255), // Magenta
//        Scalar(0, 255, 255)  // Jaune
//    };
//    
//    for (size_t i = 0; i < boxes.size(); i++)
//    {
//        // 1) Afficher la boîte englobante entourant l'objet détecté
//        Scalar color = colors[classIds[i] % colors.size()]; // Couleur basée sur la classe
//        rectangle(frame, boxes[i], color, 3); // Épaisseur 3 pour bien voir
//        
//        // 2) Afficher la classe d'objet et la précision de prédiction
//        // Formater le texte : "NomClasse: XX.X%"
//        ostringstream oss;
//        oss << fixed << setprecision(1) << (confidences[i] * 100.0f) << "%";
//        string label = classes[classIds[i]] + ": " + oss.str();
//        
//        // Calculer la position et la taille du texte
//        int baseLine;
//        Size labelSize = getTextSize(label, FONT_HERSHEY_SIMPLEX, 0.7, 2, &baseLine);
//        
//        // Position du texte (au-dessus de la boîte)
//        int textX = max(0, boxes[i].x);
//        int textY = max(labelSize.height + 10, boxes[i].y - 10);
//        
//        // Dessiner le fond du texte pour une meilleure lisibilité
//        rectangle(frame, 
//                  Point(textX, textY - labelSize.height - 5),
//                  Point(textX + labelSize.width + 5, textY + 5), 
//                  color, FILLED);
//        
//        // Dessiner le texte en blanc pour contraster avec le fond coloré
//        putText(frame, label, Point(textX + 2, textY - 2), 
//                FONT_HERSHEY_SIMPLEX, 0.7, Scalar(255, 255, 255), 2);
//        
//        // Optionnel : Afficher des informations supplémentaires dans la console
//        ostringstream consoleOss;
//        consoleOss << fixed << setprecision(1) << (confidences[i] * 100.0f) << "%";
//        cout << "Détection " << i + 1 << ": " << classes[classIds[i]] 
//             << " - Confiance: " << consoleOss.str()
//             << " - Position: (" << boxes[i].x << ", " << boxes[i].y 
//             << ", " << boxes[i].width << ", " << boxes[i].height << ")" << endl;
//    }
//}
//
//// Fonction de post-traitement des prédictions YOLO
//void postProcessing(Mat& frame, const vector<Mat>& outputs, const vector<string>& classes)
//{
//    // Vecteurs pour stocker les résultats de détection
//    vector<int> classIds;        // Indices des classes détectées
//    vector<float> confidences;   // Scores de confiance
//    vector<Rect> boxes;         // Boîtes englobantes
//    
//    // Paramètres
//    float confThreshold = 0.35f; // Seuil de confiance minimum
//    float nmsThreshold = 0.5f;   // Seuil pour la suppression non-maximale
//    
//    // Dimensions de l'image originale
//    int frameWidth = frame.cols;
//    int frameHeight = frame.rows;
//    
//    // 1) Parcourir les blobs de sortie du modèle
//    // YOLO-tiny a 2 sorties : [2028, 85] et [507, 85]
//    for (size_t i = 0; i < outputs.size(); i++)
//    {
//        cout << "Traitement de la sortie " << i << " de taille : " << outputs[i].size << endl;
//        
//        // Accéder aux données du blob de sortie
//        float* data = (float*)outputs[i].data;
//        
//        // 2) Pour chaque ligne du blob de sortie
//        for (int j = 0; j < outputs[i].rows; j++)
//        {
//            // Récupérer les scores pour les différentes classes (colonnes 5 à 84)
//            Mat scores = outputs[i].row(j).colRange(5, outputs[i].cols);
//            Point classIdPoint;
//            double confidence;
//            
//            // a. et b. Déterminer le score le plus élevé et sa position
//            minMaxLoc(scores, 0, &confidence, 0, &classIdPoint);
//            
//            // c. Si ce score est supérieur à 0.35
//            if (confidence > confThreshold)
//            {
//                // Récupérer les coordonnées de la boîte englobante
//                // Les 4 premiers éléments : center_x, center_y, width, height
//                int centerX = (int)(data[j * outputs[i].cols + 0] * frameWidth);
//                int centerY = (int)(data[j * outputs[i].cols + 1] * frameHeight);
//                int width = (int)(data[j * outputs[i].cols + 2] * frameWidth);
//                int height = (int)(data[j * outputs[i].cols + 3] * frameHeight);
//                
//                // Convertir du centre vers le coin supérieur gauche
//                int left = centerX - width / 2;
//                int top = centerY - height / 2;
//                
//                // Stocker les résultats
//                classIds.push_back(classIdPoint.x);
//                confidences.push_back((float)confidence);
//                boxes.push_back(Rect(left, top, width, height));
//            }
//        }
//    }
//    
//    // 3) Appeler NMSBoxes pour filtrer les boîtes qui se chevauchent
//    vector<int> indices;
//    NMSBoxes(boxes, confidences, confThreshold, nmsThreshold, indices);
//    
//    cout << "Nombre de détections avant NMS : " << boxes.size() << endl;
//    cout << "Nombre de détections après NMS : " << indices.size() << endl;
//    
//    // 4) Préparer les résultats finaux après filtrage NMS
//    vector<Rect> finalBoxes;
//    vector<float> finalConfidences;
//    vector<int> finalClassIds;
//    
//    for (size_t i = 0; i < indices.size(); i++)
//    {
//        int idx = indices[i];
//        finalBoxes.push_back(boxes[idx]);
//        finalConfidences.push_back(confidences[idx]);
//        finalClassIds.push_back(classIds[idx]);
//    }
//    
//    // Dessiner les boîtes englobantes finales avec la fonction drawPredictions
//    drawPredictions(frame, finalBoxes, finalConfidences, finalClassIds, classes);
//}
//
//int main()
//{
//    // Partie 1 : Chargement du modèle pré-entrainé YOLOv4-tiny
//    
//    // 1) Déclarer le modèle avec la classe Net et charger YOLOv4-tiny
//    string modelConfiguration = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/yolo/yolov4-tiny.cfg";
//    string modelWeights = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/yolo/yolov4-tiny.weights";
//    
//    Net net = readNet(modelWeights, modelConfiguration);
//    
//    if (net.empty())
//    {
//        cout << "Erreur : Impossible de charger le modèle YOLO" << endl;
//        return -1;
//    }
//    
//    cout << "Modèle YOLOv4-tiny chargé avec succès" << endl;
//    
//    // 2) Ouvrir et lire le fichier classes_names_yolo.txt contenant les noms des classes
//    string classesFile = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/yolo/classes_names_yolo.txt";
//    vector<string> classes;
//    
//    ifstream ifs(classesFile);
//    if (!ifs.is_open())
//    {
//        cout << "Erreur : Impossible d'ouvrir le fichier des classes" << endl;
//        return -1;
//    }
//    
//    string line;
//    while (getline(ifs, line))
//    {
//        classes.push_back(line);
//    }
//    ifs.close();
//    
//    cout << "Fichier des classes chargé avec succès" << endl;
//    cout << "Nombre de classes : " << classes.size() << endl;
//    
//    // Afficher quelques noms de classes pour vérification
//    cout << "Premières classes détectables :" << endl;
//    for (int i = 0; i < min(10, (int)classes.size()); i++)
//    {
//        cout << i << ": " << classes[i] << endl;
//    }
//    
//    // Partie 2 : Traitement de la vidéo et prétraitement des blobs
//    
//    // 1) Ouvrir la vidéo et capturer les images
//    //VideoCapture cap("C:/Users/abdal/source/repos/TP1_exo1/x64/Release/yolo/vidTuto5.wmv"); // Utiliser la webcam (0) ou remplacer par le chemin d'une vidéo
//    VideoCapture cap(0); // Utiliser la webcam (0) ou remplacer par le chemin d'une vidéo
//
//    if (!cap.isOpened())
//    {
//        cout << "Erreur : Impossible d'ouvrir la vidéo/webcam" << endl;
//        return -1;
//    }
//    
//    cout << "Vidéo ouverte avec succès" << endl;
//    
//    // Obtenir les noms des couches de sortie pour la fonction forward
//    vector<string> outputLayers = net.getUnconnectedOutLayersNames();
//    
//    Mat frame, blob;
//    
//    while (true)
//    {
//        // Capturer une image
//        cap >> frame;
//        
//        if (frame.empty())
//        {
//            cout << "Fin de la vidéo ou erreur de capture" << endl;
//            break;
//        }
//        
//        // 2) Appeler la fonction blobFromImage avec taille 416x416
//        // Facteur d'échelle = 1, swapRB = true (interchange rouge et bleu)
//        blobFromImage(frame, blob, 1.0, Size(416, 416), Scalar(0, 0, 0), true, false);
//        
//        // 3) Appeler la fonction setInput du modèle
//        // Facteur d'échelle = 0.00392, moyenne = 0
//        net.setInput(blob, "", 0.00392, Scalar(0, 0, 0));
//        
//        // 5) Appeler la fonction forward pour calculer les prédictions
//        vector<Mat> outputs;
//        net.forward(outputs, outputLayers);
//        
//        // 5) Appeler la fonction postProcessing après forward
//        postProcessing(frame, outputs, classes);
//        
//        // Afficher l'image avec les détections
//        imshow("YOLO Object Detection", frame);
//        
//        // Sortir avec la touche 'q'
//        char key = waitKey(1) & 0xFF;
//        if (key == 'q' || key == 27) // 'q' ou Echap
//            break;
//    }
//    
//    // Libérer les ressources
//    cap.release();
//    destroyAllWindows();
//    
//    return 0;
//}