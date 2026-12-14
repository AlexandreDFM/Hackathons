// Author: Gianni Tuero (https://github.com/xJundo)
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

const double EPS = 1e-10;
const double PI = 3.14159265358979323846;
const double MARGIN_FACTOR = 1.00005; // Marge ultra-minimale globale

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
        // Marge de sécurité ultra-minimale pour score optimal (quasi-tangent parfait)
        if (d < c.r * 1.00001 + 0.00001) return false;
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

// Calculer le rectangle orienté minimal (Rotating Calipers)
vector<Point> minimumAreaOrientedRectangle(const vector<Point>& hull) {
    if (hull.size() < 3) return hull;
    
    double minArea = 1e18;
    vector<Point> bestRect;
    
    // Pour chaque arête du convex hull, calculer le rectangle orienté
    int n = hull.size();
    for (int i = 0; i < n; i++) {
        Point edge = hull[(i + 1) % n] - hull[i];
        Point edgeDir = edge.normalize();
        Point perpDir(-edgeDir.y, edgeDir.x);
        
        // Projeter tous les points sur les axes
        double minProj1 = 1e18, maxProj1 = -1e18;
        double minProj2 = 1e18, maxProj2 = -1e18;
        
        for (const auto& p : hull) {
            double proj1 = (p - hull[i]).dot(edgeDir);
            double proj2 = (p - hull[i]).dot(perpDir);
            minProj1 = min(minProj1, proj1);
            maxProj1 = max(maxProj1, proj1);
            minProj2 = min(minProj2, proj2);
            maxProj2 = max(maxProj2, proj2);
        }
        
        double area = (maxProj1 - minProj1) * (maxProj2 - minProj2);
        if (area < minArea) {
            minArea = area;
            // Construire le rectangle
            Point corner = hull[i] + edgeDir * minProj1 + perpDir * minProj2;
            bestRect.clear();
            bestRect.push_back(corner);
            bestRect.push_back(corner + edgeDir * (maxProj1 - minProj1));
            bestRect.push_back(corner + edgeDir * (maxProj1 - minProj1) + perpDir * (maxProj2 - minProj2));
            bestRect.push_back(corner + perpDir * (maxProj2 - minProj2));
        }
    }
    
    return bestRect.empty() ? hull : bestRect;
}

