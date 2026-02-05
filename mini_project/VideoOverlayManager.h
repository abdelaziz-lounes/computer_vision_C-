#pragma once
#include "ReferenceDatabase.h"
#include "MultiObjectDetector.h"

// Classe de gestion des incrustations vidéo
class VideoOverlayManager {
private:
    ReferenceDatabase* database;

    // Paramètres
    bool enableBlending;
    double alphaBlend;
    bool useDepthOrdering;

public:
    VideoOverlayManager(ReferenceDatabase* db)
        : database(db), enableBlending(true),
        alphaBlend(1.0), useDepthOrdering(false) {
    }

    // Configurer les paramètres
    void setBlending(bool enable, double alpha = 0.8) {
        enableBlending = enable;
        alphaBlend = alpha;
    }

    void setDepthOrdering(bool enable) {
        useDepthOrdering = enable;
    }

    // Incruster une vidéo sur un objet détecté
    void overlayVideo(Mat& frame, const DetectionResult& detection) {
        // Récupérer la vidéo associée
        VideoOverlay* video = database->getVideo(detection.objectId);
        if (!video) return;

        // Mettre à jour la vidéo
        if (!video->update()) return;

        Mat videoFrame = video->currentFrame;
        if (videoFrame.empty()) return;

        // Points source (coins de la vidéo)
        vector<Point2f> srcPoints = {
            Point2f(0, 0),
            Point2f((float)videoFrame.cols, 0),
            Point2f((float)videoFrame.cols, (float)videoFrame.rows),
            Point2f(0, (float)videoFrame.rows)
        };

        // Points destination (coins détectés)
        vector<Point2f> dstPoints = detection.corners;

        // Calculer l'homographie vidéo -> scène
        Mat H = getPerspectiveTransform(srcPoints, dstPoints);

        // Appliquer la transformation
        Mat warped;
        warpPerspective(videoFrame, warped, H, frame.size());

        // Créer un masque pour l'incrustation
        Mat mask = createMask(detection.corners, frame.size());

        if (enableBlending) {
            // Incrustation avec blending
            Mat blended;
            addWeighted(frame, 1.0 - alphaBlend, warped, alphaBlend, 0, blended);
            blended.copyTo(frame, mask);
        }
        else {
            // Incrustation directe
            warped.copyTo(frame, mask);
        }
    }

    // Créer un masque pour l'incrustation
    Mat createMask(const vector<Point2f>& corners, const Size& frameSize) {
        Mat mask = Mat::zeros(frameSize, CV_8UC1);

        // Convertir les coins en points entiers
        vector<Point> intCorners;
        for (const auto& pt : corners) {
            intCorners.push_back(Point((int)pt.x, (int)pt.y));
        }

        // Remplir le polygone
        fillConvexPoly(mask, intCorners, Scalar(255));

        return mask;
    }

    // Incruster toutes les vidéos détectées
    void overlayAllVideos(Mat& frame, vector<DetectionResult>& detections) {
        if (useDepthOrdering) {
            // Trier par profondeur (plus loin d'abord)
            sortByDepth(detections);
        }

        // Incruster chaque vidéo
        for (const auto& detection : detections) {
            overlayVideo(frame, detection);
        }
    }

    // Trier les détections par profondeur (estimation simplifiée)
    void sortByDepth(vector<DetectionResult>& detections) {
        // Estimation basée sur l'aire: plus petite aire = plus loin
        sort(detections.begin(), detections.end(),
            [](const DetectionResult& a, const DetectionResult& b) {
                double areaA = contourArea(a.corners);
                double areaB = contourArea(b.corners);
                return areaA > areaB;  // Plus grand (plus proche) d'abord
            });
    }

    // Contrôles vidéo
    void pauseAll() {
        for (int i = 0; i < database->getObjectCount(); i++) {
            VideoOverlay* video = database->getVideo(i);
            if (video) video->pause();
        }
    }

    void resumeAll() {
        for (int i = 0; i < database->getObjectCount(); i++) {
            VideoOverlay* video = database->getVideo(i);
            if (video) video->resume();
        }
    }

    void restartAll() {
        for (int i = 0; i < database->getObjectCount(); i++) {
            VideoOverlay* video = database->getVideo(i);
            if (video) video->restart();
        }
    }
};
