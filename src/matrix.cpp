#include "matrix.h"

#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <new>
#include <algorithm>
#include <vector>
#include <cmath>
#include <limits>

/** Small epsilon for numeric stability */
static constexpr double EPS = 1e-12;

/* ----------------------------- Implementation ------------------------------ */

Matrix create_matrix(int rows, int cols) {
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive integers");
    }

    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;
    mat.data = nullptr;

    // allocate array of row pointers
    mat.data = new double*[rows];
    for (int i = 0; i < rows; ++i) {
        mat.data[i] = nullptr;
    }

    try {
        for (int i = 0; i < rows; ++i) {
            mat.data[i] = new double[cols];
            // initialize to zeros
            for (int j = 0; j < cols; ++j) {
                mat.data[i][j] = 0.0;
            }
        }
    } catch (...) {
        // cleanup partially allocated memory
        for (int i = 0; i < rows; ++i) {
            if (mat.data[i]) delete[] mat.data[i];
        }
        delete[] mat.data;
        throw; // rethrow exception
    }

    return mat;
}

void free_matrix(Matrix &m) {
    if (m.data == nullptr) {
        // nothing to free
        m.rows = 0;
        m.cols = 0;
        return;
    }

    for (int i = 0; i < m.rows; ++i) {
        if (m.data[i] != nullptr) {
            delete[] m.data[i];
            m.data[i] = nullptr;
        }
    }
    delete[] m.data;
    m.data = nullptr;
    m.rows = 0;
    m.cols = 0;
}

Matrix matrix_from_array(double* data, int rows, int cols) {
    if (data == nullptr) {
        throw std::invalid_argument("Input data pointer is nullptr");
    }
    Matrix m = create_matrix(rows, cols);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            m.data[i][j] = data[i * cols + j];
        }
    }
    return m;
}

void print_matrix(const Matrix &m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        std::cout << "[Empty matrix]" << std::endl;
        return;
    }

    std::cout << std::fixed << std::setprecision(4);

    const int MAX_ROWS_TO_SHOW = 10;
    const int MAX_COLS_TO_SHOW = 8;
    bool show_summary = (m.rows > MAX_ROWS_TO_SHOW || m.cols > MAX_COLS_TO_SHOW);

    int rows_to_show = show_summary ? MAX_ROWS_TO_SHOW : m.rows;
    int cols_to_show = show_summary ? MAX_COLS_TO_SHOW : m.cols;

    for (int i = 0; i < rows_to_show; ++i) {
        if (show_summary && i == MAX_ROWS_TO_SHOW / 2 && m.rows > MAX_ROWS_TO_SHOW) {
            std::cout << "[...";
            for (int j = 0; j < cols_to_show - 2; ++j) std::cout << "       ";
            std::cout << "...]" << std::endl;
            continue;
        }

        std::cout << "[";
        for (int j = 0; j < cols_to_show; ++j) {
            if (show_summary && j == MAX_COLS_TO_SHOW / 2 && m.cols > MAX_COLS_TO_SHOW) {
                std::cout << " ... ";
                continue;
            }
            std::cout << std::setw(10) << m.data[i][j];
            if (j < cols_to_show - 1) std::cout << " ";
        }
        std::cout << "]";
        if (show_summary && m.cols > MAX_COLS_TO_SHOW) std::cout << " ...";
        std::cout << std::endl;
    }

    if (show_summary && m.rows > MAX_ROWS_TO_SHOW) {
        std::cout << "[...";
        for (int j = 0; j < std::min(cols_to_show, m.cols); ++j) std::cout << " ... ";
        std::cout << "...]" << std::endl;
        std::cout << "Matrix " << m.rows << "×" << m.cols
                  << " (showing first " << rows_to_show << "×" << cols_to_show << ")"
                  << std::endl;
    }
}

Matrix matrix_add(const Matrix &a, const Matrix &b) {
    if (a.data == nullptr || b.data == nullptr) {
        throw std::invalid_argument("One or both matrices are uninitialized (nullptr)");
    }
    if (a.rows <= 0 || a.cols <= 0 || b.rows <= 0 || b.cols <= 0) {
        throw std::invalid_argument("Invalid matrix dimensions");
    }
    if (a.rows != b.rows || a.cols != b.cols) {
        throw std::invalid_argument("Matrix dimensions mismatch for addition");
    }

    Matrix c = create_matrix(a.rows, a.cols);
    for (int i = 0; i < a.rows; ++i) {
        for (int j = 0; j < a.cols; ++j) {
            c.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }
    return c;
}

Matrix matrix_multiply(const Matrix &a, const Matrix &b) {
    if (a.data == nullptr || b.data == nullptr) {
        throw std::invalid_argument("One or both matrices are uninitialized (nullptr)");
    }
    if (a.rows <= 0 || a.cols <= 0 || b.rows <= 0 || b.cols <= 0) {
        throw std::invalid_argument("Invalid matrix dimensions");
    }
    if (a.cols != b.rows) {
        throw std::invalid_argument("Matrix dimensions mismatch for multiplication (a.cols must == b.rows)");
    }

    Matrix c = create_matrix(a.rows, b.cols);

    // Simple triple-loop multiplication (cache-friendly: iterate i,k,j)
    for (int i = 0; i < a.rows; ++i) {
        for (int k = 0; k < a.cols; ++k) {
            double aik = a.data[i][k];
            for (int j = 0; j < b.cols; ++j) {
                c.data[i][j] += aik * b.data[k][j];
            }
        }
    }
    return c;
}

Matrix matrix_transpose(const Matrix &m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        throw std::invalid_argument("Invalid matrix for transpose");
    }

    Matrix t = create_matrix(m.cols, m.rows);
    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j) {
            t.data[j][i] = m.data[i][j];
        }
    }
    return t;
}

