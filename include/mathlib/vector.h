#ifndef MATHLIB_VECTOR_H
#define MATHLIB_VECTOR_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    double *data;
    int size;
} Vector;

Vector* vector_create(int size);
void vector_destroy(Vector *v);
double vector_dot(const Vector *a, const Vector *b);
void vector_scale(Vector *v, double scalar);
double vector_norm(const Vector *v);

#ifdef __cplusplus
}
#endif

#endif
