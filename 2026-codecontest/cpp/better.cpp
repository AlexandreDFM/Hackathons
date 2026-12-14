/*******
* Read input from cin
* Use cout << ... to output your result to STDOUT.
* Use cerr << ... to output debugging information to STDERR
* ***/
#include <iostream>
#include <limits>
#include <sstream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include "exercise.hpp"

using namespace std;

const double EPS = 1e-9;
const double PI = 3.14159265358979323846;

struct Point {
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}
    Point operator+(const Point& p) const { return Point(x + p.x, y + p.y); }
    Point operator-(const Point& p) const { return Point(x - p.x, y - p.y); }
    Point operator*(double t) const { return Point(x * t, y * t); }
    double dot(const Point& p) const { return x * p.x + y * p.y; }
    double cross(const Point& p) const { return x * p.y - y * p.x; }
    double norm() const { return sqrt(x * x + y * y); }
    Point normalize() const { double n = norm(); return n > EPS ? Point(x/n, y/n) : Point(0, 0); }
};

struct Circle {
    double x, y, r;
    int id;
};

double dist(Point a, Point b) {
    return sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
}

double polygonArea(const vector<Point>& poly) {
    double area = 0;
    int n = poly.size();
    for (int i = 0; i < n; i++) {
        area += poly[i].cross(poly[(i + 1) % n]);
    }
    return abs(area) / 2.0;
}

bool circleInPolygon(const Circle& c, const vector<Point>& poly) {
    int n = poly.size();

    // Vérifier que le centre est dans le polygone
    int crossings = 0;
    for (int i = 0; i < n; i++) {
        Point p1 = poly[i];
        Point p2 = poly[(i + 1) % n];

        if ((p1.y <= c.y && p2.y > c.y) || (p1.y > c.y && p2.y <= c.y)) {
            double xIntersect = p1.x + (c.y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y);
            if (c.x < xIntersect) crossings++;
        }
    }

    if (crossings % 2 == 0) return false;

    // Vérifier que le cercle ne croise aucun segment (avec marge de sécurité)
    for (int i = 0; i < n; i++) {
        Point p1 = poly[i];
        Point p2 = poly[(i + 1) % n];

        Point dir = (p2 - p1).normalize();
        Point normal(-dir.y, dir.x);

        Point closest;
        double t = (Point(c.x, c.y) - p1).dot(dir);
        double segLen = (p2 - p1).norm();

        if (t <= 0) closest = p1;
        else if (t >= segLen) closest = p2;
        else closest = p1 + dir * t;

        double d = dist(Point(c.x, c.y), closest);
        // Marge de sécurité minimale pour score optimal
        if (d < c.r * 1.01 + 0.02) return false;
    }

    return true;
}

// Simplification Douglas-Peucker
double perpendicularDistance(const Point& p, const Point& lineStart, const Point& lineEnd) {
    Point line = lineEnd - lineStart;
    double lineLen = line.norm();
    if (lineLen < EPS) return dist(p, lineStart);

    Point lineDir = line * (1.0 / lineLen);
    Point toPoint = p - lineStart;
    double projection = toPoint.dot(lineDir);

    if (projection < 0) return dist(p, lineStart);
    if (projection > lineLen) return dist(p, lineEnd);

    Point closestPoint = lineStart + lineDir * projection;
    return dist(p, closestPoint);
}

vector<Point> douglasPeucker(const vector<Point>& points, double epsilon) {
    if (points.size() < 3) return points;

    int n = points.size();
    double maxDist = 0;
    int maxIndex = 0;

    for (int i = 1; i < n - 1; i++) {
        double d = perpendicularDistance(points[i], points[0], points[n-1]);
        if (d > maxDist) {
            maxDist = d;
            maxIndex = i;
        }
    }

    if (maxDist > epsilon) {
        vector<Point> left(points.begin(), points.begin() + maxIndex + 1);
        vector<Point> right(points.begin() + maxIndex, points.end());

        vector<Point> leftSimp = douglasPeucker(left, epsilon);
        vector<Point> rightSimp = douglasPeucker(right, epsilon);

        leftSimp.pop_back();
        leftSimp.insert(leftSimp.end(), rightSimp.begin(), rightSimp.end());
        return leftSimp;
    }

    return {points[0], points[n-1]};
}

