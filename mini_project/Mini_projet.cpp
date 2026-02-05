/*
 * Mini-Projet: Application de Réalité Augmentée Multi-Objets
 * 
 * Cette application implémente:
 * 1. Module 1: Base de données d'images de référence
 * 2. Module 2: Détection et tracking multi-objets
 * 3. Module 3: Incrustation vidéo
 * 4. Module 4: Monitoring de performance
 * 
 * Auteur: Abdelaziz LOUNES
 * Date: 2025
 */

#define _CRT_SECURE_NO_WARNINGS

#include <opencv2/opencv.hpp>
#include <opencv2/features2d.hpp>
#include <opencv2/video/tracking.hpp>
#include <iostream>
#include <vector>
#include <string>

#include "ReferenceDatabase.h"
#include "MultiObjectDetector.h"
#include "VideoOverlayManager.h"
#include "PerformanceMonitor.h"

using namespace cv;
using namespace std;

// Configuration par défaut
const string REFERENCE_PATH = "C:/Users/abdal/source/repos/TP1_exo1/x64/Release/cars_dataset/";
const string CONFIG_FILE = "objects.txt";
const int CAMERA_ID = 0;

// Fonction pour afficher l'aide
void displayHelp() {
    cout << "\n========================================" << endl;
    cout << "  Application de Réalité Augmentée" << endl;
    cout << "========================================" << endl;
    cout << "\nCommandes:" << endl;
    cout << "  ESC    - Quitter" << endl;
    cout << "  SPACE  - Pause/Resume vidéos" << endl;
    cout << "  r      - Redémarrer les vidéos" << endl;
    cout << "  d      - Toggle mode détaillé" << endl;
    cout << "  g      - Toggle graphique FPS" << endl;
    cout << "  b      - Toggle blending" << endl;
    cout << "  s      - Sauvegarder rapport" << endl;
    cout << "  h      - Afficher cette aide" << endl;
    cout << "========================================\n" << endl;
}

// Fonction pour créer un fichier de configuration exemple
void createExampleConfig() {
    ofstream configFile(REFERENCE_PATH + CONFIG_FILE);
    if (!configFile.is_open()) {
        cerr << "Impossible de créer le fichier de configuration" << endl;
        return;
    }

    configFile << "# Format: id,imageName,videoName" << endl;
    configFile << "# Exemple:" << endl;
    configFile << "# 0,object1.jpg,video1.mp4" << endl;
    configFile << "# 1,object2.jpg,video2.mp4" << endl;
    
    configFile.close();
    cout << "✓ Fichier de configuration créé: " << REFERENCE_PATH + CONFIG_FILE << endl;
}

// Fonction pour dessiner les détections
void drawDetections(Mat& frame, const vector<DetectionResult>& detections, 
                    ReferenceDatabase& database) {
    // Couleurs pour les différents objets
    vector<Scalar> colors = {
        Scalar(0, 255, 0),    // Vert
        Scalar(255, 0, 0),    // Bleu
        Scalar(0, 0, 255),    // Rouge
        Scalar(255, 255, 0),  // Cyan
        Scalar(255, 0, 255),  // Magenta
        Scalar(0, 255, 255)   // Jaune
    };

    for (const auto& result : detections) {
        Scalar color = colors[result.objectId % colors.size()];

        // Dessiner le contour
        for (int i = 0; i < 4; i++) {
            line(frame, result.corners[i],
                result.corners[(i + 1) % 4],
                color, 3);
        }

        // Récupérer les informations de l'objet
        ReferenceObject* obj = database.getObjectById(result.objectId);
        if (obj) {
            // Afficher l'ID et le nom
            string label = "ID:" + to_string(result.objectId) + " " + obj->name;
            
            // Fond pour le texte
            int baseline = 0;
            Size textSize = getTextSize(label, FONT_HERSHEY_SIMPLEX, 0.6, 2, &baseline);
            Point textOrg = Point(result.corners[0].x, result.corners[0].y - 10);
            
            rectangle(frame, 
                     Point(textOrg.x, textOrg.y - textSize.height - 5),
                     Point(textOrg.x + textSize.width + 5, textOrg.y + 5),
                     color, FILLED);
            
            putText(frame, label, textOrg, 
                   FONT_HERSHEY_SIMPLEX, 0.6, Scalar(255, 255, 255), 2);
            
            // Afficher la qualité de détection
            char quality[32];
            sprintf(quality, "%.0f%%", result.matchQuality * 100);
            putText(frame, quality, 
                   Point(result.corners[0].x + 5, result.corners[0].y + 20),
                   FONT_HERSHEY_SIMPLEX, 0.5, color, 2);
        }
    }
}

