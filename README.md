# MathLib

A high-performance mathematical library for linear algebra operations.

## Features

- Matrix operations (multiply, transpose, determinant)
- Vector operations (dot product, norm, scaling)
- Linear system solver
- Optional MPI support for distributed computing
- OpenMP parallelization
- CUDA acceleration support

## Dependencies

- BLAS
- LAPACK
- CMake >= 3.15
- Optional: MPI, OpenMP, CUDA

## Building

```bash
mkdir build && cd build
cmake .. -DMATHLIB_ENABLE_MPI=ON -DMATHLIB_ENABLE_OPENMP=ON
make
make test
```

## Installation

```bash
cmake --install build --prefix /usr/local
```

## License

MIT
