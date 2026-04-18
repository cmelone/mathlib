#ifndef MATHLIB_MATRIX_H
#define MATHLIB_MATRIX_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    double *data;
    int rows;
    int cols;
} Matrix;

Matrix* matrix_create(int rows, int cols);
void matrix_destroy(Matrix *m);
void matrix_multiply(const Matrix *a, const Matrix *b, Matrix *result);
void matrix_transpose(const Matrix *m, Matrix *result);
double matrix_determinant(const Matrix *m);

#ifdef __cplusplus
}
#endif

#endif
