#include "mathlib/solver.hpp"
#include <iostream>
#include <cmath>

int main() {
    Matrix *A = matrix_create(2, 2);
    A->data[0] = 2.0; A->data[1] = 1.0;
    A->data[2] = 1.0; A->data[3] = 2.0;

    Vector *b = vector_create(2);
    b->data[0] = 3.0;
    b->data[1] = 3.0;

    Vector *x = vector_create(2);

    mathlib::LinearSolver solver(A);
    bool converged = solver.solve(b, x);

    std::cout << "Test: " << (converged ? "PASS" : "FAIL") << std::endl;

    matrix_destroy(A);
    vector_destroy(b);
    vector_destroy(x);

    return converged ? 0 : 1;
}
