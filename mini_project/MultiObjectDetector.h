#pragma once
#include "ReferenceDatabase.h"
#include <opencv2/video/tracking.hpp>
#include <chrono>

using namespace std::chrono;

// Résultat de détection pour un objet
struct DetectionResult {
    int objectId;
    vector<Point2f> corners;
    Mat homography;
    int matchCount;
    double matchQuality;
    bool isValid;

    DetectionResult() : objectId(-1), matchCount(0), matchQuality(0.0), isValid(false) {}
};

// Classe de détection multi-objets
class MultiObjectDetector {
private:
    ReferenceDatabase* database;

    // Paramètres de détection
    int minMatches;
    float loweRatio;
    int ransacThreshold;

    // Paramètres de tracking
    bool useOpticalFlow;
    int fullDetectionInterval;
    int frameCounter;
    int maxLostFrames;

    // Tracking optique
    Mat previousGray;

    // Statistiques
    double lastDetectionTime;
    double lastTrackingTime;

public:
    MultiObjectDetector(ReferenceDatabase* db)
        : database(db), minMatches(15), loweRatio(0.7f),
        ransacThreshold(3), useOpticalFlow(true),
        fullDetectionInterval(5), frameCounter(0),
        maxLostFrames(10), lastDetectionTime(0.0),
        lastTrackingTime(0.0) {
    }

    // Configurer les paramètres
    void setMinMatches(int m) { minMatches = m; }
    void setLoweRatio(float r) { loweRatio = r; }
    void setUseOpticalFlow(bool use) { useOpticalFlow = use; }
    void setFullDetectionInterval(int interval) { fullDetectionInterval = interval; }

    // Détection complète d'un objet
    DetectionResult detectObject(const Mat& frame, ReferenceObject& obj) {
        DetectionResult result;
        result.objectId = obj.id;

        // Extraire features de la frame
        vector<KeyPoint> frameKeypoints;
        Mat frameDescriptors;
        database->getDetector()->detectAndCompute(frame, Mat(),
            frameKeypoints, frameDescriptors);

        if (frameDescriptors.empty()) {
            return result;
        }

        // Appariement KNN (K=2 pour Lowe's ratio test)
        vector<vector<DMatch>> knnMatches;
        database->getMatcher()->knnMatch(obj.descriptors, frameDescriptors,
            knnMatches, 2);

        // Filtrage avec Lowe's ratio test
        vector<DMatch> goodMatches;
        for (const auto& match : knnMatches) {
            if (match.size() >= 2) {
                if (match[0].distance < loweRatio * match[1].distance) {
                    goodMatches.push_back(match[0]);
                }
            }
        }

        result.matchCount = (int)goodMatches.size();

        // Vérifier le nombre minimum de matches
        if (goodMatches.size() < minMatches) {
            return result;
        }

        // Extraire les points correspondants
        vector<Point2f> objPoints, scenePoints;
        for (const auto& match : goodMatches) {
            objPoints.push_back(obj.keypoints[match.queryIdx].pt);
            scenePoints.push_back(frameKeypoints[match.trainIdx].pt);
        }

        // Calculer l'homographie avec RANSAC
        vector<uchar> inliersMask;
        Mat H = findHomography(objPoints, scenePoints, RANSAC,
            ransacThreshold, inliersMask);

        if (H.empty()) {
            return result;
        }

        // Compter les inliers
        int inlierCount = countNonZero(inliersMask);
        result.matchQuality = (double)inlierCount / goodMatches.size();

        // Validation géométrique
        if (!validateHomography(H, frame.size())) {
            return result;
        }

        // Transformer les coins
        vector<Point2f> transformedCorners;
        perspectiveTransform(obj.corners, transformedCorners, H);

        // Validation des coins
        if (!validateCorners(transformedCorners, frame.size())) {
            return result;
        }

        // Succès !
        result.isValid = true;
        result.corners = transformedCorners;
        result.homography = H.clone();

        return result;
    }

    // Tracking par flot optique (plus rapide)
    bool trackObject(const Mat& frame, ReferenceObject& obj) {
        if (obj.trackedPoints.empty() || previousGray.empty()) {
            return false;
        }

        Mat gray;
        cvtColor(frame, gray, COLOR_BGR2GRAY);

        vector<Point2f> newPoints;
        vector<uchar> status;
        vector<float> err;

        // Calcul du flot optique
        calcOpticalFlowPyrLK(previousGray, gray, obj.trackedPoints,
            newPoints, status, err,
            Size(21, 21), 3);

        // Filtrer les points perdus
        vector<Point2f> goodPoints;
        for (size_t i = 0; i < status.size(); i++) {
            if (status[i]) {
                goodPoints.push_back(newPoints[i]);
            }
        }

        // Si trop de points perdus, échec
        if (goodPoints.size() < 4) {
            return false;
        }

        // Mettre à jour
        obj.trackedPoints = goodPoints;
        previousGray = gray.clone();

        return true;
    }

