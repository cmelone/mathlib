cmake_minimum_required(VERSION 3.15)
project(MathLib VERSION 2.3.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_C_STANDARD 11)

option(BUILD_SHARED_LIBS "Build shared libraries" ON)
option(MATHLIB_ENABLE_MPI "Enable MPI support" OFF)
option(MATHLIB_ENABLE_OPENMP "Enable OpenMP support" ON)
option(MATHLIB_ENABLE_CUDA "Enable CUDA support" OFF)
option(MATHLIB_BUILD_TESTS "Build test suite" ON)
option(MATHLIB_BUILD_EXAMPLES "Build examples" ON)

# Find dependencies
option(MATHLIB_USE_BLAS "Use BLAS for matrix operations" OFF)
if(MATHLIB_USE_BLAS)
    find_package(BLAS REQUIRED)
    find_package(LAPACK REQUIRED)
    add_compile_definitions(USE_BLAS)
endif()

if(MATHLIB_ENABLE_MPI)
    find_package(MPI REQUIRED)
    add_compile_definitions(USE_MPI)
endif()

if(MATHLIB_ENABLE_OPENMP)
    find_package(OpenMP)
    if(NOT OpenMP_FOUND)
        set(MATHLIB_ENABLE_OPENMP OFF)
    endif()
endif()

if(MATHLIB_ENABLE_CUDA)
    enable_language(CUDA)
    add_compile_definitions(USE_CUDA)
endif()

# Library sources
add_library(mathlib
    src/matrix.c
    src/vector.c
    src/solver.cpp
    src/parallel.cpp
)

target_include_directories(mathlib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

if(MATHLIB_USE_BLAS)
    target_link_libraries(mathlib PUBLIC ${BLAS_LIBRARIES} ${LAPACK_LIBRARIES})
endif()

if(MATHLIB_ENABLE_MPI)
    target_link_libraries(mathlib PUBLIC MPI::MPI_CXX)
endif()

if(MATHLIB_ENABLE_OPENMP)
    target_link_libraries(mathlib PUBLIC OpenMP::OpenMP_CXX)
endif()

# Executables
add_executable(mathsolve tools/mathsolve.cpp)
target_link_libraries(mathsolve PRIVATE mathlib)

# Tests
if(MATHLIB_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Examples
if(MATHLIB_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Install rules
install(TARGETS mathlib mathsolve
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/ DESTINATION include)
