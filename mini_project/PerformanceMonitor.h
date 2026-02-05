#pragma once

#define _CRT_SECURE_NO_WARNINGS

#include <opencv2/opencv.hpp>
#include <chrono>
#include <deque>
#include <numeric>
#include <fstream>

using namespace cv;
using namespace std;
using namespace std::chrono;

// Métriques de performance
struct PerformanceMetrics {
    // Temps (en millisecondes)
    double detectionTime;
    double trackingTime;
    double overlayTime;
    double totalFrameTime;
    double fps;

    // Détection
    int objectsDetected;
    int truePositives;
    int falsePositives;
    int falseNegatives;
    double precision;
    double recall;
    double f1Score;

    // Stabilité
    double jitterMean;
    double jitterStd;
    int trackingLosses;
    int totalFrames;

    // Mémoire
    size_t memoryUsage;

    PerformanceMetrics()
        : detectionTime(0), trackingTime(0), overlayTime(0),
        totalFrameTime(0), fps(0), objectsDetected(0),
        truePositives(0), falsePositives(0), falseNegatives(0),
        precision(0), recall(0), f1Score(0),
        jitterMean(0), jitterStd(0), trackingLosses(0),
        totalFrames(0), memoryUsage(0) {
    }
};

// Classe de monitoring
class PerformanceMonitor {
private:
    // Historique des temps
    deque<double> frameTimeHistory;
    deque<double> fpsHistory;
    int historySize;

    // Timing
    high_resolution_clock::time_point frameStartTime;
    high_resolution_clock::time_point sectionStartTime;

    // Métriques cumulées
    PerformanceMetrics metrics;
    PerformanceMetrics avgMetrics;

    // Jitter (stabilité du tracking)
    map<int, vector<Point2f>> previousCorners;
    map<int, deque<double>> jitterHistory;

    // Ground truth (pour évaluation)
    bool hasGroundTruth;
    map<int, bool> groundTruthPresence;

public:
    PerformanceMonitor(int histSize = 30)
        : historySize(histSize), hasGroundTruth(false) {
    }

    // === TIMING ===

    void startFrame() {
        frameStartTime = high_resolution_clock::now();
    }

    void endFrame() {
        auto endTime = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(endTime - frameStartTime);
        double frameTime = duration.count() / 1000.0;  // en ms

        metrics.totalFrameTime = frameTime;
        metrics.fps = (frameTime > 0) ? (1000.0 / frameTime) : 0;
        metrics.totalFrames++;

        // Historique
        frameTimeHistory.push_back(frameTime);
        fpsHistory.push_back(metrics.fps);

        if (frameTimeHistory.size() > historySize) {
            frameTimeHistory.pop_front();
            fpsHistory.pop_front();
        }

        // Calcul des moyennes
        updateAverages();
    }

    void startSection() {
        sectionStartTime = high_resolution_clock::now();
    }

    double endSection() {
        auto endTime = high_resolution_clock::now();
        auto duration = duration_cast<microseconds>(endTime - sectionStartTime);
        return duration.count() / 1000.0;  // en ms
    }

    void recordDetectionTime(double time) {
        metrics.detectionTime = time;
    }

    void recordTrackingTime(double time) {
        metrics.trackingTime = time;
    }

    void recordOverlayTime(double time) {
        metrics.overlayTime = time;
    }

    // === DÉTECTION ===

    void recordDetections(const vector<struct DetectionResult>& detections) {
        metrics.objectsDetected = (int)detections.size();

        // Calculer le jitter
        for (const auto& det : detections) {
            if (previousCorners.find(det.objectId) != previousCorners.end()) {
                double jitter = calculateJitter(det.corners,
                    previousCorners[det.objectId]);

                jitterHistory[det.objectId].push_back(jitter);
                if (jitterHistory[det.objectId].size() > historySize) {
                    jitterHistory[det.objectId].pop_front();
                }
            }

            previousCorners[det.objectId] = det.corners;
        }

        // Calculer le jitter moyen
        calculateAverageJitter();

        // Précision/Rappel (si ground truth disponible)
        if (hasGroundTruth) {
            calculatePrecisionRecall(detections);
        }
    }

    double calculateJitter(const vector<Point2f>& current,
        const vector<Point2f>& previous) {
        if (current.size() != previous.size()) return 0.0;

        double totalDist = 0.0;
        for (size_t i = 0; i < current.size(); i++) {
            Point2f diff = current[i] - previous[i];
            totalDist += sqrt(diff.x * diff.x + diff.y * diff.y);
        }

        return totalDist / current.size();
    }

