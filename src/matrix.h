#ifndef MATRIX_H
#define MATRIX_H

#include <cstddef>

/**
 * @brief Базовая структура Матрица
 */
typedef struct {
    double** data;    ///< указатель на строки (каждая строка — массив double[])
    int rows;         ///< количество строк
    int cols;         ///< количество столбцов
} Matrix;

/**
 * @brief Создать матрицу размером rows x cols со всеми элементами, инициализированными 0.
 *
 * @param rows количество строк (должно быть > 0)
 * @param cols количество столбцов (должно быть > 0)
 * @return Matrix — вновь созданная матрица
 * @throws std::invalid_argument если rows <= 0 или cols <= 0
 * @throws std::bad_alloc при ошибке выделения памяти
 */
Matrix create_matrix(int rows, int cols);

/**
 * @brief Освободить память, используемую матрицей, и обнулить её поля.
 *
 * @param m матрица для освобождения (по ссылке — после вызова m.data == nullptr, m.rows==0, m.cols==0)
 */
void free_matrix(Matrix &m);

/**
 * @brief Создать матрицу из одномерного массива (в построчном порядке)
 *
 * @param data указатель на массив double (размер >= rows*cols)
 * @param rows количество строк
 * @param cols количество столбцов
 * @return Matrix, заполненная значениями из массива
 */
Matrix matrix_from_array(double* data, int rows, int cols);

/**
 * @brief Вывести матрицу в stdout в удобочитаемом виде.
 *
 * @param m матрица для вывода
 */
void print_matrix(const Matrix &m);

/**
 * @brief Сложение двух матриц (покомпонентно)
 *
 * @param a первая матрица
 * @param b вторая матрица
 * @return Matrix результат (новая матрица)
 * @throws std::invalid_argument если размеры не совпадают или матрицы некорректны
 */
Matrix matrix_add(const Matrix &a, const Matrix &b);

/**
 * @brief Умножение двух матриц (матричное произведение)
 *
 * @param a левая матрица (M x N)
 * @param b правая матрица (N x K)
 * @return Matrix результат (M x K)
 * @throws std::invalid_argument если a.cols != b.rows или матрицы некорректны
 */
Matrix matrix_multiply(const Matrix &a, const Matrix &b);

/**
 * @brief Транспонировать матрицу
 *
 * @param m исходная матрица
 * @return Matrix транспонированная матрица (cols x rows)
 * @throws std::invalid_argument если матрица некорректна
 */
Matrix matrix_transpose(const Matrix &m);

/**
 * @brief Вычислить определитель квадратной матрицы (метод Гаусса)
 *
 * @param m квадратная матрица
 * @return double — значение определителя
 * @throws std::invalid_argument если матрица не квадратная или некорректна
 */
double matrix_determinant(const Matrix &m);

/**
 * @brief Вычислить обратную матрицу (метод Гаусса-Жордана)
 *
 * @param m квадратная матрица
 * @return Matrix обратная матрица
 * @throws std::invalid_argument если матрица не квадратная или некорректна
 * @throws std::runtime_error если матрица вырождена (необратима)
 */
Matrix matrix_inverse(const Matrix &m);

/**
 * @brief Вычислить сумму всех элементов матрицы.
 *
 * Дополнительное (индивидуальное) задание №1.
 *
 * @param m матрица
 * @return double сумма элементов
 * @throws std::invalid_argument если матрица некорректна (nullptr или размеры ≤ 0)
 */
double matrix_sum(const Matrix &m);

#endif // MATRIX_H
