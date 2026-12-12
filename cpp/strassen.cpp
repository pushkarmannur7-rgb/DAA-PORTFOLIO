#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <random>

using namespace std;

using Matrix = vector<vector<long long>>;

Matrix makeMatrix(int n) {
    return Matrix(n, vector<long long>(n, 0));
}

int nextPowerOfTwo(int n) {
    int p = 1;
    while (p < n) {
        p *= 2;
    }
    return p;
}

Matrix addMat(const Matrix& X, const Matrix& Y) {
    int n = (int)X.size();
    Matrix R = makeMatrix(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            R[i][j] = X[i][j] + Y[i][j];
        }
    }
    return R;
}

Matrix subMat(const Matrix& X, const Matrix& Y) {
    int n = (int)X.size();
    Matrix R = makeMatrix(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            R[i][j] = X[i][j] - Y[i][j];
        }
    }
    return R;
}

Matrix standardMultiply(const Matrix& A, const Matrix& B) {
    int n = (int)A.size();
    Matrix C = makeMatrix(n);
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            long long aik = A[i][k];
            for (int j = 0; j < n; j++) {
                C[i][j] += aik * B[k][j];
            }
        }
    }
    return C;
}

void extractBlock(const Matrix& src, Matrix& dst, int rowOff, int colOff) {
    int m = (int)dst.size();
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            dst[i][j] = src[rowOff + i][colOff + j];
        }
    }
}

void insertBlock(Matrix& dst, const Matrix& src, int rowOff, int colOff) {
    int m = (int)src.size();
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < m; j++) {
            dst[rowOff + i][colOff + j] = src[i][j];
        }
    }
}

// Recursive Strassen multiplication (assumes n is a power of 2)
Matrix strassenRec(const Matrix& A, const Matrix& B, int threshold) {
    int n = (int)A.size();
    if (n <= threshold) {
        return standardMultiply(A, B);
    }

    int half = n / 2;
    Matrix A11 = makeMatrix(half), A12 = makeMatrix(half);
    Matrix A21 = makeMatrix(half), A22 = makeMatrix(half);
    Matrix B11 = makeMatrix(half), B12 = makeMatrix(half);
    Matrix B21 = makeMatrix(half), B22 = makeMatrix(half);

    extractBlock(A, A11, 0, 0);
    extractBlock(A, A12, 0, half);
    extractBlock(A, A21, half, 0);
    extractBlock(A, A22, half, half);

    extractBlock(B, B11, 0, 0);
    extractBlock(B, B12, 0, half);
    extractBlock(B, B21, half, 0);
    extractBlock(B, B22, half, half);

    // Compute the 7 Strassen products P1..P7
    Matrix P1 = strassenRec(addMat(A11, A22), addMat(B11, B22), threshold);
    Matrix P2 = strassenRec(addMat(A21, A22), B11, threshold);
    Matrix P3 = strassenRec(A11, subMat(B12, B22), threshold);
    Matrix P4 = strassenRec(A22, subMat(B21, B11), threshold);
    Matrix P5 = strassenRec(addMat(A11, A12), B22, threshold);
    Matrix P6 = strassenRec(subMat(A21, A11), addMat(B11, B12), threshold);
    Matrix P7 = strassenRec(subMat(A12, A22), addMat(B21, B22), threshold);

    // Combine into result quadrants
    Matrix C11 = addMat(subMat(addMat(P1, P4), P5), P7);
    Matrix C12 = addMat(P3, P5);
    Matrix C21 = addMat(P2, P4);
    Matrix C22 = addMat(subMat(addMat(P1, P3), P2), P6);

    Matrix C = makeMatrix(n);
    insertBlock(C, C11, 0, 0);
    insertBlock(C, C12, 0, half);
    insertBlock(C, C21, half, 0);
    insertBlock(C, C22, half, half);
    return C;
}

// Public wrapper that pads any square matrix to a power of 2
Matrix strassenMultiply(const Matrix& A, const Matrix& B, int threshold = 16) {
    int n = (int)A.size();
    int m = nextPowerOfTwo(n);
    if (m == n) {
        return strassenRec(A, B, threshold);
    }

    Matrix Ap = makeMatrix(m);
    Matrix Bp = makeMatrix(m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            Ap[i][j] = A[i][j];
            Bp[i][j] = B[i][j];
        }
    }

    Matrix Cp = strassenRec(Ap, Bp, threshold);
    Matrix C = makeMatrix(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = Cp[i][j];
        }
    }
    return C;
}

void printMatrix(const Matrix& M, const string& label) {
    cout << label << ":\n";
    for (const auto& row : M) {
        cout << "  ";
        for (long long val : row) {
            cout << setw(5) << val;
        }
        cout << "\n";
    }
}