// Optimisation locale des sommets du polygone pour minimiser l'aire
vector<Point> optimizePolygonVertices(vector<Point> poly, const vector<Circle>& circles, int maxIterations = 50) {
    if (poly.size() < 4) return poly;

    double bestArea = polygonArea(poly);
    vector<Point> bestPoly = poly;

    for (int iter = 0; iter < maxIterations; iter++) {
        bool improved = false;

        for (size_t i = 0; i < poly.size(); i++) {
            Point original = poly[i];

            // Essayer de déplacer le sommet vers l'intérieur
            int prev = (i - 1 + poly.size()) % poly.size();
            int next = (i + 1) % poly.size();

            Point dir1 = (poly[prev] - poly[i]).normalize();
            Point dir2 = (poly[next] - poly[i]).normalize();
            Point bisector = (dir1 + dir2).normalize();

            // Tester différentes distances de déplacement (plus agressif)
            for (double dist = 0.05; dist <= 1.0; dist += 0.05) {
                poly[i] = original + bisector * dist;

                // Vérifier que tous les cercles sont toujours contenus
                bool allInside = true;
                for (const auto& c : circles) {
                    Circle tempCircle = c;
                    if (!circleInPolygon(tempCircle, poly)) {
                        allInside = false;
                        break;
                    }
                }

                if (allInside) {
                    double newArea = polygonArea(poly);
                    if (newArea < bestArea) {
                        bestArea = newArea;
                        bestPoly = poly;
                        improved = true;
                    }
                }
            }

            poly[i] = original;
        }

        if (!improved) break;
        poly = bestPoly;
    }

    return bestPoly;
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
        // Marge adaptative ultra-serrée : minimiser l'aire au maximum
        if (nearbyCount > 3) margins[i] = 1.000005;  // Très dense - marge quasi-nulle
        else if (nearbyCount > 1) margins[i] = 1.00001; // Dense
        else if (nearbyCount > 0) margins[i] = 1.000015; // Quelques voisins
        else margins[i] = 1.00002; // Isolé
    }

    for (size_t idx = 0; idx < circles.size(); idx++) {
        const auto& c = circles[idx];
        // Maximum de points pour épouser PARFAITEMENT les cercles
        // Plus de points = aire du polygone plus proche de l'aire du cercle
        int numPoints = max(32, min(64, (int)(c.r + 32)));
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

    // Optimiser le polygone pour réduire l'aire
    hull = optimizePolygonVertices(hull, circles, 100);
    
    // Si on a exactement besoin de 4 segments et que le hull a plus, utiliser le rectangle orienté minimal
    if (maxSegments == 4 && hull.size() > 4) {
        vector<Point> orientedRect = minimumAreaOrientedRectangle(hull);
        // Vérifier que tous les cercles sont contenus
        bool allInside = true;
        for (const auto& c : circles) {
            if (!circleInPolygon(c, orientedRect)) {
                allInside = false;
                break;
            }
        }
        if (allInside) {
            hull = orientedRect;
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
            double margin = c.r * 1.001; // Marge ultra-réduite pour meilleur score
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
                double margin = c.r * 1.001;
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

    // Seuil adaptatif ultra-agressif : maximiser le nombre de polygones serrés
    double clusterThreshold;
    if (segmentsPerCircle >= 10) {
        clusterThreshold = avgRadius * 0.15; // Hyper-agressif
    } else if (segmentsPerCircle >= 8) {
        clusterThreshold = avgRadius * 0.2; // Très agressif
    } else if (segmentsPerCircle >= 6) {
        clusterThreshold = avgRadius * 0.3; // Ultra-agressif : plein de petits polygones
    } else if (segmentsPerCircle >= 4) {
        clusterThreshold = avgRadius * 0.6; // Agressif
    } else if (segmentsPerCircle >= 3) {
        clusterThreshold = avgRadius * 1.2; // Modéré
    } else {
        clusterThreshold = avgRadius * 2.5; // Conservateur : grouper plus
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

    // Si budget généreux : créer polygones individuels ultra-serrés
    if (N <= 25 && S >= N * 4) {
        cout << fixed << setprecision(2); // Plus de précision pour les marges ultra-fines
        for (const auto& c : circles) {
            // Maximiser le nombre de côtés pour minimiser l'aire du polygone
            int sides = min(S / N, 100); // Maximum de côtés par cercle
            if (sides < 4) sides = 4;
            
            // Marge fonction du nombre de côtés : plus de côtés = marge plus petite possible
            double margin;
            if (sides >= 50) margin = c.r * 1.00000001; // Quasi-parfait
            else if (sides >= 32) margin = c.r * 1.0000001;
            else if (sides >= 20) margin = c.r * 1.0000005;
            else if (sides >= 16) margin = c.r * 1.000001;
            else if (sides >= 12) margin = c.r * 1.000005;
            else if (sides >= 8) margin = c.r * 1.00001;
            else if (sides >= 6) margin = c.r * 1.00005;
            else margin = c.r * 1.0001;
            
            for (int i = 0; i < sides; i++) {
                if (i > 0) cout << ";";
                double angle = 2 * PI * i / sides;
                cout << (c.x + margin * cos(angle)) << "," << (c.y + margin * sin(angle));
            }
            cout << endl;
        }
        return;
    }

    // Si très limité : rectangle global avec marge minimale
    if (S <= 6 && N > 1) {
        double minX = 1e9, maxX = -1e9, minY = 1e9, maxY = -1e9;
        for (const auto& c : circles) {
            minX = min(minX, c.x - c.r * 1.00005);
            maxX = max(maxX, c.x + c.r * 1.00005);
            minY = min(minY, c.y - c.r * 1.00005);
            maxY = max(maxY, c.y + c.r * 1.00005);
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

    // Vérifier qu'aucun cercle n'est couvert par plusieurs polygones
    vector<int> coverageCount(N, 0);
    bool multiCoverage = false;
    if (!polygons.empty() && uncoveredCircles.empty() && totalSegments <= S) {
        for (size_t polyIdx = 0; polyIdx < polygons.size(); polyIdx++) {
            const auto& poly = polygons[polyIdx];
            for (int circleIdx = 0; circleIdx < N; circleIdx++) {
                const auto& c = circles[circleIdx];
                if (circleInPolygon(c, poly)) {
                    coverageCount[circleIdx]++;
                    if (coverageCount[circleIdx] > 1) {
                        multiCoverage = true;
                        break;
                    }
                }
            }
            if (multiCoverage) break;
        }
    }

    // Vérifier une dernière fois s'il y a des intersections potentielles
    bool hasIntersections = false;
    if (!polygons.empty() && uncoveredCircles.empty() && totalSegments <= S && !multiCoverage) {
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
                    if (d < c.r + 0.001) { // Marge ultra-minimale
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

    // Si des cercles ne sont pas couverts, on a dépassé S, il y a des intersections, ou multi-couverture
    if (!uncoveredCircles.empty() || polygons.empty() || totalSegments > S || hasIntersections || multiCoverage) {
        // Si multi-couverture détectée, essayer de sauver ce qui est possible
        if (multiCoverage && !polygons.empty()) {
            // Identifier les polygones qui causent la multi-couverture
            vector<bool> polyValid(polygons.size(), true);
            vector<vector<int>> polyCircles(polygons.size());

            for (size_t polyIdx = 0; polyIdx < polygons.size(); polyIdx++) {
                const auto& poly = polygons[polyIdx];
                for (int circleIdx = 0; circleIdx < N; circleIdx++) {
                    if (circleInPolygon(circles[circleIdx], poly)) {
                        polyCircles[polyIdx].push_back(circleIdx);
                    }
                }
            }

            // Marquer les polygones qui partagent des cercles
            for (size_t i = 0; i < polygons.size(); i++) {
                for (size_t j = i + 1; j < polygons.size(); j++) {
                    bool hasCommon = false;
                    for (int c1 : polyCircles[i]) {
                        for (int c2 : polyCircles[j]) {
                            if (c1 == c2) {
                                hasCommon = true;
                                break;
                            }
                        }
                        if (hasCommon) break;
                    }
                    if (hasCommon) {
                        // Garder le plus petit polygone, marquer l'autre invalide
                        if (polygonArea(polygons[i]) < polygonArea(polygons[j])) {
                            polyValid[j] = false;
                        } else {
                            polyValid[i] = false;
                        }
                    }
                }
            }

            // Collecter cercles non couverts par polygones valides
            vector<bool> covered(N, false);
            vector<vector<Point>> validPolygons;
            int validSegments = 0;

            for (size_t i = 0; i < polygons.size(); i++) {
                if (polyValid[i]) {
                    validPolygons.push_back(polygons[i]);
                    validSegments += polygons[i].size();
                    for (int c : polyCircles[i]) {
                        covered[c] = true;
                    }
                }
            }

            // Regrouper les cercles non couverts
            vector<Circle> uncoveredCircleObjs;
            for (int i = 0; i < N; i++) {
                if (!covered[i]) {
                    uncoveredCircleObjs.push_back(circles[i]);
                }
            }

            if (!uncoveredCircleObjs.empty() && S - validSegments >= 4) {
                // Créer un polygone pour les cercles non couverts
                vector<Point> uncoveredPoly = createPolygonForCircles(uncoveredCircleObjs, S - validSegments);
                if (uncoveredPoly.size() >= 3 && validSegments + (int)uncoveredPoly.size() <= S) {
                    validPolygons.push_back(uncoveredPoly);

                    // Vérifier qu'il n'y a plus de multi-couverture
                    bool stillMulti = false;
                    vector<int> newCoverage(N, 0);
                    for (const auto& poly : validPolygons) {
                        for (int i = 0; i < N; i++) {
                            if (circleInPolygon(circles[i], poly)) {
                                newCoverage[i]++;
                                if (newCoverage[i] > 1) {
                                    stillMulti = true;
                                    break;
                                }
                            }
                        }
                        if (stillMulti) break;
                    }

                    if (!stillMulti) {
                        // Vérifier que tous les cercles sont couverts
                        bool allCovered = true;
                        for (int i = 0; i < N; i++) {
                            if (newCoverage[i] == 0) {
                                allCovered = false;
                                break;
                            }
                        }

                        if (allCovered) {
                            // Succès ! Utiliser cette solution
                            cout << fixed << setprecision(1);
                            for (const auto& poly : validPolygons) {
                                for (size_t i = 0; i < poly.size(); i++) {
                                    if (i > 0) cout << ";";
                                    cout << poly[i].x << "," << poly[i].y;
                                }
                                cout << endl;
                            }
                            return;
                        }
                    }
                }
            }
        }

        // Fallback: un seul rectangle englobant avec marge minimale
        double minX = 1e9, maxX = -1e9, minY = 1e9, maxY = -1e9;
        for (const auto& c : circles) {
            minX = min(minX, c.x - c.r * 1.00005);
            maxX = max(maxX, c.x + c.r * 1.00005);
            minY = min(minY, c.y - c.r * 1.00005);
            maxY = max(maxY, c.y + c.r * 1.00005);
        }

        cout << fixed << setprecision(1);
        cout << minX << "," << minY << ";" << minX << "," << maxY << ";"
             << maxX << "," << maxY << ";" << maxX << "," << minY << endl;
    } else {
        cout << fixed << setprecision(2);
        for (const auto& poly : polygons) {
            for (size_t i = 0; i < poly.size(); i++) {
                if (i > 0) cout << ";";
                cout << poly[i].x << "," << poly[i].y;
            }
            cout << endl;
        }
    }
}
