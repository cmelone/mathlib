#include "mathlib/matrix.h"
#include "mathlib/vector.h"
#include <iostream>

int main() {
    std::cout << "MathLib Example" << std::endl;

    Vector *v1 = vector_create(3);
    Vector *v2 = vector_create(3);

    v1->data[0] = 1.0; v1->data[1] = 2.0; v1->data[2] = 3.0;
    v2->data[0] = 4.0; v2->data[1] = 5.0; v2->data[2] = 6.0;

    double dot = vector_dot(v1, v2);
    std::cout << "Dot product: " << dot << std::endl;

    vector_destroy(v1);
    vector_destroy(v2);

    return 0;
}
