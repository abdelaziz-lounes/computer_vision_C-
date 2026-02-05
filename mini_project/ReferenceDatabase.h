#pragma once
#include <opencv2/opencv.hpp>
#include <opencv2/features2d.hpp>
#include <map>
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

using namespace cv;
using namespace std;

// Structure pour un objet de référence
struct ReferenceObject {
    // Identification
    int id;
    string name;
    string imagePath;

    // Image et features
    Mat image;
    vector<KeyPoint> keypoints;
    Mat descriptors;
    vector<Point2f> corners;
    Size imageSize;

    // Tracking
    vector<Point2f> trackedPoints;
    Mat lastHomography;
    bool isCurrentlyTracked;
    int consecutiveDetections;
    int lostFrameCount;

    // Vidéo de recalage
    string videoPath;

    // Statistiques
    int totalDetections;
    double avgMatchQuality;

    // Constructeur
    ReferenceObject()
        : id(-1), isCurrentlyTracked(false),
        consecutiveDetections(0), lostFrameCount(0),
        totalDetections(0), avgMatchQuality(0.0) {

        // Initialiser les coins par défaut (sera mis à jour)
        corners = {
            Point2f(0, 0),
            Point2f(0, 0),
            Point2f(0, 0),
            Point2f(0, 0)
        };
    }
};

// Structure pour vidéo de recalage
struct VideoOverlay {
    VideoCapture capture;
    Mat currentFrame;
    int frameIndex;
    int totalFrames;
    bool isLooping;
    bool isPlaying;
    string path;

    VideoOverlay()
        : frameIndex(0), totalFrames(0),
        isLooping(true), isPlaying(true) {
    }

    bool load(const string& videoPath) {
        path = videoPath;
        capture.open(videoPath);

        if (!capture.isOpened()) {
            cerr << "Erreur: Impossible d'ouvrir " << videoPath << endl;
            return false;
        }

        totalFrames = (int)capture.get(CAP_PROP_FRAME_COUNT);
        cout << "? Vidéo chargée: " << videoPath
            << " (" << totalFrames << " frames)" << endl;
        return true;
    }

    bool update() {
        if (!isPlaying || !capture.isOpened()) return false;

        capture >> currentFrame;

        if (currentFrame.empty()) {
            if (isLooping) {
                // Redémarrer la vidéo
                capture.set(CAP_PROP_POS_FRAMES, 0);
                capture >> currentFrame;
                frameIndex = 0;
            }
            else {
                isPlaying = false;
                return false;
            }
        }

        frameIndex++;
        return !currentFrame.empty();
    }

    void restart() {
        capture.set(CAP_PROP_POS_FRAMES, 0);
        frameIndex = 0;
        isPlaying = true;
    }

    void pause() { isPlaying = false; }
    void resume() { isPlaying = true; }
};

// Classe principale de gestion de la base de données
class ReferenceDatabase {
private:
    vector<ReferenceObject> objects;
    map<int, VideoOverlay> videos;
    Ptr<Feature2D> detector;
    Ptr<DescriptorMatcher> matcher;
    string basePath;
    string imagesFolder;
    string videosFolder;

    // Paramètres
    int minKeypoints;

public:
    // Constructeur
    ReferenceDatabase(const string& path = "reference_images/")
        : basePath(path), minKeypoints(100) {
        
        // Configurer les chemins des sous-dossiers (avec espaces)
        imagesFolder = basePath + "reference images/";
        videosFolder = basePath + "overlay videos/";
        
        // Créer le détecteur AKAZE (par défaut)
        detector = AKAZE::create();
        matcher = DescriptorMatcher::create("BruteForce-Hamming");
        
        cout << "? Chemin des images: " << imagesFolder << endl;
        cout << "? Chemin des vidéos: " << videosFolder << endl;
    }

    // Changer de détecteur
    void setDetector(const string& detectorType) {
        if (detectorType == "AKAZE") {
            detector = AKAZE::create();
            matcher = DescriptorMatcher::create("BruteForce-Hamming");
        }
        else if (detectorType == "ORB") {
            detector = ORB::create(2000);
            matcher = DescriptorMatcher::create("BruteForce-Hamming");
        }
        else if (detectorType == "SIFT") {
            detector = SIFT::create();
            matcher = DescriptorMatcher::create("BruteForce");
        }
        else if (detectorType == "BRISK") {
            detector = BRISK::create();
            matcher = DescriptorMatcher::create("BruteForce-Hamming");
        }
        cout << "? Détecteur changé: " << detectorType << endl;
    }

