/*******
* Read input from STDIN
* Use: printf(...) or fprintf( stdout, ...) to output your result to stdout.
* Use: fprintf(stderr, ...);  to output debugging information to stderr.
* ***/
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <float.h>
#include "libisograd.h"

#define PI 3.14159265358979323846

typedef struct {
    double x, y, r;
    int id;
} Circle;

typedef struct {
    double x, y;
} Point;

double cross(Point o, Point a, Point b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

// Simplified convex hull - just use bounding box to avoid complexity
int convex_hull(Point *points, int n, Point *hull) {
    if (n == 0) return 0;

    // Find bounding box
    double minX = points[0].x, maxX = points[0].x;
    double minY = points[0].y, maxY = points[0].y;

    for (int i = 1; i < n; i++) {
        if (points[i].x < minX) minX = points[i].x;
        if (points[i].x > maxX) maxX = points[i].x;
        if (points[i].y < minY) minY = points[i].y;
        if (points[i].y > maxY) maxY = points[i].y;
    }

    // Return 4-point rectangle
    hull[0].x = minX; hull[0].y = minY;
    hull[1].x = minX; hull[1].y = maxY;
    hull[2].x = maxX; hull[2].y = maxY;
    hull[3].x = maxX; hull[3].y = minY;

    return 4;
}

// Fast comparison for qsort
int compare_circles(const void *a, const void *b) {
    Circle *c1 = (Circle*)a;
    Circle *c2 = (Circle*)b;
    if (c2->r > c1->r) return 1;
    if (c2->r < c1->r) return -1;
    return 0;
}

int main() {
    int N, S;
    if (scanf("%d %d", &N, &S) != 2) return 0;

    Circle *circles = (Circle*)malloc(sizeof(Circle) * N);
    for (int i = 0; i < N; ++i) {
        if (scanf("%lf %lf %lf", &circles[i].x, &circles[i].y, &circles[i].r) != 3) {
            fprintf(stderr, "Error: failed to read circle %d\n", i);
            free(circles);
            return 0;
        }
        circles[i].id = i;
    }

    if (N == 0) {
        free(circles);
        return 0;
    }

    int *covered = (int*)calloc(N, sizeof(int));
    int total_segments = 0;

    // Sort circles by radius descending using qsort
    qsort(circles, N, sizeof(Circle), compare_circles);

    typedef struct {
        Point *points;
        int count;
    } Polygon;

    Polygon *polygons = NULL;
    int poly_count = 0;

    // Greedy phase: allocate rectangles to large isolated circles
    for (int k = 0; k < N && total_segments + 4 <= S; ++k) {
        if (covered[k]) continue;

        // Check if this circle is isolated
        int has_nearby = 0;
        for (int j = 0; j < N; ++j) {
            if (j == k) continue;
            double dx = circles[k].x - circles[j].x;
            double dy = circles[k].y - circles[j].y;
            double dist = sqrt(dx*dx + dy*dy);
            if (dist < circles[k].r + circles[j].r + 5.0) {
                has_nearby = 1;
                break;
            }
        }

        if (!has_nearby && circles[k].r > 5) {
            // Isolated large circle: use tight rectangle
            double margin = 1.01 * circles[k].r;
            Point *rect = (Point*)malloc(sizeof(Point) * 4);
            rect[0].x = circles[k].x - margin; rect[0].y = circles[k].y - margin;
            rect[1].x = circles[k].x - margin; rect[1].y = circles[k].y + margin;
            rect[2].x = circles[k].x + margin; rect[2].y = circles[k].y + margin;
            rect[3].x = circles[k].x + margin; rect[3].y = circles[k].y - margin;

            polygons = (Polygon*)realloc(polygons, sizeof(Polygon) * (poly_count + 1));
            polygons[poly_count].points = rect;
            polygons[poly_count].count = 4;
            poly_count++;
            total_segments += 4;
            covered[k] = 1;
        }
    }

    // For remaining circles: create one convex hull covering all
    int rem = 0;
    for (int i = 0; i < N; ++i) if (!covered[i]) rem++;

    if (rem > 0) {
        int remaining_segs = S - total_segments;

        if (remaining_segs >= 4) {
            // Create bounding box for ONLY remaining uncovered circles
            double minX = DBL_MAX, maxX = -DBL_MAX, minY = DBL_MAX, maxY = -DBL_MAX;

            for (int i = 0; i < N; ++i) {
                if (covered[i]) continue;  // ONLY uncovered circles
                // Sample points around circle with small margin
                double margin = 1.02;
                minX = fmin(minX, circles[i].x - circles[i].r * margin);
                maxX = fmax(maxX, circles[i].x + circles[i].r * margin);
                minY = fmin(minY, circles[i].y - circles[i].r * margin);
                maxY = fmax(maxY, circles[i].y + circles[i].r * margin);
            }

            Point *rect = (Point*)malloc(sizeof(Point) * 4);
            rect[0].x = minX; rect[0].y = minY;
            rect[1].x = minX; rect[1].y = maxY;
            rect[2].x = maxX; rect[2].y = maxY;
            rect[3].x = maxX; rect[3].y = minY;

            polygons = (Polygon*)realloc(polygons, sizeof(Polygon) * (poly_count + 1));
            polygons[poly_count].points = rect;
            polygons[poly_count].count = 4;
            poly_count++;
        } else {
            // Not enough segments: single bounding box for ALL circles (no separate polygons possible)
            double minX = DBL_MAX, maxX = -DBL_MAX, minY = DBL_MAX, maxY = -DBL_MAX;
            for (int i = 0; i < N; ++i) {
                minX = fmin(minX, circles[i].x - circles[i].r);
                maxX = fmax(maxX, circles[i].x + circles[i].r);
                minY = fmin(minY, circles[i].y - circles[i].r);
                maxY = fmax(maxY, circles[i].y + circles[i].r);
            }
            printf("%.1f,%.1f;%.1f,%.1f;%.1f,%.1f;%.1f,%.1f\n", minX, minY, minX, maxY, maxX, maxY, maxX, minY);

            // cleanup
            for (int p = 0; p < poly_count; ++p) free(polygons[p].points);
            free(polygons);
            free(covered);
            free(circles);
            return 0;
        }
    } else if (poly_count == 0) {
        // No uncovered circles and no polygons created yet: shouldn't happen but handle it
        double minX = DBL_MAX, maxX = -DBL_MAX, minY = DBL_MAX, maxY = -DBL_MAX;
        for (int i = 0; i < N; ++i) {
            minX = fmin(minX, circles[i].x - circles[i].r);
            maxX = fmax(maxX, circles[i].x + circles[i].r);
            minY = fmin(minY, circles[i].y - circles[i].r);
            maxY = fmax(maxY, circles[i].y + circles[i].r);
        }
        printf("%.1f,%.1f;%.1f,%.1f;%.1f,%.1f;%.1f,%.1f\n", minX, minY, minX, maxY, maxX, maxY, maxX, minY);
        free(covered);
        free(circles);
        return 0;
    }

    // Output all polygons
    for (int p = 0; p < poly_count; ++p) {
        for (int i = 0; i < polygons[p].count; ++i) {
            if (i) printf(";");
            printf("%.1f,%.1f", polygons[p].points[i].x, polygons[p].points[i].y);
        }
        printf("\n");
    }

    // cleanup
    for (int p = 0; p < poly_count; ++p) free(polygons[p].points);
    free(polygons);
    free(covered);
    free(circles);
    return 0;
}
