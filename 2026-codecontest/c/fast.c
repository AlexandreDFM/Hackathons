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

typedef struct {
    double x, y, r;
    int id;
} Circle;

// Fast comparison for qsort
int compare_circles_desc(const void *a, const void *b) {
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
            free(circles);
            return 0;
        }
        circles[i].id = i;
    }

    if (N == 0) {
        free(circles);
        return 0;
    }

    // Sort circles by radius descending using fast qsort
    qsort(circles, N, sizeof(Circle), compare_circles_desc);

    int *covered = (int*)calloc(N, sizeof(int));
    int total_segments = 0;
    int poly_count = 0;

    // Greedy: assign rectangles to large isolated circles
    for (int i = 0; i < N && total_segments + 4 <= S; ++i) {
        if (covered[i]) continue;

        // Check if isolated (no nearby circles within distance threshold)
        int isolated = 1;
        for (int j = 0; j < N; ++j) {
            if (i == j) continue;
            double dx = circles[i].x - circles[j].x;
            double dy = circles[i].y - circles[j].y;
            double dist = sqrt(dx*dx + dy*dy);
            if (dist < circles[i].r + circles[j].r + 3.0) {
                isolated = 0;
                break;
            }
        }

        if (isolated && circles[i].r >= 3.0) {
            // Use tight rectangle for isolated circle
            double m = 1.01 * circles[i].r;
            printf("%.1f,%.1f;%.1f,%.1f;%.1f,%.1f;%.1f,%.1f\n",
                   circles[i].x - m, circles[i].y - m,
                   circles[i].x - m, circles[i].y + m,
                   circles[i].x + m, circles[i].y + m,
                   circles[i].x + m, circles[i].y - m);
            covered[i] = 1;
            total_segments += 4;
            poly_count++;
        }
    }

    // Check remaining circles
    int rem = 0;
    for (int i = 0; i < N; ++i) if (!covered[i]) rem++;

    if (rem > 0) {
        // Use single bounding box for all remaining circles
        double minX = DBL_MAX, maxX = -DBL_MAX;
        double minY = DBL_MAX, maxY = -DBL_MAX;

        for (int i = 0; i < N; ++i) {
            if (covered[i]) continue;
            minX = fmin(minX, circles[i].x - circles[i].r);
            maxX = fmax(maxX, circles[i].x + circles[i].r);
            minY = fmin(minY, circles[i].y - circles[i].r);
            maxY = fmax(maxY, circles[i].y + circles[i].r);
        }

        printf("%.1f,%.1f;%.1f,%.1f;%.1f,%.1f;%.1f,%.1f\n",
               minX, minY, minX, maxY, maxX, maxY, maxX, minY);
    } else if (poly_count == 0) {
        // No polygons output yet - use single bounding box for all
        double minX = DBL_MAX, maxX = -DBL_MAX;
        double minY = DBL_MAX, maxY = -DBL_MAX;

        for (int i = 0; i < N; ++i) {
            minX = fmin(minX, circles[i].x - circles[i].r);
            maxX = fmax(maxX, circles[i].x + circles[i].r);
            minY = fmin(minY, circles[i].y - circles[i].r);
            maxY = fmax(maxY, circles[i].y + circles[i].r);
        }

        printf("%.1f,%.1f;%.1f,%.1f;%.1f,%.1f;%.1f,%.1f\n",
               minX, minY, minX, maxY, maxX, maxY, maxX, minY);
    }

    free(covered);
    free(circles);
    return 0;
}