    // Charger une image de référence
    bool loadReference(int id, const string& imageName, const string& videoName = "") {
        ReferenceObject obj;
        obj.id = id;
        obj.name = imageName;
        obj.imagePath = imagesFolder + imageName;

        // Charger l'image
        obj.image = imread(obj.imagePath);
        if (obj.image.empty()) {
            cerr << "? Erreur: Impossible de charger " << obj.imagePath << endl;
            return false;
        }

        obj.imageSize = obj.image.size();

        // Initialiser les coins
        obj.corners = {
            Point2f(0, 0),
            Point2f((float)obj.imageSize.width, 0),
            Point2f((float)obj.imageSize.width, (float)obj.imageSize.height),
            Point2f(0, (float)obj.imageSize.height)
        };

        // Extraire les features
        detector->detectAndCompute(obj.image, Mat(), obj.keypoints, obj.descriptors);

        if (obj.keypoints.size() < minKeypoints) {
            cerr << "? Avertissement: Peu de keypoints (" << obj.keypoints.size()
                << ") pour " << imageName << endl;
        }

        // Ajouter à la base
        objects.push_back(obj);

        cout << "? Image chargée [ID=" << id << "]: " << imageName
            << " (" << obj.keypoints.size() << " keypoints)" << endl;

        // Charger la vidéo associée si fournie
        if (!videoName.empty()) {
            VideoOverlay video;
            string videoPath = videosFolder + videoName;
            if (video.load(videoPath)) {
                videos[id] = video;
            }
        }

        return true;
    }

    // Charger plusieurs références depuis un fichier de configuration
    bool loadFromConfig(const string& configFile) {
        string configPath = basePath + configFile;
        ifstream file(configPath);
        
        if (!file.is_open()) {
            cerr << "? Erreur: Impossible d'ouvrir " << configPath << endl;
            return false;
        }

        string line;
        int count = 0;

        while (getline(file, line)) {
            // Format: id,imageName,videoName
            if (line.empty() || line[0] == '#') continue;

            stringstream ss(line);
            string idStr, imageName, videoName;

            getline(ss, idStr, ',');
            getline(ss, imageName, ',');
            getline(ss, videoName, ',');
            
            // Trim whitespace
            idStr.erase(0, idStr.find_first_not_of(" \t\r\n"));
            idStr.erase(idStr.find_last_not_of(" \t\r\n") + 1);
            imageName.erase(0, imageName.find_first_not_of(" \t\r\n"));
            imageName.erase(imageName.find_last_not_of(" \t\r\n") + 1);
            videoName.erase(0, videoName.find_first_not_of(" \t\r\n"));
            videoName.erase(videoName.find_last_not_of(" \t\r\n") + 1);

            int id = stoi(idStr);

            if (loadReference(id, imageName, videoName)) {
                count++;
            }
        }

        file.close();

        cout << "\n? " << count << " objets chargés depuis " << configFile << endl;
        return count > 0;
    }

    // Accesseurs
    vector<ReferenceObject>& getObjects() { return objects; }
    const vector<ReferenceObject>& getObjects() const { return objects; }

    ReferenceObject* getObjectById(int id) {
        for (auto& obj : objects) {
            if (obj.id == id) return &obj;
        }
        return nullptr;
    }

    VideoOverlay* getVideo(int id) {
        if (videos.find(id) != videos.end()) {
            return &videos[id];
        }
        return nullptr;
    }

    Ptr<Feature2D> getDetector() { return detector; }
    Ptr<DescriptorMatcher> getMatcher() { return matcher; }

    int getObjectCount() const { return (int)objects.size(); }

    // Afficher les statistiques
    void printStatistics() {
        cout << "\n========== STATISTIQUES BASE DE DONNÉES ==========\n";
        cout << "Nombre d'objets: " << objects.size() << endl;
        cout << "Vidéos associées: " << videos.size() << endl;

        for (const auto& obj : objects) {
            cout << "\n[ID=" << obj.id << "] " << obj.name << endl;
            cout << "  • Keypoints: " << obj.keypoints.size() << endl;
            cout << "  • Dimensions: " << obj.imageSize << endl;
            cout << "  • Détections: " << obj.totalDetections << endl;
            cout << "  • Qualité moyenne: " << (obj.avgMatchQuality * 100) << "%" << endl;
        }
        cout << "==================================================\n\n";
    }
};
