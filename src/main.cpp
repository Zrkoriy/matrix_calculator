#include "matrix.h"
#include <iostream>

int main() {
    try {
        // -----------------------------
        // 1. Создание матриц из массива
        // -----------------------------
        double arrA[] = {1, 2, 3, 4, 5, 6};
        double arrB[] = {7, 8, 9, 10, 11, 12};
        Matrix A = matrix_from_array(arrA, 2, 3); // 2x3
        Matrix B = matrix_from_array(arrB, 2, 3); // 2x3

        std::cout << "Matrix A:" << std::endl;
        print_matrix(A);
        std::cout << "\nMatrix B:" << std::endl;
        print_matrix(B);

        // -----------------------------
        // 2. Сложение матриц
        // -----------------------------
        Matrix C = matrix_add(A, B);
        std::cout << "\nA + B:" << std::endl;
        print_matrix(C);

        // -----------------------------
        // 3. Транспонирование матрицы
        // -----------------------------
        Matrix At = matrix_transpose(A);
        std::cout << "\nTranspose of A (A^T):" << std::endl;
        print_matrix(At);

        // -----------------------------
        // 4. Умножение матриц
        // -----------------------------
        // Чтобы перемножить, нужно, чтобы размеры совпадали: (2x3)*(3x2) = (2x2)
        double arrD[] = {1, 2, 3, 4, 5, 6};
        Matrix D = matrix_from_array(arrD, 3, 2); // 3x2

        std::cout << "\nMatrix D:" << std::endl;
        print_matrix(D);

        Matrix E = matrix_multiply(A, D);
        std::cout << "\nA * D:" << std::endl;
        print_matrix(E);

        // -----------------------------
        // 5. Определитель матрицы
        // -----------------------------
        double arrF[] = {4, 7, 2, 6};
        Matrix F = matrix_from_array(arrF, 2, 2); // квадратная 2x2
        double detF = matrix_determinant(F);
        std::cout << "\nMatrix F:" << std::endl;
        print_matrix(F);
        std::cout << "det(F) = " << detF << std::endl;

        // -----------------------------
        // 6. Обратная матрица
        // -----------------------------
        Matrix F_inv = matrix_inverse(F);
        std::cout << "\nInverse of F:" << std::endl;
        print_matrix(F_inv);

        // -----------------------------
        // 7. Доп. задание — сумма элементов
        // -----------------------------
        double sumA = matrix_sum(A);
        std::cout << "\nSum of elements in A = " << sumA << std::endl;

        // -----------------------------
        // Очистка памяти
        // -----------------------------
        free_matrix(A);
        free_matrix(B);
        free_matrix(C);
        free_matrix(At);
        free_matrix(D);
        free_matrix(E);
        free_matrix(F);
        free_matrix(F_inv);

    } catch (const std::exception &e) {
        std::cerr << "Exception: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
