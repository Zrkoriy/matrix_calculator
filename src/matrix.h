#ifndef MATRIX_H
#define MATRIX_H

#include <cstddef>

/**
 * @brief Basic Matrix structure
 */
typedef struct {
    double** data;    ///< pointer to rows (each row is a double[])
    int rows;         ///< number of rows
    int cols;         ///< number of columns
} Matrix;

/**
 * @brief Create a rows x cols matrix with all elements initialized to 0.
 *
 * @param rows number of rows (must be > 0)
 * @param cols number of columns (must be > 0)
 * @return Matrix newly allocated matrix
 * @throws std::invalid_argument if rows <= 0 or cols <= 0
 * @throws std::bad_alloc on memory allocation failure
 */
Matrix create_matrix(int rows, int cols);

/**
 * @brief Free memory used by matrix and reset its fields.
 *
 * @param m matrix to free (by reference — after call m.data == nullptr, m.rows==0, m.cols==0)
 */
void free_matrix(Matrix &m);

/**
 * @brief Create matrix from 1D array (row-major)
 *
 * @param data pointer to contiguous double array (size >= rows*cols)
 * @param rows number of rows
 * @param cols number of cols
 * @return Matrix filled with values from data
 */
Matrix matrix_from_array(double* data, int rows, int cols);

/**
 * @brief Print matrix to stdout in human-readable form.
 *
 * @param m matrix to print
 */
void print_matrix(const Matrix &m);

/**
 * @brief Add two matrices (element-wise)
 *
 * @param a first matrix
 * @param b second matrix
 * @return Matrix result (newly allocated)
 * @throws std::invalid_argument if dimensions mismatch or matrices invalid
 */
Matrix matrix_add(const Matrix &a, const Matrix &b);

/**
 * @brief Multiply two matrices (matrix multiplication)
 *
 * @param a left matrix (M x N)
 * @param b right matrix (N x K)
 * @return Matrix result (M x K)
 * @throws std::invalid_argument if a.cols != b.rows or invalid matrices
 */
Matrix matrix_multiply(const Matrix &a, const Matrix &b);

/**
 * @brief Transpose matrix
 *
 * @param m input matrix
 * @return Matrix transposed (cols x rows)
 * @throws std::invalid_argument if matrix invalid
 */
Matrix matrix_transpose(const Matrix &m);

/**
 * @brief Compute determinant of a square matrix (Gaussian elimination)
 *
 * @param m square matrix
 * @return determinant as double
 * @throws std::invalid_argument if matrix not square or invalid
 */
double matrix_determinant(const Matrix &m);

/**
 * @brief Compute inverse of a square matrix (Gauss-Jordan)
 *
 * @param m square matrix
 * @return Matrix inverse
 * @throws std::invalid_argument if matrix not square or invalid
 * @throws std::runtime_error if matrix is singular (non-invertible)
 */
Matrix matrix_inverse(const Matrix &m);

/**
 * @brief Compute sum of all elements in the matrix.
 *
 * Additional (individual) task #1.
 *
 * @param m matrix
 * @return sum of elements
 * @throws std::invalid_argument if matrix invalid (nullptr data or non-positive dims)
 */
double matrix_sum(const Matrix &m);

#endif // MATRIX_H
