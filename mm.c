#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 2048
#define N 1024
#define O 4096
#define TILE_SIZE 32


void naive(int A[M][N], int B[N][O], int C[M][O]);
void cache_aware(int A[M][N], int B[N][O], int C[M][O]);
void init(int A[M][N], int B[N][O]);
void clear(int C[M][O]);

int main(){
    static int A[M][N], B[N][O], C_naive[M][O], C_cache[M][O];
    double overhead;
    
    struct timespec start, end;
    init(A, B);

    // naive matrix multiplication
    clear(C_naive);
    clock_gettime(CLOCK_MONOTONIC, &start);
    naive(A, B, C_naive);
    clock_gettime(CLOCK_MONOTONIC, &end);
    overhead = (double) ((end.tv_sec - start.tv_sec) * 1e9 + ((end.tv_nsec - start.tv_nsec)));
    printf("Naive Matrix Multiplication needs %f\n", overhead);

    // cache-aware matrix multiplication
    clear(C_cache);
    clock_gettime(CLOCK_MONOTONIC, &start);
    cache_aware(A, B, C_cache);
    clock_gettime(CLOCK_MONOTONIC, &end);
    overhead = (double) ((end.tv_sec - start.tv_sec) * 1e9 + ((end.tv_nsec - start.tv_nsec)));
    printf("Cache-Aware Matrix Multiplication needs %f\n", overhead);

    // verify results
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < O; j++) {
            if (C_naive[i][j] != C_cache[i][j]) {
                printf("Mismatch at C[%d][%d]: naive = %d, cache-aware", i, j, C_naive[i][j]);
                break;
            }
        }
    }

    return 0;

}

void naive(int A[M][N], int B[N][O], int C[M][O]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < O; j++) {
            C[i][j] = 0; 
            for (int k = 0; k < N; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}


void cache_aware(int A[M][N], int B[N][O], int C[M][O]) {
    for (int i = 0; i < M; i += TILE_SIZE) {
        for (int j = 0; j < O; j += TILE_SIZE) {
            for (int k = 0; k < N; k += TILE_SIZE) {
                for (int ii = i; ii < i + TILE_SIZE && ii < M; ii++) {
                    for (int jj = j; jj < j + TILE_SIZE && jj < O; jj++) {
                        for (int kk = k; kk < k + TILE_SIZE && kk < N; kk++) {
                            C[ii][jj] += A[ii][kk] * B[kk][jj];
                        }
                    }
                }
            }
        }
    }
}

void init(int A[M][N], int B[N][O]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = rand() % 1000; 
        }
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < O; j++) {
            B[i][j] = rand() % 1000; 
        }
    }
}

void clear(int C[M][O]) {
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < O; j++) {
            C[i][j] = 0;
        }
    }
}
