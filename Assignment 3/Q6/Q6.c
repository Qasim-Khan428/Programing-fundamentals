
//programmer:Muhammad Qasim Khan
//class:BDS-1A
//roll no:26k-2529
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAYS 16   /* most ways we remember for one number */

/* One entry in the heap: the sum and the two numbers that make it */
typedef struct {
    unsigned long long sum;
    unsigned long long a, b;
} Pair;

/* A heap stored in a dynamic array */
typedef struct {
    Pair *data;
    size_t size;
    size_t capacity;
} Heap;

/* Make an entry for a^3 + b^3 */
Pair make_pair(unsigned long long a, unsigned long long b) {
    Pair p;
    p.a = a;
    p.b = b;
    p.sum = a * a * a + b * b * b;
    return p;
}

/* Add an entry to the heap (grow the array if it is full) */
void heap_push(Heap *h, Pair p) {
    if (h->size == h->capacity) {
        h->capacity = (h->capacity == 0) ? 16 : h->capacity * 2;
        h->data = (Pair *)realloc(h->data, h->capacity * sizeof(Pair));
        if (h->data == NULL) {
            printf("Error: out of memory.\n");
            exit(1);
        }
    }

    /* Put it at the end, then move it up while it is smaller than its parent */
    size_t i = h->size++;
    h->data[i] = p;
    while (i > 0) {
        size_t parent = (i - 1) / 2;
        if (h->data[parent].sum <= h->data[i].sum) break;
        Pair tmp = h->data[parent];
        h->data[parent] = h->data[i];
        h->data[i] = tmp;
        i = parent;
    }
}

/* Remove and return the smallest entry */
Pair heap_pop(Heap *h) {
    Pair top = h->data[0];
    h->data[0] = h->data[--h->size];

    /* Move the new root down until the heap rule holds again */
    size_t i = 0;
    while (1) {
        size_t left = 2 * i + 1;
        size_t right = 2 * i + 2;
        size_t smallest = i;
        if (left < h->size && h->data[left].sum < h->data[smallest].sum) smallest = left;
        if (right < h->size && h->data[right].sum < h->data[smallest].sum) smallest = right;
        if (smallest == i) break;
        Pair tmp = h->data[smallest];
        h->data[smallest] = h->data[i];
        h->data[i] = tmp;
        i = smallest;
    }
    return top;
}

/* After taking out (a,b), add the next pairs it leads to:
   (a, b+1) always, and (a+1, a+1) when a == b . */
void expand(Heap *h, Pair p) {
    heap_push(h, make_pair(p.a, p.b + 1));
    if (p.a == p.b) {
        heap_push(h, make_pair(p.a + 1, p.a + 1));
    }
}

int main(int argc, char *argv[]) {

    /* Check the command-line argument */
    if (argc != 2) {
        printf("Error: expected exactly one argument.\n");
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }

    char *end;
    long n = strtol(argv[1], &end, 10);
    if (*end != '\0' || n < 1) {
        printf("Error: N must be an integer >= 1.\n");
        return 1;
    }

    /*Start the heap with the first pair 1^3 + 1^3 */
    Heap heap = {NULL, 0, 0};
    heap_push(&heap, make_pair(1, 1));

    long found = 0;

    /* Keep going until N taxicab numbers have been printed */
    while (found < n) {

        Pair group[MAX_WAYS];   /* all pairs that give the same sum */
        int count = 0;

        /* Take the smallest sum */
        Pair first = heap_pop(&heap);
        expand(&heap, first);
        group[count++] = first;

        /* Take every other pair with exactly the same sum */
        while (heap.size > 0 && heap.data[0].sum == first.sum) {
            Pair p = heap_pop(&heap);
            expand(&heap, p);
            if (count < MAX_WAYS) {
                group[count++] = p;
            }
        }

        /* Two or more ways means we found a taxicab number */
        if (count >= 2) {
            found++;

            /* Sort the pairs by a (small insertion sort) so output is tidy */
            for (int i = 1; i < count; i++) {
                Pair key = group[i];
                int j = i - 1;
                while (j >= 0 && group[j].a > key.a) {
                    group[j + 1] = group[j];
                    j--;
                }
                group[j + 1] = key;
            }

            printf("%ld. %llu", found, first.sum);
            for (int i = 0; i < count; i++) {
                printf(" = %llu^3 + %llu^3", group[i].a, group[i].b);
            }
            printf("\n");
        }
    }

    /* Free the heap */
    free(heap.data);
    return 0;
}
