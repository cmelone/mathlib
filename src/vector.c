#include "mathlib/vector.h"
#include <stdlib.h>
#include <math.h>
#ifdef USE_BLAS
#include <cblas.h>
#endif

Vector* vector_create(int size) {
    Vector *v = (Vector*)malloc(sizeof(Vector));
    v->size = size;
    v->data = (double*)calloc(size, sizeof(double));
    return v;
}

void vector_destroy(Vector *v) {
    if (v) {
        free(v->data);
        free(v);
    }
}

double vector_dot(const Vector *a, const Vector *b) {
#ifdef USE_BLAS
    return cblas_ddot(a->size, a->data, 1, b->data, 1);
#else
    double result = 0.0;
    for (int i = 0; i < a->size; i++) {
        result += a->data[i] * b->data[i];
    }
    return result;
#endif
}

void vector_scale(Vector *v, double scalar) {
#ifdef USE_BLAS
    cblas_dscal(v->size, scalar, v->data, 1);
#else
    for (int i = 0; i < v->size; i++) {
        v->data[i] *= scalar;
    }
#endif
}

double vector_norm(const Vector *v) {
#ifdef USE_BLAS
    return cblas_dnrm2(v->size, v->data, 1);
#else
    double sum = 0.0;
    for (int i = 0; i < v->size; i++) {
        sum += v->data[i] * v->data[i];
    }
    return sqrt(sum);
#endif
}