vector<Point> convexHull(vector<Point> points) {
    int n = points.size();
    if (n < 3) return points;

    sort(points.begin(), points.end(), [](const Point& a, const Point& b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });

    vector<Point> hull;

    for (int i = 0; i < n; i++) {
        while (hull.size() >= 2 && (hull[hull.size()-1] - hull[hull.size()-2]).cross(points[i] - hull[hull.size()-2]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(points[i]);
    }

    int lowerSize = hull.size();
    for (int i = n - 2; i >= 0; i--) {
        while (hull.size() > lowerSize && (hull[hull.size()-1] - hull[hull.size()-2]).cross(points[i] - hull[hull.size()-2]) <= 0) {
            hull.pop_back();
        }
        hull.push_back(points[i]);
    }

    hull.pop_back();
    return hull;
}

vector<Point> createPolygonForCircles(const vector<Circle>& circles, int maxSegments) {
    if (circles.empty()) return {};

    maxSegments = max(4, maxSegments); // Au minimum 4 segments

    // Créer un polygone englobant avec une marge suffisante
    vector<Point> points;

    // Calculer densité locale pour marge adaptative
    vector<double> margins(circles.size());
    for (size_t i = 0; i < circles.size(); i++) {
        int nearbyCount = 0;
        double minDist = 1e9;
        for (size_t j = 0; j < circles.size(); j++) {
            if (i == j) continue;
            double dx = circles[i].x - circles[j].x;
            double dy = circles[i].y - circles[j].y;
            double d = sqrt(dx*dx + dy*dy);
            if (d < circles[i].r + circles[j].r + 50) nearbyCount++;
            minDist = min(minDist, d);
        }
        // Marge adaptative : plus dense = marge plus petite
        if (nearbyCount > 3) margins[i] = 1.05;
        else if (nearbyCount > 1) margins[i] = 1.08;
        else margins[i] = 1.12;
    }

    for (size_t idx = 0; idx < circles.size(); idx++) {
        const auto& c = circles[idx];
        // Points adaptatifs selon rayon
        int numPoints = max(12, min(24, (int)(c.r / 5 + 12)));
        for (int i = 0; i < numPoints; i++) {
            double angle = 2 * PI * i / numPoints;
            double margin = margins[idx];
            points.push_back(Point(c.x + c.r * margin * cos(angle),
                                  c.y + c.r * margin * sin(angle)));
        }
    }

    vector<Point> hull = convexHull(points);

    // Simplification Douglas-Peucker si trop de points
    if (hull.size() > maxSegments * 1.5) {
        double epsilon = 0.5;
        vector<Point> simplified;
        do {
            vector<Point> cyclic = hull;
            cyclic.push_back(hull[0]);
            simplified = douglasPeucker(cyclic, epsilon);
            simplified.pop_back();
            epsilon += 0.5;
        } while (simplified.size() > maxSegments * 1.3 && epsilon < 5.0);

        // Vérifier que tous les cercles sont toujours contenus
        bool allInside = true;
        for (const auto& c : circles) {
            if (!circleInPolygon(c, simplified)) {
                allInside = false;
                break;
            }
        }
        if (allInside && simplified.size() >= 4) {
            hull = simplified;
        }
    }

    // Réduire le nombre de segments si nécessaire, avec validation
    while ((int)hull.size() > maxSegments && hull.size() > 4) {
        double minAreaLoss = 1e18;
        int removeIdx = -1;

        // Essayer de supprimer chaque point et vérifier que c'est valide
        for (int i = 0; i < hull.size(); i++) {
            int prev = (i - 1 + hull.size()) % hull.size();
            int next = (i + 1) % hull.size();

            double areaLoss = abs((hull[next] - hull[prev]).cross(hull[i] - hull[prev])) / 2.0;

            // Créer un hull temporaire sans ce point
            vector<Point> tempHull;
            for (int j = 0; j < hull.size(); j++) {
                if (j != i) tempHull.push_back(hull[j]);
            }

            // Vérifier que tous les cercles restent contenus
            bool validRemoval = true;
            for (const auto& c : circles) {
                if (!circleInPolygon(c, tempHull)) {
                    validRemoval = false;
                    break;
                }
            }

            if (validRemoval && areaLoss < minAreaLoss) {
                minAreaLoss = areaLoss;
                removeIdx = i;
            }
        }

        if (removeIdx != -1) {
            hull.erase(hull.begin() + removeIdx);
        } else {
            break; // Ne peut plus simplifier sans violer les contraintes
        }
    }

    // Vérification finale
    bool allInside = true;
    for (const auto& c : circles) {
        if (!circleInPolygon(c, hull)) {
            allInside = false;
            break;
        }
    }

    // Si pas tous contenus, utiliser des rectangles avec plus de marge
    if (!allInside) {
        hull.clear();
        double minX = 1e9, maxX = -1e9, minY = 1e9, maxY = -1e9;

        for (const auto& c : circles) {
            double margin = c.r * 1.05; // Marge réduite pour meilleur score
            minX = min(minX, c.x - margin);
            maxX = max(maxX, c.x + margin);
            minY = min(minY, c.y - margin);
            maxY = max(maxY, c.y + margin);
        }

        hull.push_back(Point(minX, minY));
        hull.push_back(Point(maxX, minY));
        hull.push_back(Point(maxX, maxY));
        hull.push_back(Point(minX, maxY));

        // Si on a plus de segments disponibles, ajouter des points intermédiaires
        if (maxSegments > 4) {
            vector<Point> expandedHull;
            for (const auto& c : circles) {
                double margin = c.r * 1.05;
                expandedHull.push_back(Point(c.x - margin, c.y - margin));
                expandedHull.push_back(Point(c.x + margin, c.y - margin));
                expandedHull.push_back(Point(c.x + margin, c.y + margin));
                expandedHull.push_back(Point(c.x - margin, c.y + margin));
            }
            hull = convexHull(expandedHull);

            // Réduire si nécessaire avec validation
            while ((int)hull.size() > maxSegments && hull.size() > 4) {
                double minAreaLoss = 1e18;
                int removeIdx = -1;

                for (int i = 0; i < hull.size(); i++) {
                    int prev = (i - 1 + hull.size()) % hull.size();
                    int next = (i + 1) % hull.size();

                    double areaLoss = abs((hull[next] - hull[prev]).cross(hull[i] - hull[prev])) / 2.0;

                    // Créer un hull temporaire
                    vector<Point> tempHull;
                    for (int j = 0; j < hull.size(); j++) {
                        if (j != i) tempHull.push_back(hull[j]);
                    }

                    // Vérifier validité
                    bool validRemoval = true;
                    for (const auto& c : circles) {
                        if (!circleInPolygon(c, tempHull)) {
                            validRemoval = false;
                            break;
                        }
                    }

                    if (validRemoval && areaLoss < minAreaLoss) {
                        minAreaLoss = areaLoss;
                        removeIdx = i;
                    }
                }

                if (removeIdx != -1) {
                    hull.erase(hull.begin() + removeIdx);
                } else {
                    break;
                }
            }
        }
    }

    return hull;
}

vector<vector<int>> clusterCircles(const vector<Circle>& circles, int maxSegments) {
    int n = circles.size();
    vector<vector<int>> clusters;
    vector<bool> assigned(n, false);

    if (n == 0) return clusters;

    // Calculer rayon moyen et budget par cercle
    double avgRadius = 0;
    for (const auto& c : circles) avgRadius += c.r;
    avgRadius /= n;

    double segmentsPerCircle = (double)maxSegments / n;

    // Seuil adaptatif : plus de segments disponibles = clustering plus agressif
    double clusterThreshold;
    if (segmentsPerCircle >= 6) {
        clusterThreshold = avgRadius * 0.3; // Très agressif : créer plein de petits polygones
    } else if (segmentsPerCircle >= 4) {
        clusterThreshold = avgRadius * 0.8; // Modéré
    } else {
        clusterThreshold = avgRadius * 2.0; // Conservateur : grouper plus
    }

    // Construire un graphe de connectivité basé sur les chevauchements/proximité
    vector<vector<bool>> connected(n, vector<bool>(n, false));
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = circles[i].x - circles[j].x;
            double dy = circles[i].y - circles[j].y;
            double dist = sqrt(dx * dx + dy * dy);
            double combinedRadius = circles[i].r + circles[j].r;
            // Seuil adaptatif
            if (dist < combinedRadius + clusterThreshold) {
                connected[i][j] = connected[j][i] = true;
            }
        }
    }

    // Utiliser une recherche en profondeur pour trouver les composantes connexes
    for (int i = 0; i < n; i++) {
        if (assigned[i]) continue;

        vector<int> cluster;
        vector<int> stack;
        stack.push_back(i);
        assigned[i] = true;

        while (!stack.empty()) {
            int curr = stack.back();
            stack.pop_back();
            cluster.push_back(curr);

            for (int j = 0; j < n; j++) {
                if (!assigned[j] && connected[curr][j]) {
                    assigned[j] = true;
                    stack.push_back(j);
                }
            }
        }

        clusters.push_back(cluster);
    }

    return clusters;
}