double matrix_sum(const Matrix &m) {
    if (m.data == nullptr) {
        throw std::invalid_argument("Matrix data pointer is nullptr");
    }
    if (m.rows <= 0 || m.cols <= 0) {
        throw std::invalid_argument("Invalid matrix dimensions (rows and cols must be > 0)");
    }

    double total = 0.0;
    for (int i = 0; i < m.rows; ++i) {
        for (int j = 0; j < m.cols; ++j) {
            total += m.data[i][j];
        }
    }
    return total;
}

/* Determinant using Gaussian elimination with partial pivoting */
double matrix_determinant(const Matrix &m) {
    if (m.data == nullptr) {
        throw std::invalid_argument("Matrix data is nullptr");
    }
    if (m.rows <= 0 || m.cols <= 0) {
        throw std::invalid_argument("Invalid matrix dimensions");
    }
    if (m.rows != m.cols) {
        throw std::invalid_argument("Determinant is defined only for square matrices");
    }

    int n = m.rows;
    // copy to a vector for safe modification
    std::vector<std::vector<double>> a(n, std::vector<double>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            a[i][j] = m.data[i][j];

    double det = 1.0;
    int swap_count = 0;

    for (int col = 0; col < n; ++col) {
        // partial pivot
        int pivot = col;
        double maxabs = std::abs(a[col][col]);
        for (int r = col + 1; r < n; ++r) {
            double val = std::abs(a[r][col]);
            if (val > maxabs) {
                maxabs = val;
                pivot = r;
            }
        }
        if (maxabs < EPS) {
            return 0.0; // singular
        }
        if (pivot != col) {
            std::swap(a[pivot], a[col]);
            swap_count++;
        }
        double pivot_val = a[col][col];
        det *= pivot_val;
        // eliminate below
        for (int r = col + 1; r < n; ++r) {
            double factor = a[r][col] / pivot_val;
            for (int c = col; c < n; ++c) {
                a[r][c] -= factor * a[col][c];
            }
        }
    }

    if (swap_count % 2 != 0) det = -det;
    return det;
}

/* Inverse using Gauss-Jordan */
Matrix matrix_inverse(const Matrix &m) {
    if (m.data == nullptr) {
        throw std::invalid_argument("Matrix data is nullptr");
    }
    if (m.rows <= 0 || m.cols <= 0) {
        throw std::invalid_argument("Invalid matrix dimensions");
    }
    if (m.rows != m.cols) {
        throw std::invalid_argument("Inverse is defined only for square matrices");
    }

    int n = m.rows;
    // augmented matrix (n x 2n)
    std::vector<std::vector<double>> aug(n, std::vector<double>(2 * n, 0.0));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            aug[i][j] = m.data[i][j];
        }
        aug[i][n + i] = 1.0; // identity on the right side
    }

    // Gauss-Jordan elimination
    for (int col = 0; col < n; ++col) {
        // find pivot
        int pivot = col;
        double maxabs = std::abs(aug[col][col]);
        for (int r = col + 1; r < n; ++r) {
            double val = std::abs(aug[r][col]);
            if (val > maxabs) {
                maxabs = val;
                pivot = r;
            }
        }
        if (maxabs < EPS) {
            throw std::runtime_error("Matrix is singular and not invertible");
        }
        if (pivot != col) {
            std::swap(aug[pivot], aug[col]);
        }

        double piv = aug[col][col];
        for (int j = 0; j < 2 * n; ++j) aug[col][j] /= piv;

        for (int r = 0; r < n; ++r) {
            if (r == col) continue;
            double factor = aug[r][col];
            for (int j = 0; j < 2 * n; ++j) {
                aug[r][j] -= factor * aug[col][j];
            }
        }
    }

    // extract inverse
    Matrix inv = create_matrix(n, n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            inv.data[i][j] = aug[i][n + j];
        }
    }
    return inv;
}