    // Processus hybride: détection + tracking
    vector<DetectionResult> processFrame(const Mat& frame) {
        auto startTime = high_resolution_clock::now();

        vector<DetectionResult> results;
        frameCounter++;

        // Préparer la frame en niveaux de gris pour le tracking
        Mat gray;
        cvtColor(frame, gray, COLOR_BGR2GRAY);

        // Décider: détection complète ou tracking
        bool doFullDetection = (frameCounter % fullDetectionInterval == 0);

        for (auto& obj : database->getObjects()) {
            DetectionResult result;

            if (doFullDetection || !obj.isCurrentlyTracked) {
                // Détection complète
                result = detectObject(frame, obj);

                if (result.isValid) {
                    // Mise à jour de l'objet
                    obj.isCurrentlyTracked = true;
                    obj.consecutiveDetections++;
                    obj.lostFrameCount = 0;
                    obj.trackedPoints = result.corners;
                    obj.lastHomography = result.homography.clone();
                    obj.totalDetections++;

                    results.push_back(result);
                }
                else {
                    obj.isCurrentlyTracked = false;
                    obj.consecutiveDetections = 0;
                    obj.lostFrameCount++;
                }
            }
            else {
                // Tracking optique
                if (useOpticalFlow && trackObject(frame, obj)) {
                    result.objectId = obj.id;
                    result.isValid = true;
                    result.corners = obj.trackedPoints;
                    result.homography = obj.lastHomography.clone();

                    obj.lostFrameCount = 0;
                    results.push_back(result);
                }
                else {
                    // Tracking échoué
                    obj.lostFrameCount++;

                    // Si perdu trop longtemps, réinitialiser
                    if (obj.lostFrameCount > maxLostFrames) {
                        obj.isCurrentlyTracked = false;
                        obj.consecutiveDetections = 0;
                    }
                }
            }
        }

        // Sauvegarder la frame pour le prochain tracking
        previousGray = gray.clone();

        auto endTime = high_resolution_clock::now();
        auto duration = duration_cast<milliseconds>(endTime - startTime);

        if (doFullDetection) {
            lastDetectionTime = duration.count();
        }
        else {
            lastTrackingTime = duration.count();
        }

        return results;
    }

    // Validation de l'homographie
    bool validateHomography(const Mat& H, const Size& frameSize) {
        if (H.empty() || H.rows != 3 || H.cols != 3) {
            return false;
        }

        // Vérifier le déterminant
        double det = determinant(H);
        if (abs(det) < 1e-6) {
            return false;
        }

        // Vérifier que la matrice n'est pas trop distordue
        double n1 = sqrt(H.at<double>(0, 0) * H.at<double>(0, 0) +
            H.at<double>(1, 0) * H.at<double>(1, 0));
        double n2 = sqrt(H.at<double>(0, 1) * H.at<double>(0, 1) +
            H.at<double>(1, 1) * H.at<double>(1, 1));

        if (n1 > 4 || n2 > 4 || n1 < 0.1 || n2 < 0.1) {
            return false;
        }

        return true;
    }

    // Validation des coins transformés
    bool validateCorners(const vector<Point2f>& corners, const Size& frameSize) {
        if (corners.size() != 4) {
            return false;
        }

        // Vérifier que tous les coins sont dans l'image
        for (const auto& pt : corners) {
            if (pt.x < 0 || pt.x >= frameSize.width ||
                pt.y < 0 || pt.y >= frameSize.height) {
                return false;
            }
        }

        // Vérifier que le quadrilatère est convexe
        if (!isContourConvex(corners)) {
            return false;
        }

        // Vérifier l'aire minimale
        double area = contourArea(corners);
        if (area < 100) {  // Aire minimale en pixels²
            return false;
        }

        return true;
    }

    // Résoudre les chevauchements
    vector<DetectionResult> resolveOverlaps(vector<DetectionResult>& detections) {
        vector<DetectionResult> resolved;
        vector<bool> used(detections.size(), false);

        for (size_t i = 0; i < detections.size(); i++) {
            if (used[i]) continue;

            bool hasOverlap = false;

            for (size_t j = i + 1; j < detections.size(); j++) {
                if (used[j]) continue;

                // Calculer l'IoU (Intersection over Union)
                double iou = computeIoU(detections[i].corners,
                    detections[j].corners);

                if (iou > 0.3) {  // Seuil de chevauchement
                    hasOverlap = true;

                    // Garder celui avec la meilleure qualité
                    if (detections[i].matchQuality > detections[j].matchQuality) {
                        used[j] = true;
                    }
                    else {
                        used[i] = true;
                        break;
                    }
                }
            }

            if (!used[i]) {
                resolved.push_back(detections[i]);
            }
        }

        return resolved;
    }

    // Calculer l'Intersection over Union
    double computeIoU(const vector<Point2f>& corners1,
        const vector<Point2f>& corners2) {
        // Simplification: utiliser les rectangles englobants
        Rect rect1 = boundingRect(corners1);
        Rect rect2 = boundingRect(corners2);

        Rect intersection = rect1 & rect2;
        Rect unionRect = rect1 | rect2;

        if (unionRect.area() == 0) return 0.0;

        return (double)intersection.area() / unionRect.area();
    }

    // Accesseurs
    double getLastDetectionTime() const { return lastDetectionTime; }
    double getLastTrackingTime() const { return lastTrackingTime; }
    int getFrameCounter() const { return frameCounter; }
};
