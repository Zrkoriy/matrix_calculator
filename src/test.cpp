#include "matrix.h"
#include <cassert>
#include <iostream>
#include <cmath>

static bool approx_eq(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) <= eps;
}

void test_create_and_free() {
    Matrix m = create_matrix(2, 3);
    assert(m.rows == 2 && m.cols == 3 && m.data != nullptr);
    for (int i = 0; i < m.rows; ++i)
        for (int j = 0; j < m.cols; ++j)
            assert(m.data[i][j] == 0.0);
    free_matrix(m);
    assert(m.data == nullptr && m.rows == 0 && m.cols == 0);
    std::cout << "test_create_and_free: OK\n";
}

void test_add() {
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(2, 2);
    A.data[0][0] = 1; A.data[0][1] = 2;
    A.data[1][0] = 3; A.data[1][1] = 4;
    B.data[0][0] = 5; B.data[0][1] = 6;
    B.data[1][0] = 7; B.data[1][1] = 8;
    Matrix C = matrix_add(A, B);
    assert(C.data[0][0] == 6);
    assert(C.data[0][1] == 8);
    assert(C.data[1][0] == 10);
    assert(C.data[1][1] == 12);
    free_matrix(A); free_matrix(B); free_matrix(C);
    std::cout << "test_add: OK\n";
}

void test_multiply() {
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(2, 2);
    A.data[0][0] = 1; A.data[0][1] = 2;
    A.data[1][0] = 3; A.data[1][1] = 4;
    B.data[0][0] = 5; B.data[0][1] = 6;
    B.data[1][0] = 7; B.data[1][1] = 8;
    Matrix P = matrix_multiply(A, B);
    assert(P.data[0][0] == 19);
    assert(P.data[0][1] == 22);
    assert(P.data[1][0] == 43);
    assert(P.data[1][1] == 50);
    free_matrix(A); free_matrix(B); free_matrix(P);
    std::cout << "test_multiply: OK\n";
}

void test_transpose() {
    Matrix A = create_matrix(2, 3);
    A.data[0][0] = 1; A.data[0][1] = 2; A.data[0][2] = 3;
    A.data[1][0] = 4; A.data[1][1] = 5; A.data[1][2] = 6;
    Matrix T = matrix_transpose(A);
    assert(T.rows == 3 && T.cols == 2);
    assert(T.data[0][0] == 1 && T.data[0][1] == 4);
    assert(T.data[1][0] == 2 && T.data[1][1] == 5);
    assert(T.data[2][0] == 3 && T.data[2][1] == 6);
    free_matrix(A); free_matrix(T);
    std::cout << "test_transpose: OK\n";
}

void test_sum() {
    Matrix A = create_matrix(2, 2);
    A.data[0][0] = 1.5; A.data[0][1] = 2.5;
    A.data[1][0] = -1.0; A.data[1][1] = 3.0;
    double s = matrix_sum(A);
    assert(approx_eq(s, 6.0));
    free_matrix(A);
    std::cout << "test_sum: OK\n";
}

void test_det_and_inverse_2x2() {
    double arr[] = {4, 7, 2, 6}; // 2x2 matrix
    Matrix A = matrix_from_array(arr, 2, 2);
    double det = matrix_determinant(A);
    assert(approx_eq(det, 10.0));
    Matrix inv = matrix_inverse(A);
    // expected inverse = 1/10 * [6 -7; -2 4]
    assert(approx_eq(inv.data[0][0], 0.6));
    assert(approx_eq(inv.data[0][1], -0.7));
    assert(approx_eq(inv.data[1][0], -0.2));
    assert(approx_eq(inv.data[1][1], 0.4));
    free_matrix(A); free_matrix(inv);
    std::cout << "test_det_and_inverse_2x2: OK\n";
}

int main() {
    try {
        test_create_and_free();
        test_add();
        test_multiply();
        test_transpose();
        test_sum();
        test_det_and_inverse_2x2();
    } catch (const std::exception &e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 2;
    } catch (...) {
        std::cerr << "Test failed with unknown exception" << std::endl;
        return 3;
    }
    std::cout << "All tests passed successfully.\n";
    return 0;
}
