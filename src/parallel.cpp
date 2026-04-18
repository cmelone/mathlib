#include "mathlib/matrix.h"
#include <iostream>

#ifdef USE_MPI
#include <mpi.h>

void parallel_matrix_info(const Matrix *m) {
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        std::cout << "Matrix dimensions: " << m->rows << "x" << m->cols << std::endl;
        std::cout << "Running on " << size << " MPI processes" << std::endl;
    }
}
#else
void parallel_matrix_info(const Matrix *m) {
    std::cout << "Matrix dimensions: " << m->rows << "x" << m->cols << std::endl;
    std::cout << "MPI not enabled" << std::endl;
}
#endif
