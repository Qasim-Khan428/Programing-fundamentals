//programmer:Muhammad Qasim Khan
//class:BDS-1A
//roll no:26k-2529

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846



/* 1D FFT in place on an array of size N (N must be a power of 2) */
void fft1D(float *real, float *imag, int N) {
    /* reorder the elements in bit-reversed order */
    int j = 0;
    for (int i = 1; i < N; i++) {
        int bit = N >> 1;
        while (j & bit) {
            j ^= bit;
            bit >>= 1;
        }
        j ^= bit;
        if (i < j) {
            float t = real[i]; real[i] = real[j]; real[j] = t;
            t = imag[i]; imag[i] = imag[j]; imag[j] = t;
        }
    }

    /* combine small FFTs into bigger ones (butterflies) */
    for (int len = 2; len <= N; len <<= 1) {
        double angle = -2.0 * PI / len;
        for (int i = 0; i < N; i += len) {
            for (int k = 0; k < len / 2; k++) {
                double wr = cos(angle * k);
                double wi = sin(angle * k);
                int a = i + k;
                int b = i + k + len / 2;
                double tr = real[b] * wr - imag[b] * wi;
                double ti = real[b] * wi + imag[b] * wr;
                real[b] = (float)(real[a] - tr);
                imag[b] = (float)(imag[a] - ti);
                real[a] = (float)(real[a] + tr);
                imag[a] = (float)(imag[a] + ti);
            }
        }
    }
}

/* 2D FFT on an N x N sheet using the mapped row pointers */
void fft2D(float **real_sheet, float **imag_sheet, int N) {
    /* 1. Apply 1D-FFT along all rows */
    for (int i = 0; i < N; i++) {
        fft1D(real_sheet[i], imag_sheet[i], N);
    }

    /*  Apply 1D-FFT along all columns using temporary arrays */
    float *col_r = (float *)malloc(N * sizeof(float));
    float *col_i = (float *)malloc(N * sizeof(float));
    for (int c = 0; c < N; c++) {
        for (int r = 0; r < N; r++) {          /* copy the column out */
            col_r[r] = real_sheet[r][c];
            col_i[r] = imag_sheet[r][c];
        }
        fft1D(col_r, col_i, N);
        for (int r = 0; r < N; r++) {          /* copy the result back */
            real_sheet[r][c] = col_r[r];
            imag_sheet[r][c] = col_i[r];
        }
    }
    free(col_r);
    free(col_i);
}

/* ---------- Pointer mapping ---------- */

/* Make an N x N x N volume.
   - one continuous 1D block of N*N*N floats  (stored in *block)
   - an array of N sheet pointers
   - for each sheet, an array of N row pointers aimed into the block
   After this you can simply write vol[z][y][x]. */
float ***make_volume(int n, float **block) {
    *block = (float *)calloc((size_t)n * n * n, sizeof(float));

    float ***vol = (float ***)malloc(n * sizeof(float **));
    for (int z = 0; z < n; z++) {
        vol[z] = (float **)malloc(n * sizeof(float *));
        for (int y = 0; y < n; y++) {
            /* row y of sheet z starts at offset (z*n + y)*n in the block */
            vol[z][y] = &(*block)[((size_t)z * n + y) * n];
        }
    }
    return vol;
}

/* Free the sheet/row pointer arrays and then the 1D block */
void free_volume(float ***vol, float *block, int n) {
    for (int z = 0; z < n; z++) {
        free(vol[z]);
    }
    free(vol);
    free(block);
}

int main(int argc, char *argv[]) {

    /* Open the input file (default GRID3D.TXT) */
    const char *filename = "GRID3D.TXT";
    if (argc == 2) {
        filename = argv[1];
    }
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'.\n", filename);
        return 1;
    }

    /* Read N and check it is a power of 2 */
    int n;
    if (fscanf(fp, "%d", &n) != 1 || n <= 0 || (n & (n - 1)) != 0) {
        printf("Error: N must be a positive power of 2.\n");
        fclose(fp);
        return 1;
    }

    /* Allocate the original volume (real and imaginary parts) */
    float *block_r, *block_i;
    float ***real_vol = make_volume(n, &block_r);
    float ***imag_vol = make_volume(n, &block_i);   /* starts as all zeros */

    /*  Read N^3 values. Order in file: sheet by sheet, row by row */
    for (int z = 0; z < n; z++) {
        for (int y = 0; y < n; y++) {
            for (int x = 0; x < n; x++) {
                if (fscanf(fp, "%f", &real_vol[z][y][x]) != 1) {
                    printf("Error: file has fewer than N^3 values.\n");
                    fclose(fp);
                    free_volume(real_vol, block_r, n);
                    free_volume(imag_vol, block_i, n);
                    return 1;
                }
            }
        }
    }
    fclose(fp);

    /*  2D-FFT on every sheet (transforms the last two axes) */
    for (int s = 0; s < n; s++) {
        fft2D(real_vol[s], imag_vol[s], n);
    }

    /* Transpose into a second volume: T[z][y][x] = O[x][y][z]
       After this the original first axis is the last axis (inside the rows),
       so it can be transformed with simple row operations. */
    float *block_tr, *block_ti;
    float ***real_t = make_volume(n, &block_tr);
    float ***imag_t = make_volume(n, &block_ti);

    for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) {
            for (int z = 0; z < n; z++) {
                real_t[z][y][x] = real_vol[x][y][z];
                imag_t[z][y][x] = imag_vol[x][y][z];
            }
        }
    }

    /*  Only one axis is left to transform, and it now lies along
       the rows. So apply a 1D-FFT to every row ("pencil") of every sheet.
       (Using fft2D here would transform an axis a second time.) */
    for (int s = 0; s < n; s++) {
        for (int r = 0; r < n; r++) {
            fft1D(real_t[s][r], imag_t[s][r], n);
        }
    }

    /*  Print the magnitude of the spectrum slice at z = 0 */
    printf("Magnitude of 3D-FFT spectrum, slice z = 0:\n");
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            float re = real_t[0][y][x];
            float im = imag_t[0][y][x];
            printf("%10.4f ", sqrtf(re * re + im * im));
        }
        printf("\n");
    }

    /* Free everything */
    free_volume(real_vol, block_r, n);
    free_volume(imag_vol, block_i, n);
    free_volume(real_t, block_tr, n);
    free_volume(imag_t, block_ti, n);

    return 0;
}
