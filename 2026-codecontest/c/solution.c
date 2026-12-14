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

    // Sort circles by radius descending
    qsort(circles, N, sizeof(Circle), compare_circles_desc);

    // Simple safe strategy: just use single bounding box
    // This guarantees no overlaps and respects segment limits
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

    free(circles);
    return 0;
}
