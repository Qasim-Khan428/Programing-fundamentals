
//programmer:Muhammad Qasim Khan
//class:BDS-1A
//roll no:26k-2529
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Shape type tags */
#define TYPE_DOT       0
#define TYPE_LINE      1
#define TYPE_TRIANGLE  2
#define TYPE_SQUARE    3
#define TYPE_RECTANGLE 4

/* Property types we can ask for */
#define PROP_AREA      0
#define PROP_PERIMETER 1   /* length for a Line */
#define PROP_DISTANCE  2   /* distance from origin (0,0) to the shape's reference point */

/* ---------- Shape structs (type is ALWAYS the first member) ---------- */
typedef struct { int type; float x, y; } Dot;
typedef struct { int type; float x1, y1, x2, y2; } Line;
typedef struct { int type; float x1, y1, x2, y2, x3, y3; } Triangle;
typedef struct { int type; float x, y, side; } Square;            /* (x,y) = bottom-left corner */
typedef struct { int type; float x, y, width, height; } Rectangle; /* (x,y) = bottom-left corner */

/* Distance between two points */
float distance(float x1, float y1, float x2, float y2) {
    return sqrtf((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

/* Generic function: works for any shape through a void pointer.
   Reference point for "distance from origin":
   Dot = the point, Line = midpoint, Triangle = centroid,
   Square/Rectangle = centre. */
float calculateProperty(void *shapePtr, int propertyType) {

    /* Read the first int of the struct to learn the shape type */
    int type = *(int *)shapePtr;

    switch (type) {

    case TYPE_DOT: {
        Dot *d = (Dot *)shapePtr;
        if (propertyType == PROP_AREA)      return 0.0f;
        if (propertyType == PROP_PERIMETER) return 0.0f;
        return distance(d->x, d->y, 0, 0);
    }

    case TYPE_LINE: {
        Line *l = (Line *)shapePtr;
        if (propertyType == PROP_AREA)      return 0.0f;
        if (propertyType == PROP_PERIMETER) return distance(l->x1, l->y1, l->x2, l->y2);
        return distance((l->x1 + l->x2) / 2, (l->y1 + l->y2) / 2, 0, 0);
    }

    case TYPE_TRIANGLE: {
        Triangle *t = (Triangle *)shapePtr;
        if (propertyType == PROP_AREA) {
            return fabsf(t->x1 * (t->y2 - t->y3) +
                         t->x2 * (t->y3 - t->y1) +
                         t->x3 * (t->y1 - t->y2)) / 2.0f;
        }
        if (propertyType == PROP_PERIMETER) {
            return distance(t->x1, t->y1, t->x2, t->y2) +
                   distance(t->x2, t->y2, t->x3, t->y3) +
                   distance(t->x3, t->y3, t->x1, t->y1);
        }
        return distance((t->x1 + t->x2 + t->x3) / 3,
                        (t->y1 + t->y2 + t->y3) / 3, 0, 0);
    }

    case TYPE_SQUARE: {
        Square *s = (Square *)shapePtr;
        if (propertyType == PROP_AREA)      return s->side * s->side;
        if (propertyType == PROP_PERIMETER) return 4 * s->side;
        return distance(s->x + s->side / 2, s->y + s->side / 2, 0, 0);
    }

    case TYPE_RECTANGLE: {
        Rectangle *r = (Rectangle *)shapePtr;
        if (propertyType == PROP_AREA)      return r->width * r->height;
        if (propertyType == PROP_PERIMETER) return 2 * (r->width + r->height);
        return distance(r->x + r->width / 2, r->y + r->height / 2, 0, 0);
    }

    default:
        return -1.0f;   /* unknown shape */
    }
}

/* Name of a shape, for printing */
const char *shapeName(int type) {
    switch (type) {
    case TYPE_DOT:       return "Dot";
    case TYPE_LINE:      return "Line";
    case TYPE_TRIANGLE:  return "Triangle";
    case TYPE_SQUARE:    return "Square";
    case TYPE_RECTANGLE: return "Rectangle";
    default:             return "Unknown";
    }
}

int main(void) {
    const int COUNT = 5;
    void *shapes[5];   /* array of void* : each can point to a different shape */

    /* Dynamically allocate one of each shape and fill it in */
    Dot *d = (Dot *)malloc(sizeof(Dot));
    d->type = TYPE_DOT; d->x = 3; d->y = 4;
    shapes[0] = d;

    Line *l = (Line *)malloc(sizeof(Line));
    l->type = TYPE_LINE; l->x1 = 0; l->y1 = 0; l->x2 = 6; l->y2 = 8;
    shapes[1] = l;

    Triangle *t = (Triangle *)malloc(sizeof(Triangle));
    t->type = TYPE_TRIANGLE; t->x1 = 0; t->y1 = 0; t->x2 = 4; t->y2 = 0; t->x3 = 0; t->y3 = 3;
    shapes[2] = t;

    Square *s = (Square *)malloc(sizeof(Square));
    s->type = TYPE_SQUARE; s->x = 1; s->y = 1; s->side = 5;
    shapes[3] = s;

    Rectangle *r = (Rectangle *)malloc(sizeof(Rectangle));
    r->type = TYPE_RECTANGLE; r->x = 2; r->y = 2; r->width = 6; r->height = 4;
    shapes[4] = r;

    /* Print the properties of every shape using the same generic function */
    for (int i = 0; i < COUNT; i++) {
        int type = *(int *)shapes[i];
        printf("%-9s (type %d): Area = %.2f, Perimeter/Length = %.2f, Distance from origin = %.2f\n",
               shapeName(type), type,
               calculateProperty(shapes[i], PROP_AREA),
               calculateProperty(shapes[i], PROP_PERIMETER),
               calculateProperty(shapes[i], PROP_DISTANCE));
    }

    /* Free every shape */
    for (int i = 0; i < COUNT; i++) {
        free(shapes[i]);
    }

    return 0;
}
