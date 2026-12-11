//programmer:Muhammad Qasim Khan
//class:BDS-1A
//roll no:26k-2529

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Property types for calculateProperty */
#define PROP_AREA      0
#define PROP_PERIMETER 1   /* length for a Line */
#define PROP_DISTANCE  2

/* Structs from the polymorphic toolkit (type is always the first member) */
typedef struct {
    int type;        /* always 0 for Dot */
    double x;
    double y;
} Dot;

typedef struct {
    int type;        /* always 1 for Line */
    double x1, y1;
    double x2, y2;
} Line;

/* Generic function from the toolkit, reduced to the two shapes used here */
float calculateProperty(void *shapePtr, int propertyType) {
    int type = *(int *)shapePtr;

    if (type == 0) {                       /* Dot */
        Dot *d = (Dot *)shapePtr;
        if (propertyType == PROP_DISTANCE) return (float)sqrt(d->x * d->x + d->y * d->y);
        return 0.0f;                       /* a dot has no area or length */
    }

    if (type == 1) {                       /* Line */
        Line *l = (Line *)shapePtr;
        double dx = l->x2 - l->x1;
        double dy = l->y2 - l->y1;
        if (propertyType == PROP_PERIMETER) return (float)sqrt(dx * dx + dy * dy);
        if (propertyType == PROP_DISTANCE) {
            double mx = (l->x1 + l->x2) / 2;
            double my = (l->y1 + l->y2) / 2;
            return (float)sqrt(mx * mx + my * my);
        }
        return 0.0f;                       /* a line has no area */
    }

    return -1.0f;                          /* unknown shape */
}

/* Compare two dots: by x first, then by y (used by qsort) */
int compare_dots(const void *p, const void *q) {
    const Dot *a = (const Dot *)p;
    const Dot *b = (const Dot *)q;
    if (a->x < b->x) return -1;
    if (a->x > b->x) return 1;
    if (a->y < b->y) return -1;
    if (a->y > b->y) return 1;
    return 0;
}

/* Cross product of (a - o) and (b - o).
   > 0 means a left turn, < 0 a right turn, 0 means in a straight line. */
double cross(Dot o, Dot a, Dot b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

/* Returns a new array of Line structs (the hull edges, counter-clockwise).
   The caller must free it. */
Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount) {

    /* Work on a sorted copy so the input array stays unchanged */
    Dot *sorted = (Dot *)malloc(n * sizeof(Dot));
    for (int i = 0; i < n; i++) sorted[i] = points[i];
    qsort(sorted, n, sizeof(Dot), compare_dots);

    /* hull can hold at most 2n points while building */
    Dot *hull = (Dot *)malloc(2 * n * sizeof(Dot));
    int k = 0;

    /* Lower hull: left to right, drop points that do not turn left */
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cross(hull[k - 2], hull[k - 1], sorted[i]) <= 0) k--;
        hull[k++] = sorted[i];
    }

    /* Upper hull: right to left */
    int lower_size = k + 1;
    for (int i = n - 2; i >= 0; i--) {
        while (k >= lower_size && cross(hull[k - 2], hull[k - 1], sorted[i]) <= 0) k--;
        hull[k++] = sorted[i];
    }

    int h = k - 1;   /* last point is the same as the first, so ignore it */

    /* Number of edges: a polygon has h edges, a segment (h == 2) has 1 */
    int edges;
    if (h >= 3) edges = h;
    else if (h == 2) edges = 1;
    else edges = 0;

    Line *result = (Line *)malloc((edges > 0 ? edges : 1) * sizeof(Line));
    for (int i = 0; i < edges; i++) {
        Dot a = hull[i];
        Dot b = hull[(i + 1) % h];
        result[i].type = 1;           /* every hull edge is tagged as a Line */
        result[i].x1 = a.x;
        result[i].y1 = a.y;
        result[i].x2 = b.x;
        result[i].y2 = b.y;
    }

    *hullEdgeCount = edges;
    free(sorted);
    free(hull);
    return result;
}

int main(int argc, char *argv[]) {

    /* Open the points file (default POINTS.TXT) */
    const char *filename = "POINTS.TXT";
    if (argc == 2) {
        filename = argv[1];
    }
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'.\n", filename);
        return 1;
    }

    /* Read N */
    int n;
    if (fscanf(fp, "%d", &n) != 1 || n < 3) {
        printf("Error: N must be an integer >= 3.\n");
        fclose(fp);
        return 1;
    }

    /* Allocate the array of Dots and read "x,y" pairs */
    Dot *points = (Dot *)malloc(n * sizeof(Dot));
    for (int i = 0; i < n; i++) {
        points[i].type = 0;     /* every Dot has type 0 */
        if (fscanf(fp, " %lf , %lf", &points[i].x, &points[i].y) != 2) {
            printf("Error: could not read point %d.\n", i + 1);
            free(points);
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);

    /*  Compute the hull */
    int edgeCount = 0;
    Line *edges = computeConvexHull(points, n, &edgeCount);

    /*Print each edge and its length using calculateProperty */
    printf("Convex hull has %d edges:\n", edgeCount);
    float perimeter = 0.0f;
    for (int i = 0; i < edgeCount; i++) {
        float length = calculateProperty(&edges[i], PROP_PERIMETER);
        perimeter += length;
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f)  length = %.4f\n",
               i + 1, edges[i].x1, edges[i].y1, edges[i].x2, edges[i].y2, length);
    }
    printf("Total perimeter = %.4f\n", perimeter);

    /* Free everything */
    free(points);
    free(edges);
    return 0;
}
