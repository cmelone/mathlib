#include "mathlib/solver.hpp"
#include <iostream>
#include <iomanip>

int main(int argc, char **argv) {
    std::cout << "MathLib Solver v2.3.1" << std::endl;

    // Create a simple 3x3 system: Ax = b
    Matrix *A = matrix_create(3, 3);
    A->data[0] = 4.0; A->data[1] = -1.0; A->data[2] = 0.0;
    A->data[3] = -1.0; A->data[4] = 4.0; A->data[5] = -1.0;
    A->data[6] = 0.0; A->data[7] = -1.0; A->data[8] = 4.0;

    Vector *b = vector_create(3);
    b->data[0] = 15.0;
    b->data[1] = 10.0;
    b->data[2] = 10.0;

    Vector *x = vector_create(3);

    mathlib::LinearSolver solver(A);
    solver.set_tolerance(1e-8);

    if (solver.solve(b, x)) {
        std::cout << "Solution converged in " << solver.get_iterations()
                  << " iterations:" << std::endl;
        for (int i = 0; i < x->size; i++) {
            std::cout << "x[" << i << "] = " << std::setprecision(6)
                      << x->data[i] << std::endl;
        }
    } else {
        std::cout << "Failed to converge!" << std::endl;
    }

    matrix_destroy(A);
    vector_destroy(b);
    vector_destroy(x);

    return 0;
}