    void calculateAverageJitter() {
        if (jitterHistory.empty()) {
            metrics.jitterMean = 0.0;
            metrics.jitterStd = 0.0;
            return;
        }

        vector<double> allJitters;
        for (const auto& pair : jitterHistory) {
            for (double j : pair.second) {
                allJitters.push_back(j);
            }
        }

        if (allJitters.empty()) {
            metrics.jitterMean = 0.0;
            metrics.jitterStd = 0.0;
            return;
        }

        // Moyenne
        metrics.jitterMean = accumulate(allJitters.begin(), allJitters.end(), 0.0)
            / allJitters.size();

        // Écart-type
        double variance = 0.0;
        for (double j : allJitters) {
            variance += (j - metrics.jitterMean) * (j - metrics.jitterMean);
        }
        metrics.jitterStd = sqrt(variance / allJitters.size());
    }

    // === GROUND TRUTH ===

    void setGroundTruth(const map<int, bool>& truth) {
        hasGroundTruth = true;
        groundTruthPresence = truth;
    }

    void calculatePrecisionRecall(const vector<struct DetectionResult>& detections) {
        metrics.truePositives = 0;
        metrics.falsePositives = 0;
        metrics.falseNegatives = 0;

        // TP et FP
        for (const auto& det : detections) {
            if (groundTruthPresence[det.objectId]) {
                metrics.truePositives++;
            }
            else {
                metrics.falsePositives++;
            }
        }

        // FN
        for (const auto& pair : groundTruthPresence) {
            if (pair.second) {
                bool detected = false;
                for (const auto& det : detections) {
                    if (det.objectId == pair.first) {
                        detected = true;
                        break;
                    }
                }
                if (!detected) {
                    metrics.falseNegatives++;
                }
            }
        }

        // Précision
        int totalDetections = metrics.truePositives + metrics.falsePositives;
        metrics.precision = (totalDetections > 0)
            ? (double)metrics.truePositives / totalDetections
            : 0.0;

        // Rappel
        int totalActual = metrics.truePositives + metrics.falseNegatives;
        metrics.recall = (totalActual > 0)
            ? (double)metrics.truePositives / totalActual
            : 0.0;

        // F1-Score
        if (metrics.precision + metrics.recall > 0) {
            metrics.f1Score = 2 * (metrics.precision * metrics.recall)
                / (metrics.precision + metrics.recall);
        }
        else {
            metrics.f1Score = 0.0;
        }
    }

    // === MOYENNES ===

    void updateAverages() {
        // FPS moyen
        if (!fpsHistory.empty()) {
            avgMetrics.fps = accumulate(fpsHistory.begin(), fpsHistory.end(), 0.0)
                / fpsHistory.size();
        }

        // Temps moyen
        if (!frameTimeHistory.empty()) {
            avgMetrics.totalFrameTime = accumulate(frameTimeHistory.begin(),
                frameTimeHistory.end(), 0.0)
                / frameTimeHistory.size();
        }
    }

    // === AFFICHAGE ===

    void displayOnFrame(Mat& frame, bool detailed = false) {
        int y = 30;
        int lineHeight = 25;
        Scalar color(0, 255, 0);
        double fontSize = 0.6;
        int thickness = 2;

        // FPS
        char buffer[256];
        sprintf(buffer, "FPS: %.1f (avg: %.1f)", metrics.fps, avgMetrics.fps);
        putText(frame, buffer, Point(10, y), FONT_HERSHEY_SIMPLEX,
            fontSize, color, thickness);
        y += lineHeight;

        // Temps de traitement
        sprintf(buffer, "Frame Time: %.1fms", metrics.totalFrameTime);
        putText(frame, buffer, Point(10, y), FONT_HERSHEY_SIMPLEX,
            fontSize, color, thickness);
        y += lineHeight;

        // Objets détectés
        sprintf(buffer, "Objects: %d", metrics.objectsDetected);
        putText(frame, buffer, Point(10, y), FONT_HERSHEY_SIMPLEX,
            fontSize, color, thickness);
        y += lineHeight;

        if (detailed) {
            // Détails des temps
            sprintf(buffer, "Detection: %.1fms | Tracking: %.1fms | Overlay: %.1fms",
                metrics.detectionTime, metrics.trackingTime, metrics.overlayTime);
            putText(frame, buffer, Point(10, y), FONT_HERSHEY_SIMPLEX,
                0.5, color, 1);
            y += lineHeight;

            // Jitter
            sprintf(buffer, "Jitter: %.2f +/- %.2f px",
                metrics.jitterMean, metrics.jitterStd);
            putText(frame, buffer, Point(10, y), FONT_HERSHEY_SIMPLEX,
                0.5, color, 1);
            y += lineHeight;

            // Précision/Rappel (si disponible)
            if (hasGroundTruth) {
                sprintf(buffer, "Precision: %.2f | Recall: %.2f | F1: %.2f",
                    metrics.precision, metrics.recall, metrics.f1Score);
                putText(frame, buffer, Point(10, y), FONT_HERSHEY_SIMPLEX,
                    0.5, color, 1);
                y += lineHeight;
            }
        }
    }

