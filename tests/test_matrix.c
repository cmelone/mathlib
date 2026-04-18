#include "mathlib/matrix.h"
#include <stdio.h>
#include <math.h>

int main() {
    Matrix *m = matrix_create(2, 2);
    m->data[0] = 1.0; m->data[1] = 2.0;
    m->data[2] = 3.0; m->data[3] = 4.0;

    double det = matrix_determinant(m);
    printf("Determinant: %f\n", det);

    int success = (fabs(det - (-2.0)) < 1e-10);
    matrix_destroy(m);

    return success ? 0 : 1;
}
