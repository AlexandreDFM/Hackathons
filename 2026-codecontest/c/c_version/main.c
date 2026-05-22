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

// We'll implement a simple greedy C solution: allocate small axis-aligned rectangles (4-segment)
// around largest circles first, then a bounding rectangle fallback.

typedef struct {
    double x, y, r;
    int id;
} Circle;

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
    double **polys = NULL; // store polygons as flat arrays: [len, x1,y1, x2,y2,...]
    int poly_count = 0;
    int total_segments = 0;

    // create index array sorted by radius desc
    int *idx = (int*)malloc(sizeof(int) * N);
    for (int i = 0; i < N; ++i) idx[i] = i;
    for (int i = 0; i < N; ++i) {
        for (int j = i+1; j < N; ++j) {
            if (circles[idx[j]].r > circles[idx[i]].r) {
                int t = idx[i]; idx[i] = idx[j]; idx[j] = t;
            }
        }
    }

    for (int k = 0; k < N; ++k) {
        if (total_segments + 4 > S) break;
        int id = idx[k];
        if (covered[id]) continue;

        double margin = 1.05 * circles[id].r;
        double minX = circles[id].x - margin;
        double maxX = circles[id].x + margin;
        double minY = circles[id].y - margin;
        double maxY = circles[id].y + margin;

        // check intersection with other circles (we allow those fully contained)
        int bad = 0;
        for (int j = 0; j < N; ++j) {
            if (j == id) continue;
            double cx = circles[j].x;
            double cy = circles[j].y;
            double r = circles[j].r;
            // closest point
            double px = cx;
            if (px < minX) px = minX; if (px > maxX) px = maxX;
            double py = cy;
            if (py < minY) py = minY; if (py > maxY) py = maxY;
            double dx = cx - px;
            double dy = cy - py;
            double d = sqrt(dx*dx + dy*dy);
            if (!(cx - r >= minX - 1e-6 && cx + r <= maxX + 1e-6 && cy - r >= minY - 1e-6 && cy + r <= maxY + 1e-6)) {
                if (d < r - 1e-6) { bad = 1; break; }
            }
        }
        if (bad) continue;

        // accept rectangle
        double *arr = (double*)malloc(sizeof(double) * (1 + 8));
        int len = 4;
        arr[0] = (double)len;
        arr[1] = minX; arr[2] = minY;
        arr[3] = minX; arr[4] = maxY;
        arr[5] = maxX; arr[6] = maxY;
        arr[7] = maxX; arr[8] = minY;

        polys = (double**)realloc(polys, sizeof(double*) * (poly_count+1));
        polys[poly_count] = arr;
        poly_count++;
        total_segments += 4;

        // mark fully contained circles
        for (int j = 0; j < N; ++j) {
            if (covered[j]) continue;
            if (circles[j].x - circles[j].r >= minX - 1e-6 && circles[j].x + circles[j].r <= maxX + 1e-6 &&
                circles[j].y - circles[j].r >= minY - 1e-6 && circles[j].y + circles[j].r <= maxY + 1e-6) {
                covered[j] = 1;
            }
        }
    }

    // remaining uncovered circles
    int rem = 0; for (int i = 0; i < N; ++i) if (!covered[i]) rem++;

    if (rem > 0 || poly_count == 0) {
        // fallback: single rectangle covering ALL circles (to ensure nothing is missed)
        double minX = DBL_MAX, maxX = -DBL_MAX, minY = DBL_MAX, maxY = -DBL_MAX;
        for (int i = 0; i < N; ++i) {
            minX = fmin(minX, circles[i].x - circles[i].r);
            maxX = fmax(maxX, circles[i].x + circles[i].r);
            minY = fmin(minY, circles[i].y - circles[i].r);
            maxY = fmax(maxY, circles[i].y + circles[i].r);
        }
        printf("%.1f,%.1f;%.1f,%.1f;%.1f,%.1f;%.1f,%.1f\n", minX, minY, minX, maxY, maxX, maxY, maxX, minY);
    } else {
        // output accepted polygons
        for (int p = 0; p < poly_count; ++p) {
            double *a = polys[p];
            int len = (int)a[0];
            for (int i = 0; i < len; ++i) {
                if (i) printf(";");
                printf("%.1f,%.1f", a[1 + 2*i], a[1 + 2*i + 1]);
            }
            printf("\n");
        }
    }

    // cleanup
    for (int p = 0; p < poly_count; ++p) free(polys[p]);
    free(polys);
    free(idx);
    free(covered);
    free(circles);
    return 0;
}