    // Afficher un graphique FPS
    void drawFPSGraph(Mat& frame, const Rect& region) {
        if (fpsHistory.empty()) return;

        // Fond noir
        rectangle(frame, region, Scalar(0, 0, 0), FILLED);
        rectangle(frame, region, Scalar(0, 255, 0), 2);

        // Échelle
        double maxFPS = *max_element(fpsHistory.begin(), fpsHistory.end());
        double minFPS = *min_element(fpsHistory.begin(), fpsHistory.end());
        double range = maxFPS - minFPS;
        if (range < 1) range = 1;

        // Dessiner la courbe
        int numPoints = (int)fpsHistory.size();
        int step = region.width / numPoints;

        for (int i = 0; i < numPoints - 1; i++) {
            double y1 = region.y + region.height -
                ((fpsHistory[i] - minFPS) / range) * region.height;
            double y2 = region.y + region.height -
                ((fpsHistory[i + 1] - minFPS) / range) * region.height;

            Point pt1(region.x + i * step, (int)y1);
            Point pt2(region.x + (i + 1) * step, (int)y2);

            line(frame, pt1, pt2, Scalar(0, 255, 0), 2);
        }

        // Afficher min/max
        char buffer[64];
        sprintf(buffer, "%.1f", maxFPS);
        putText(frame, buffer, Point(region.x + 5, region.y + 15),
            FONT_HERSHEY_SIMPLEX, 0.4, Scalar(0, 255, 0), 1);

        sprintf(buffer, "%.1f", minFPS);
        putText(frame, buffer, Point(region.x + 5, region.y + region.height - 5),
            FONT_HERSHEY_SIMPLEX, 0.4, Scalar(0, 255, 0), 1);
    }

    // === RAPPORT FINAL ===

    void generateReport(const string& filename = "performance_report.txt") {
        ofstream file(filename);

        file << "========== PERFORMANCE REPORT ==========\n\n";

        file << "=== TIMING ===\n";
        file << "Total Frames: " << metrics.totalFrames << "\n";
        file << "Average FPS: " << avgMetrics.fps << "\n";
        file << "Average Frame Time: " << avgMetrics.totalFrameTime << " ms\n";
        file << "Detection Time: " << metrics.detectionTime << " ms\n";
        file << "Tracking Time: " << metrics.trackingTime << " ms\n";
        file << "Overlay Time: " << metrics.overlayTime << " ms\n\n";

        file << "=== DETECTION ===\n";
        file << "Objects Detected: " << metrics.objectsDetected << "\n";
        file << "True Positives: " << metrics.truePositives << "\n";
        file << "False Positives: " << metrics.falsePositives << "\n";
        file << "False Negatives: " << metrics.falseNegatives << "\n";
        file << "Precision: " << (metrics.precision * 100) << "%\n";
        file << "Recall: " << (metrics.recall * 100) << "%\n";
        file << "F1-Score: " << metrics.f1Score << "\n\n";

        file << "=== STABILITY ===\n";
        file << "Average Jitter: " << metrics.jitterMean << " px\n";
        file << "Jitter Std Dev: " << metrics.jitterStd << " px\n";
        file << "Tracking Losses: " << metrics.trackingLosses << "\n\n";

        file << "========================================\n";

        file.close();
        cout << "? Rapport généré: " << filename << endl;
    }

    // Accesseurs
    const PerformanceMetrics& getMetrics() const { return metrics; }
    const PerformanceMetrics& getAverageMetrics() const { return avgMetrics; }
};