ContestExerciseImpl::ContestExerciseImpl() : Exercise() {}

void ContestExerciseImpl::main() {
    int N, S;
    cin >> N >> S;

    vector<Circle> circles(N);
    for (int i = 0; i < N; i++) {
        cin >> circles[i].x >> circles[i].y >> circles[i].r;
        circles[i].id = i;
    }

    if (N == 0) return;

    // Stratégie de subdivision optimisée
    if (S < 4) {
        // Impossible de créer un polygone
        return;
    }

    // Si budget généreux : créer rectangles individuels serrés
    if (N <= 10 && S >= N * 4) {
        cout << fixed << setprecision(1);
        for (const auto& c : circles) {
            double margin = c.r * 1.01; // Marge minimale
            cout << (c.x - margin) << "," << (c.y - margin) << ";"
                 << (c.x - margin) << "," << (c.y + margin) << ";"
                 << (c.x + margin) << "," << (c.y + margin) << ";"
                 << (c.x + margin) << "," << (c.y - margin) << endl;
        }
        return;
    }

    // Si très limité : rectangle global
    if (S <= 6 && N > 1) {
        double minX = 1e9, maxX = -1e9, minY = 1e9, maxY = -1e9;
        for (const auto& c : circles) {
            minX = min(minX, c.x - c.r);
            maxX = max(maxX, c.x + c.r);
            minY = min(minY, c.y - c.r);
            maxY = max(maxY, c.y + c.r);
        }

        cout << fixed << setprecision(1);
        cout << minX << "," << minY << ";" << minX << "," << maxY << ";"
             << maxX << "," << maxY << ";" << maxX << "," << minY << endl;
        return;
    }

    vector<vector<int>> clusters = clusterCircles(circles, S);

    vector<vector<Point>> polygons;
    int totalSegments = 0;
    vector<bool> circlesCovered(N, false);

    for (size_t clusterIdx = 0; clusterIdx < clusters.size(); clusterIdx++) {
        const auto& cluster = clusters[clusterIdx];
        vector<Circle> clusterCircles;
        for (int idx : cluster) {
            clusterCircles.push_back(circles[idx]);
        }

        int remainingClusters = clusters.size() - clusterIdx;
        int remainingSegments = S - totalSegments;

        // Calculer complexité de chaque cluster restant (périmètre approximatif)
        vector<double> clusterComplexity;
        double totalComplexity = 0;
        for (size_t k = clusterIdx; k < clusters.size(); k++) {
            double complexity = 0;
            for (int idx : clusters[k]) {
                complexity += circles[idx].r; // Approximation : périmètre ∝ rayon
            }
            complexity = sqrt(clusters[k].size()) * complexity; // Pondération par taille
            clusterComplexity.push_back(complexity);
            totalComplexity += complexity;
        }

        // Allouer segments proportionnellement à la complexité
        int maxSegsForCluster;
        if (totalComplexity > EPS && remainingClusters > 1) {
            double proportion = clusterComplexity[0] / totalComplexity;
            maxSegsForCluster = max(4, (int)(remainingSegments * proportion));
        } else {
            maxSegsForCluster = max(4, remainingSegments / remainingClusters);
        }

        // S'assurer qu'on ne dépasse pas le budget
        if (totalSegments + maxSegsForCluster > S) {
            maxSegsForCluster = S - totalSegments;
        }

        if (maxSegsForCluster < 4) {
            // Pas assez de segments, fusionner tous les cercles restants
            for (size_t j = clusterIdx + 1; j < clusters.size(); j++) {
                for (int idx : clusters[j]) {
                    clusterCircles.push_back(circles[idx]);
                }
            }
            maxSegsForCluster = remainingSegments;
        }

        vector<Point> poly = createPolygonForCircles(clusterCircles, maxSegsForCluster);

        if (poly.size() >= 3 && totalSegments + (int)poly.size() <= S) {
            polygons.push_back(poly);
            totalSegments += poly.size();

            // Marquer les cercles comme couverts
            for (int idx : cluster) {
                circlesCovered[idx] = true;
            }

            // Si on a fusionné, marquer tous les cercles fusionnés
            if (maxSegsForCluster == remainingSegments && clusterIdx < clusters.size() - 1) {
                for (size_t j = clusterIdx + 1; j < clusters.size(); j++) {
                    for (int idx : clusters[j]) {
                        circlesCovered[idx] = true;
                    }
                }
                break;
            }
        }
    }

    // Vérifier s'il reste des cercles non couverts
    vector<int> uncoveredCircles;
    for (int i = 0; i < N; i++) {
        if (!circlesCovered[i]) {
            uncoveredCircles.push_back(i);
        }
    }

    // Vérifier une dernière fois s'il y a des intersections potentielles
    bool hasIntersections = false;
    if (!polygons.empty() && uncoveredCircles.empty() && totalSegments <= S) {
        for (const auto& poly : polygons) {
            for (const auto& c : circles) {
                // Vérifier très strictement qu'aucun cercle n'intersecte
                bool circleOk = true;
                int n = poly.size();
                for (int i = 0; i < n; i++) {
                    Point p1 = poly[i];
                    Point p2 = poly[(i + 1) % n];

                    Point closest;
                    double t = (Point(c.x, c.y) - p1).dot((p2 - p1).normalize());
                    double segLen = (p2 - p1).norm();

                    if (t <= 0) closest = p1;
                    else if (t >= segLen) closest = p2;
                    else closest = p1 + (p2 - p1).normalize() * t;

                    double d = dist(Point(c.x, c.y), closest);
                    if (d < c.r + 0.05) { // Marge minimale
                        circleOk = false;
                        break;
                    }
                }
                if (!circleOk) {
                    hasIntersections = true;
                    break;
                }
            }
            if (hasIntersections) break;
        }
    }

    // Si des cercles ne sont pas couverts, on a dépassé S, ou il y a des intersections, tout regrouper
    if (!uncoveredCircles.empty() || polygons.empty() || totalSegments > S || hasIntersections) {
        // Fallback: un seul rectangle englobant
        double minX = 1e9, maxX = -1e9, minY = 1e9, maxY = -1e9;
        for (const auto& c : circles) {
            minX = min(minX, c.x - c.r);
            maxX = max(maxX, c.x + c.r);
            minY = min(minY, c.y - c.r);
            maxY = max(maxY, c.y + c.r);
        }

        cout << fixed << setprecision(1);
        cout << minX << "," << minY << ";" << minX << "," << maxY << ";"
             << maxX << "," << maxY << ";" << maxX << "," << minY << endl;
    } else {
        cout << fixed << setprecision(1);
        for (const auto& poly : polygons) {
            for (int i = 0; i < poly.size(); i++) {
                if (i > 0) cout << ";";
                cout << poly[i].x << "," << poly[i].y;
            }
            cout << endl;
        }
    }
}