bool areEqual(const Matrix& X, const Matrix& Y) {
    int n = (int)X.size();
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (X[i][j] != Y[i][j]) return false;
        }
    }
    return true;
}

void runSampleCases() {
    cout << "\n--- Test Case 1: 2x2 Matrix Multiplication ---\n";
    Matrix A1 = {{3, 1}, {4, 2}};
    Matrix B1 = {{5, 0}, {2, 6}};
    Matrix C1_std = standardMultiply(A1, B1);
    Matrix C1_str = strassenMultiply(A1, B1, 1);
    printMatrix(C1_str, "Result C1 (Strassen)");
    cout << "Matches Standard O(n^3): " << (areEqual(C1_std, C1_str) ? "PASS" : "FAIL") << "\n";

    cout << "\n--- Test Case 2: 3x3 Non-Power-of-Two (Zero Padded) ---\n";
    Matrix A2 = {{2, 0, 1}, {1, 3, 2}, {4, 1, 0}};
    Matrix B2 = {{1, 2, 0}, {0, 1, 3}, {2, 1, 1}};
    Matrix C2_std = standardMultiply(A2, B2);
    Matrix C2_str = strassenMultiply(A2, B2, 1);
    printMatrix(C2_str, "Result C2 (Strassen)");
    cout << "Matches Standard O(n^3): " << (areEqual(C2_std, C2_str) ? "PASS" : "FAIL") << "\n";

    cout << "\n--- Test Case 3: 4x4 Signed Integer Matrix ---\n";
    Matrix A3 = {{2, -1, 3, 0}, {1, 4, -2, 1}, {0, 2, 5, -1}, {3, 1, 0, 2}};
    Matrix B3 = {{1, 2, 0, -1}, {-1, 3, 1, 2}, {2, 0, 4, 1}, {0, 1, -2, 3}};
    Matrix C3_std = standardMultiply(A3, B3);
    Matrix C3_str = strassenMultiply(A3, B3, 2);
    printMatrix(C3_str, "Result C3 (Strassen)");
    cout << "Matches Standard O(n^3): " << (areEqual(C3_std, C3_str) ? "PASS" : "FAIL") << "\n";
}

void runBenchmarks() {
    cout << "\n--- Empirical Benchmark (Standard vs Strassen, threshold=32) ---\n";
    cout << left << setw(10) << "Size (N)"
         << setw(18) << "Standard (ms)"
         << setw(18) << "Strassen (ms)"
         << "Verified\n";
    cout << string(54, '-') << "\n";

    mt19937 rng(42);
    uniform_int_distribution<long long> dist(-10, 10);

    vector<int> sizes = {32, 64, 128, 256, 512};
    for (int n : sizes) {
        Matrix A = makeMatrix(n), B = makeMatrix(n);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                A[i][j] = dist(rng);
                B[i][j] = dist(rng);
            }
        }

        auto t1 = chrono::high_resolution_clock::now();
        Matrix Cs = standardMultiply(A, B);
        auto t2 = chrono::high_resolution_clock::now();
        double stdMs = chrono::duration<double, milli>(t2 - t1).count();

        auto t3 = chrono::high_resolution_clock::now();
        Matrix Ct = strassenMultiply(A, B, 32);
        auto t4 = chrono::high_resolution_clock::now();
        double strMs = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(10) << n
             << fixed << setprecision(3)
             << setw(18) << stdMs
             << setw(18) << strMs
             << (areEqual(Cs, Ct) ? "PASS" : "FAIL") << "\n";
    }
}

int main() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Strassen's Matrix Multiplication ===\n";
        cout << "1. Run Verified Sample Test Cases\n";
        cout << "2. Multiply Custom N x N Matrices\n";
        cout << "3. Run Performance Benchmark\n";
        cout << "0. Exit\n";
        cout << "Select option: ";
        if (!(cin >> choice)) break;

        if (choice == 1) {
            runSampleCases();
        } else if (choice == 2) {
            int n;
            cout << "Enter matrix dimension N: ";
            cin >> n;
            Matrix A = makeMatrix(n), B = makeMatrix(n);
            cout << "Enter elements of Matrix A (" << n << "x" << n << "):\n";
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) cin >> A[i][j];
            cout << "Enter elements of Matrix B (" << n << "x" << n << "):\n";
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) cin >> B[i][j];
            Matrix C = strassenMultiply(A, B, 16);
            printMatrix(C, "Product A * B");
        } else if (choice == 3) {
            runBenchmarks();
        }
    }
    return 0;
}
