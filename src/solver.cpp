#include "mathlib/solver.hpp"
#include <cstring>
#include <cmath>

#ifdef USE_MPI
#include <mpi.h>
#endif

namespace mathlib {

LinearSolver::LinearSolver(const Matrix *A)
    : tolerance_(1e-10), iterations_(0) {
    A_ = matrix_create(A->rows, A->cols);
    std::memcpy(A_->data, A->data, A->rows * A->cols * sizeof(double));
}

LinearSolver::~LinearSolver() {
    matrix_destroy(A_);
}

bool LinearSolver::solve(const Vector *b, Vector *x) {
    // Simple iterative solver (Jacobi method)
    const int max_iter = 1000;
    Vector *x_old = vector_create(x->size);

    iterations_ = 0;
    for (int iter = 0; iter < max_iter; iter++) {
        std::memcpy(x_old->data, x->data, x->size * sizeof(double));

        #ifdef USE_OPENMP
        #pragma omp parallel for
        #endif
        for (int i = 0; i < A_->rows; i++) {
            double sum = b->data[i];
            for (int j = 0; j < A_->cols; j++) {
                if (i != j) {
                    sum -= A_->data[i * A_->cols + j] * x_old->data[j];
                }
            }
            x->data[i] = sum / A_->data[i * A_->cols + i];
        }

        // Check convergence
        double diff = 0.0;
        for (int i = 0; i < x->size; i++) {
            double d = x->data[i] - x_old->data[i];
            diff += d * d;
        }

        iterations_++;
        if (std::sqrt(diff) < tolerance_) {
            vector_destroy(x_old);
            return true;
        }
    }

    vector_destroy(x_old);
    return false;
}

void LinearSolver::set_tolerance(double tol) {
    tolerance_ = tol;
}

int LinearSolver::get_iterations() const {
    return iterations_;
}

} // namespace mathlib
