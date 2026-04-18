#ifndef MATHLIB_SOLVER_HPP
#define MATHLIB_SOLVER_HPP

#include "mathlib/matrix.h"
#include "mathlib/vector.h"

namespace mathlib {

class LinearSolver {
public:
    LinearSolver(const Matrix *A);
    ~LinearSolver();

    bool solve(const Vector *b, Vector *x);
    void set_tolerance(double tol);
    int get_iterations() const;

private:
    Matrix *A_;
    double tolerance_;
    int iterations_;
};

} // namespace mathlib

#endif
