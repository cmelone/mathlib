add_executable(test_matrix test_matrix.c)
target_link_libraries(test_matrix PRIVATE mathlib)
add_test(NAME matrix_ops COMMAND test_matrix)

add_executable(test_solver test_solver.cpp)
target_link_libraries(test_solver PRIVATE mathlib)
add_test(NAME solver_test COMMAND test_solver)
