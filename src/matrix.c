#include "mathlib/matrix.h"
#include <stdlib.h>
#include <string.h>
#ifdef USE_BLAS
#include <cblas.h>
#include <lapacke.h>
#endif

Matrix* matrix_create(int rows, int cols) {
    Matrix *m = (Matrix*)malloc(sizeof(Matrix));
    m->rows = rows;
    m->cols = cols;
    m->data = (double*)calloc(rows * cols, sizeof(double));
    return m;
}

void matrix_destroy(Matrix *m) {
    if (m) {
        free(m->data);
        free(m);
    }
}

void matrix_multiply(const Matrix *a, const Matrix *b, Matrix *result) {
#ifdef USE_BLAS
    cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans,
                a->rows, b->cols, a->cols,
                1.0, a->data, a->cols,
                b->data, b->cols,
                0.0, result->data, result->cols);
#else
    for (int i = 0; i < a->rows; i++) {
        for (int j = 0; j < b->cols; j++) {
            double sum = 0.0;
            for (int k = 0; k < a->cols; k++) {
                sum += a->data[i * a->cols + k] * b->data[k * b->cols + j];
            }
            result->data[i * result->cols + j] = sum;
        }
    }
#endif
}

void matrix_transpose(const Matrix *m, Matrix *result) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) {
            result->data[j * result->cols + i] = m->data[i * m->cols + j];
        }
    }
}

double matrix_determinant(const Matrix *m) {
    if (m->rows != m->cols) return 0.0;

    int n = m->rows;
    double *a = (double*)malloc(n * n * sizeof(double));
    memcpy(a, m->data, n * n * sizeof(double));

#ifdef USE_BLAS
    int *ipiv = (int*)malloc(n * sizeof(int));
    int info = LAPACKE_dgetrf(LAPACK_ROW_MAJOR, n, n, a, n, ipiv);

    double det = 1.0;
    if (info == 0) {
        for (int i = 0; i < n; i++) {
            det *= a[i * n + i];
            if (ipiv[i] != i + 1) det *= -1.0;
        }
    }
    free(ipiv);
#else
    double det = 1.0;
    for (int i = 0; i < n; i++) {
        int pivot = i;
        for (int j = i + 1; j < n; j++) {
            if (a[j * n + i] > a[pivot * n + i]) pivot = j;
        }
        if (pivot != i) {
            for (int j = 0; j < n; j++) {
                double tmp = a[i * n + j];
                a[i * n + j] = a[pivot * n + j];
                a[pivot * n + j] = tmp;
            }
            det *= -1.0;
        }
        det *= a[i * n + i];
        for (int j = i + 1; j < n; j++) {
            double factor = a[j * n + i] / a[i * n + i];
            for (int k = i; k < n; k++) {
                a[j * n + k] -= factor * a[i * n + k];
            }
        }
    }
#endif

    free(a);
    return det;
}
