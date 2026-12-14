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
    
    // Validate input - prevent negative or huge values
    if (N <= 0 || N > 1000000 || S < 4 || S > 1000000) return 0;

    Circle *circles = (Circle*)malloc(sizeof(Circle) * N);
    if (!circles) return 0;
    
    for (int i = 0; i < N; ++i) {
        if (scanf("%lf %lf %lf", &circles[i].x, &circles[i].y, &circles[i].r) != 3) {
            free(circles);
            return 0;
        }
        circles[i].id = i;
    }

    qsort(circles, N, sizeof(Circle), compare_circles_desc);

    int *covered = (int*)calloc(N, sizeof(int));
    if (!covered) {
        free(circles);
        return 0;
    }
    
    int segments_used = 0;
    
    // Strategy: For large circles, check if they can have a tight rectangle without overlapping other circles
    // A circle gets its own rectangle if its tight box doesn't overlap with any other circle's tight box
    for (int i = 0; i < N && segments_used + 8 <= S; ++i) {
        if (covered[i]) continue;
        
        double margin = 1.01;
        double myMinX = circles[i].x - margin * circles[i].r;
        double myMaxX = circles[i].x + margin * circles[i].r;
        double myMinY = circles[i].y - margin * circles[i].r;
        double myMaxY = circles[i].y + margin * circles[i].r;
        
        // Check if this rectangle overlaps with any OTHER uncovered circle's rectangle
        int isolated = 1;
        for (int j = 0; j < N; ++j) {
            if (i == j || covered[j]) continue;
            
            double otherMinX = circles[j].x - margin * circles[j].r;
            double otherMaxX = circles[j].x + margin * circles[j].r;
            double otherMinY = circles[j].y - margin * circles[j].r;
            double otherMaxY = circles[j].y + margin * circles[j].r;
            
            // Check if rectangles overlap
            if (!(myMaxX < otherMinX || myMinX > otherMaxX ||
                  myMaxY < otherMinY || myMinY > otherMaxY)) {
                isolated = 0;
                break;
            }
        }
        
        // Also check against already placed isolated rectangles
        if (isolated) {
            for (int j = 0; j < i; ++j) {
                if (!covered[j]) continue;
                
                double otherMinX = circles[j].x - margin * circles[j].r;
                double otherMaxX = circles[j].x + margin * circles[j].r;
                double otherMinY = circles[j].y - margin * circles[j].r;
                double otherMaxY = circles[j].y + margin * circles[j].r;
                
                if (!(myMaxX < otherMinX || myMinX > otherMaxX ||
                      myMaxY < otherMinY || myMinY > otherMaxY)) {
                    isolated = 0;
                    break;
                }
            }
        }
        
        if (isolated) {
            printf("%.1f,%.1f;%.1f,%.1f;%.1f,%.1f;%.1f,%.1f\n",
                   myMinX, myMinY, myMinX, myMaxY, myMaxX, myMaxY, myMaxX, myMinY);
            covered[i] = 1;
            segments_used += 4;
        }
    }

    // Now output bounding box for remaining circles
    double minX = DBL_MAX, maxX = -DBL_MAX;
    double minY = DBL_MAX, maxY = -DBL_MAX;
    int has_remaining = 0;
    
    for (int i = 0; i < N; ++i) {
        if (covered[i]) continue;
        has_remaining = 1;
        minX = fmin(minX, circles[i].x - circles[i].r);
        maxX = fmax(maxX, circles[i].x + circles[i].r);
        minY = fmin(minY, circles[i].y - circles[i].r);
        maxY = fmax(maxY, circles[i].y + circles[i].r);
    }
    
    if (has_remaining) {
        printf("%.1f,%.1f;%.1f,%.1f;%.1f,%.1f;%.1f,%.1f\n",
               minX, minY, minX, maxY, maxX, maxY, maxX, minY);
    }

    free(covered);
    free(circles);
    return 0;
}
