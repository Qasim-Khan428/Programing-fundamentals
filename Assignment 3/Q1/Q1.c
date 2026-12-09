//programmer:Muhammad Qasim Khan
//class:BDS-1A
//roll no:26k-2529
#include <stdio.h>
#include <stdlib.h>

/* Count how many of the 8 neighbours of cell (r, c) are alive */
int count_neighbors(int **grid, int n, int r, int c) {
    int count = 0;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {

            /* Skip the cell itself */
            if (i == 0 && j == 0) {
                continue;
            }

            int nr = r + i;
            int nc = c + j;

            /* Only count neighbours that are inside the grid */
            if (nr >= 0 && nr < n && nc >= 0 && nc < n) {
                count = count + grid[nr][nc];
            }
        }
    }
    return count;
}

/* Fill next_grid using the rules applied to curr_grid */
void next_generation(int **curr, int **next, int n) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {

            int neighbors = count_neighbors(curr, n, r, c);

            if (curr[r][c] == 1) {
                /* Live cell survives with 2 or 3 neighbours, otherwise dies */
                if (neighbors == 2 || neighbors == 3) {
                    next[r][c] = 1;
                } else {
                    next[r][c] = 0;
                }
            } else {
                /* Dead cell becomes alive with exactly 3 neighbours */
                if (neighbors == 3) {
                    next[r][c] = 1;
                } else {
                    next[r][c] = 0;
                }
            }
        }
    }
}

/* Print the grid: # = alive, . = dead */
void print_grid(int **grid, int n, int gen) {
    printf("Generation %d:\n", gen);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 1) {
                printf("# ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main(int argc, char *argv[]) {

    /* ====== Decide where the input comes from.
       - A filename was given  -> read from that file
       - No filename           -> read from the keyboard (stdin) */
    FILE *fp;
    int from_keyboard;

    if (argc == 2) {
        fp = fopen(argv[1], "r");
        if (fp == NULL) {
            printf("Error: could not open file '%s'.\n", argv[1]);
            return 1;
        }
        from_keyboard = 0;
    } else if (argc == 1) {
        fp = stdin;
        from_keyboard = 1;
    } else {
        printf("Error: too many arguments.\n");
        printf("Usage: %s [INPUT.TXT]\n", argv[0]);
        return 1;
    }

    /* ====== Read N and G  */
    int n, g;

    if (from_keyboard) {
        printf("Enter grid size N: ");
    }
    if (fscanf(fp, "%d", &n) != 1 || n <= 0) {
        printf("Error: invalid N.\n");
        return 1;
    }

    if (from_keyboard) {
        printf("Enter number of generations G: ");
    }
    if (fscanf(fp, "%d", &g) != 1 || g < 0) {
        printf("Error: invalid G.\n");
        return 1;
    }

    /* ======Allocate curr_grid dynamically */
    int **curr_grid = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        curr_grid[i] = (int *)malloc(n * sizeof(int));
    }

    /* ======Allocate next_grid dynamically */
    int **next_grid = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        next_grid[i] = (int *)malloc(n * sizeof(int));
    }

    /* ======Read the starting grid */
    if (from_keyboard) {
        printf("Enter the %d x %d grid (0 = dead, 1 = alive), one row per line:\n", n, n);
    }
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (fscanf(fp, "%d", &curr_grid[r][c]) != 1) {
                printf("Error: grid data is incomplete.\n");
                return 1;
            }
        }
    }

    /* ======Close the file (never close the keyboard) */
    if (!from_keyboard) {
        fclose(fp);
    }

    /* ===== Show the starting grid */
    printf("\n");
    print_grid(curr_grid, n, 0);

    /* =====Run G generations */
    for (int gen = 1; gen <= g; gen++) {
        next_generation(curr_grid, next_grid, n);

        /* Swap pointers so next becomes current */
        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;

        print_grid(curr_grid, n, gen);
    }

    /* ====Free all memory */
    for (int i = 0; i < n; i++) {
        free(curr_grid[i]);
    }
    free(curr_grid);

    for (int i = 0; i < n; i++) {
        free(next_grid[i]);
    }
    free(next_grid);

    return 0;
}