int main() {
    displayHelp();

    // ========== MODULE 1: BASE DE DONNÉES ==========
    cout << "\n=== Initialisation de la base de données ===" << endl;
    ReferenceDatabase database(REFERENCE_PATH);
    
    // Charger les images de référence
    // Option 1: Depuis un fichier de configuration
    if (!database.loadFromConfig(CONFIG_FILE)) {
        cout << "\nAucune configuration trouvée." << endl;
        cout << "Création d'un fichier de configuration exemple..." << endl;
        createExampleConfig();
        
        cout << "\nVeuillez:" << endl;
        cout << "1. Placer vos images de référence dans le dossier: " << REFERENCE_PATH << endl;
        cout << "2. Placer vos vidéos dans le dossier: " << REFERENCE_PATH << endl;
        cout << "3. Éditer le fichier: " << REFERENCE_PATH + CONFIG_FILE << endl;
        cout << "4. Relancer le programme" << endl;
        
        // Pour la démonstration, charger manuellement si des images existent
        cout << "\nTentative de chargement manuel..." << endl;
        // Vous pouvez ajouter ici des appels manuels à loadReference()
        // database.loadReference(0, "image1.jpg", "video1.mp4");
    }

    // Afficher les statistiques de la base
    database.printStatistics();

    // Vérifier qu'on a au moins un objet
    if (database.getObjectCount() == 0) {
        cerr << "\n✗ Erreur: Aucun objet de référence chargé!" << endl;
        cerr << "Assurez-vous d'avoir des images dans " << REFERENCE_PATH << endl;
        return -1;
    }

    // ========== MODULE 2: DÉTECTEUR MULTI-OBJETS ==========
    cout << "\n=== Initialisation du détecteur ===" << endl;
    MultiObjectDetector detector(&database);
    detector.setMinMatches(15);
    detector.setLoweRatio(0.7f);
    detector.setUseOpticalFlow(true);
    detector.setFullDetectionInterval(5);
    cout << "✓ Détecteur configuré" << endl;

    // ========== MODULE 3: GESTIONNAIRE VIDÉO ==========
    cout << "\n=== Initialisation du gestionnaire vidéo ===" << endl;
    VideoOverlayManager overlayManager(&database);
    overlayManager.setBlending(true, 0.8);
    overlayManager.setDepthOrdering(true);
    cout << "✓ Gestionnaire vidéo configuré" << endl;

    // ========== MODULE 4: MONITEUR DE PERFORMANCE ==========
    cout << "\n=== Initialisation du moniteur de performance ===" << endl;
    PerformanceMonitor perfMonitor(30);
    cout << "✓ Moniteur de performance configuré" << endl;

    // ========== INITIALISATION DE LA CAMÉRA ==========
    cout << "\n=== Ouverture de la caméra ===" << endl;
    VideoCapture cap(CAMERA_ID);
    
    if (!cap.isOpened()) {
        cerr << "✗ Erreur: Impossible d'ouvrir la caméra " << CAMERA_ID << endl;
        return -1;
    }

    // Configurer la caméra
    cap.set(CAP_PROP_FRAME_WIDTH, 640);
    cap.set(CAP_PROP_FRAME_HEIGHT, 480);
    cout << "✓ Caméra ouverte: " 
         << cap.get(CAP_PROP_FRAME_WIDTH) << "x" 
         << cap.get(CAP_PROP_FRAME_HEIGHT) << endl;

    // ========== BOUCLE PRINCIPALE ==========
    cout << "\n=== Démarrage de l'application ===" << endl;
    cout << "Appuyez sur 'h' pour afficher l'aide" << endl;
    
    Mat frame;
    bool paused = false;
    bool detailedMode = true;
    bool showGraph = true;
    bool blendingEnabled = true;

    while (true) {
        perfMonitor.startFrame();

        // Capturer la frame
        cap >> frame;
        if (frame.empty()) {
            cerr << "✗ Erreur: Frame vide" << endl;
            break;
        }

        // ===== DÉTECTION =====
        perfMonitor.startSection();
        vector<DetectionResult> detections = detector.processFrame(frame);
        double detectionTime = perfMonitor.endSection();
        perfMonitor.recordDetectionTime(detectionTime);

        // Résoudre les chevauchements
        detections = detector.resolveOverlaps(detections);

        // Enregistrer les détections
        perfMonitor.recordDetections(detections);

        // ===== INCRUSTATION VIDÉO =====
        perfMonitor.startSection();
        if (!paused) {
            overlayManager.overlayAllVideos(frame, detections);
        }
        double overlayTime = perfMonitor.endSection();
        perfMonitor.recordOverlayTime(overlayTime);

        // ===== DESSINER LES DÉTECTIONS =====
        drawDetections(frame, detections, database);

        // ===== AFFICHAGE DES PERFORMANCES =====
        perfMonitor.displayOnFrame(frame, detailedMode);

        // ===== GRAPHIQUE FPS =====
        if (showGraph) {
            Rect graphRegion(frame.cols - 210, 10, 200, 100);
            perfMonitor.drawFPSGraph(frame, graphRegion);
        }

        perfMonitor.endFrame();

        // ===== AFFICHAGE =====
        imshow("Augmented Reality - Multi-Object Detection", frame);

        // ===== GESTION DES TOUCHES =====
        int key = waitKey(1) & 0xFF;

        if (key == 27) {  // ESC
            cout << "\nArrêt de l'application..." << endl;
            break;
        }
        else if (key == ' ') {  // SPACE
            paused = !paused;
            if (paused) {
                overlayManager.pauseAll();
                cout << "⏸ Pause" << endl;
            }
            else {
                overlayManager.resumeAll();
                cout << "▶ Resume" << endl;
            }
        }
        else if (key == 'r' || key == 'R') {
            overlayManager.restartAll();
            cout << "↻ Redémarrage des vidéos" << endl;
        }
        else if (key == 'd' || key == 'D') {
            detailedMode = !detailedMode;
            cout << "Mode détaillé: " << (detailedMode ? "ON" : "OFF") << endl;
        }
        else if (key == 'g' || key == 'G') {
            showGraph = !showGraph;
            cout << "Graphique FPS: " << (showGraph ? "ON" : "OFF") << endl;
        }
        else if (key == 'b' || key == 'B') {
            blendingEnabled = !blendingEnabled;
            overlayManager.setBlending(blendingEnabled, 0.8);
            cout << "Blending: " << (blendingEnabled ? "ON" : "OFF") << endl;
        }
        else if (key == 's' || key == 'S') {
            perfMonitor.generateReport("performance_report.txt");
        }
        else if (key == 'h' || key == 'H') {
            displayHelp();
        }
    }

    // ========== RAPPORT FINAL ==========
    cout << "\n=== Génération du rapport final ===" << endl;
    perfMonitor.generateReport("performance_report_final.txt");
    database.printStatistics();

    cout << "\n=== Application terminée ===" << endl;
    cout << "Merci d'avoir utilisé l'application de réalité augmentée!" << endl;

    return 0;
}
