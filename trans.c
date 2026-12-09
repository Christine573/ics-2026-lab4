/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int block_row, block_col, i, j;
    int diagonal_value = 0;
    int diagonal_index = 0;
    if (M == 61 && N == 67) {
        for (block_row = 0; block_row < N; block_row += 16) {
            for (block_col = 0; block_col < M; block_col += 16) {
                for (i = block_row; i < block_row + 16 && i < N; i++) {
                    for (j = block_col; j < block_col + 16 && j < M; j++) {
                        B[j][i] = A[i][j];
                    }
                }
            }
        }
        return;
    }
    if (M == 64 && N == 64) {
        int a0, a1, a2, a3, a4, a5, a6, a7;

        for (block_row = 0; block_row < N; block_row += 8) {
            for (block_col = 0; block_col < M; block_col += 8) {

                
                for (i = 0; i < 4; i++) {
                    a0 = A[block_row + i][block_col];
                    a1 = A[block_row + i][block_col + 1];
                    a2 = A[block_row + i][block_col + 2];
                    a3 = A[block_row + i][block_col + 3];
                    a4 = A[block_row + i][block_col + 4];
                    a5 = A[block_row + i][block_col + 5];
                    a6 = A[block_row + i][block_col + 6];
                    a7 = A[block_row + i][block_col + 7];

                    B[block_col][block_row + i] = a0;
                    B[block_col + 1][block_row + i] = a1;
                    B[block_col + 2][block_row + i] = a2;
                    B[block_col + 3][block_row + i] = a3;
                    B[block_col][block_row + i + 4] = a4;
                    B[block_col + 1][block_row + i + 4] = a5;
                    B[block_col + 2][block_row + i + 4] = a6;
                    B[block_col + 3][block_row + i + 4] = a7;
                }

                
                for (j = 0; j < 4; j++) {
                    a0 = B[block_col + j][block_row + 4];
                    a1 = B[block_col + j][block_row + 5];
                    a2 = B[block_col + j][block_row + 6];
                    a3 = B[block_col + j][block_row + 7];

                    a4 = A[block_row + 4][block_col + j];
                    a5 = A[block_row + 5][block_col + j];
                    a6 = A[block_row + 6][block_col + j];
                    a7 = A[block_row + 7][block_col + j];

                    B[block_col + j][block_row + 4] = a4;
                    B[block_col + j][block_row + 5] = a5;
                    B[block_col + j][block_row + 6] = a6;
                    B[block_col + j][block_row + 7] = a7;

                    B[block_col + j + 4][block_row] = a0;
                    B[block_col + j + 4][block_row + 1] = a1;
                    B[block_col + j + 4][block_row + 2] = a2;
                    B[block_col + j + 4][block_row + 3] = a3;
                }

                
                for (i = 4; i < 8; i++) {
                    for (j = 4; j < 8; j++) {
                        B[block_col + j][block_row + i] =
                            A[block_row + i][block_col + j];
                    }
                }
            }
        }
        return;
    }
    for (block_row = 0; block_row < N; block_row += 8) {
        for (block_col = 0; block_col < M; block_col += 8) {
            for (i = block_row; i < block_row + 8 && i < N; i++) {
                for (j = block_col; j < block_col + 8 && j < M; j++) {
                    if (i != j) {
                        B[j][i] = A[i][j];
                    } else {
                        diagonal_value = A[i][j];
                        diagonal_index = i;
                    }
                }

                if (block_row == block_col && i < M) {
                    B[diagonal_index][diagonal_index] = diagonal_value;
                }
            }
        }
    }
}


/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

