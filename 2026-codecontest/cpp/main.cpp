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

    // Vérifier que le cercle ne croise aucun segment (avec marge réduite)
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
        // Ajouter une marge de sécurité réduite pour permettre des polygones plus serrés
        if (d < c.r - 1e-6) return false;
    }

    return true;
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

    for (const auto& c : circles) {
        // Ajouter un cercle approché avec une marge réduite (10%)
        int numPoints = 16;
        for (int i = 0; i < numPoints; i++) {
            double angle = 2 * PI * i / numPoints;
            double margin = 1.10; // marge 10%
            points.push_back(Point(c.x + c.r * margin * cos(angle),
                                  c.y + c.r * margin * sin(angle)));
        }
    }

    vector<Point> hull = convexHull(points);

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

                // Vérifier que tous les cercles restent contenus (tolérance réduite)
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

    // Si pas tous contenus, utiliser des rectangles avec marge modérée
    if (!allInside) {
        hull.clear();
        double minX = 1e9, maxX = -1e9, minY = 1e9, maxY = -1e9;

        for (const auto& c : circles) {
            double margin = c.r * 1.05; // marge réduite
            minX = min(minX, c.x - margin);
            maxX = max(maxX, c.x + margin);
            minY = min(minY, c.y - margin);
            maxY = max(maxY, c.y + margin);
        }

        hull.push_back(Point(minX, minY));
        hull.push_back(Point(maxX, minY));
        hull.push_back(Point(maxX, maxY));
        hull.push_back(Point(minX, maxY));

        // On reste simple: conserver le rectangle fallback
    }

    return hull;
}

vector<vector<int>> clusterCircles(const vector<Circle>& circles, int maxSegments) {
    int n = circles.size();
    vector<vector<int>> clusters;
    vector<bool> assigned(n, false);

    if (n == 0) return clusters;

    // Construire un graphe de connectivité basé sur les chevauchements/proximité
    vector<vector<bool>> connected(n, vector<bool>(n, false));
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = circles[i].x - circles[j].x;
            double dy = circles[i].y - circles[j].y;
            double dist = sqrt(dx * dx + dy * dy);
            // Connecter si les cercles se chevauchent ou sont très proches
            if (dist < circles[i].r + circles[j].r + 20) {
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

// Helper: create a small rectangle polygon that contains the circle with a tiny margin
vector<Point> rectangleForCircle(const Circle& c, double marginFactor=1.02) {
    double m = c.r * marginFactor;
    double minX = c.x - m;
    double maxX = c.x + m;
    double minY = c.y - m;
    double maxY = c.y + m;
    vector<Point> rect;
    rect.push_back(Point(minX, minY));
    rect.push_back(Point(minX, maxY));
    rect.push_back(Point(maxX, maxY));
    rect.push_back(Point(maxX, minY));
    return rect;
}

bool rectIntersectsCircle(const vector<Point>& rect, const Circle& c) {
    // rect is axis-aligned in our creation: assume ordering minX,minY; minX,maxY; maxX,maxY; maxX,minY
    double minX = rect[0].x;
    double minY = rect[0].y;
    double maxX = rect[2].x;
    double maxY = rect[2].y;

    // closest point on rect to center
    double cx = min(max(c.x, minX), maxX);
    double cy = min(max(c.y, minY), maxY);
    double dx = c.x - cx;
    double dy = c.y - cy;
    double d = sqrt(dx*dx + dy*dy);

    // if distance < radius => circle intersects border (or inside)
    // We allow circle completely inside rect; intersection occurs when center outside but distance < r
    bool centerInside = (c.x >= minX - 1e-9 && c.x <= maxX + 1e-9 && c.y >= minY - 1e-9 && c.y <= maxY + 1e-9);
    if (centerInside) {
        // circle fully inside rect if its extents are within the rect
        if (c.x - c.r >= minX - 1e-6 && c.x + c.r <= maxX + 1e-6 && c.y - c.r >= minY - 1e-6 && c.y + c.r <= maxY + 1e-6) {
            return false; // does not intersect border
        }
        return true; // intersects border
    }

    return d < c.r - 1e-6;
}

int main() {
    int N, S;
    cin >> N >> S;

    vector<Circle> circles(N);
    for (int i = 0; i < N; i++) {
        cin >> circles[i].x >> circles[i].y >> circles[i].r;
        circles[i].id = i;
    }

    if (N == 0) return 0;

    // Greedy: try to allocate 4-segment rectangles to large circles first
    vector<vector<Point>> polygons;
    int totalSegments = 0;
    vector<bool> circlesCovered(N, false);

    // Sort indices by radius descending
    vector<int> idxs(N);
    for (int i = 0; i < N; ++i) idxs[i] = i;
    sort(idxs.begin(), idxs.end(), [&](int a, int b){ return circles[a].r > circles[b].r; });

    for (int id : idxs) {
        if (totalSegments + 4 > S) break;
        if (circlesCovered[id]) continue;

        vector<Point> rect = rectangleForCircle(circles[id], 1.02);

        // Check whether this rectangle would intersect any circle (besides those fully contained)
        bool bad = false;
        for (int j = 0; j < N; ++j) {
            if (j == id) continue;
            if (rectIntersectsCircle(rect, circles[j])) {
                bad = true;
                break;
            }
        }

        if (bad) continue;

        // Accept rectangle: mark all circles fully contained by it as covered
        double minX = rect[0].x, minY = rect[0].y, maxX = rect[2].x, maxY = rect[2].y;
        for (int j = 0; j < N; ++j) {
            if (circlesCovered[j]) continue;
            if (circles[j].x - circles[j].r >= minX - 1e-6 && circles[j].x + circles[j].r <= maxX + 1e-6 &&
                circles[j].y - circles[j].r >= minY - 1e-6 && circles[j].y + circles[j].r <= maxY + 1e-6) {
                circlesCovered[j] = true;
            }
        }

        polygons.push_back(rect);
        totalSegments += 4;
    }

    // For remaining circles, fall back to clustering + hulls using remaining segments
    vector<Circle> remainingCircles;
    for (int i = 0; i < N; ++i) if (!circlesCovered[i]) remainingCircles.push_back(circles[i]);

    if (!remainingCircles.empty()) {
        // Try to create one polygon for all remaining if segments permit
        int remSeg = S - totalSegments;
        if (remSeg < 4) {
            // not enough segments: expand last rectangle to cover all (fallback to single large rectangle)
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
            return 0;
        } else {
            vector<Point> fallback = createPolygonForCircles(remainingCircles, remSeg);
            if (fallback.size() >= 3 && totalSegments + (int)fallback.size() <= S) {
                polygons.push_back(fallback);
                totalSegments += fallback.size();
            } else {
                // Can't create valid fallback, use single rectangle covering all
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
                return 0;
            }
        }
    }

    // Output polygons
    cout << fixed << setprecision(1);
    for (const auto& poly : polygons) {
        for (int i = 0; i < poly.size(); i++) {
            if (i > 0) cout << ";";
            cout << poly[i].x << "," << poly[i].y;
        }
        cout << endl;
    }

    return 0;
}
