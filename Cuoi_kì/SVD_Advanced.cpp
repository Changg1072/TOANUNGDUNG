
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

typedef vector<vector<double>> Matrix;

void printMatrix(const Matrix& M) {
    for (size_t i = 0; i < M.size(); i++) {
        for (size_t j = 0; j < M[i].size(); j++) {
            double val = (fabs(M[i][j]) < 1e-9) ? 0.0 : M[i][j];
            cout << fixed << setprecision(4) << setw(10) << val << "  ";
        }
        cout << "\n";
    }
}

Matrix transpose(const Matrix& A) {
    int r = A.size();
    int c = A[0].size();
    Matrix At(c, vector<double>(r, 0.0));
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            At[j][i] = A[i][j];
        }
    }
    return At;
}

Matrix multiply(const Matrix& A, const Matrix& B) {
    int r = A.size();
    int c2 = B[0].size();
    int p = B.size();
    Matrix C(r, vector<double>(c2, 0.0));
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c2; j++) {
            for (int k = 0; k < p; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

void gramSchmidtComplete(Matrix& U, int r, int filled) {
    int col = filled;
    for (int attempt = 0; attempt < r && col < r; attempt++) {
        vector<double> v(r, 0.0);
        v[attempt] = 1.0;
        
        for (int k = 0; k < col; k++) {
            double dot = 0.0;
            for (int i = 0; i < r; i++) dot += v[i] * U[i][k];
            for (int i = 0; i < r; i++) v[i] -= dot * U[i][k];
        }
        
        double norm = 0.0;
        for (int i = 0; i < r; i++) norm += v[i] * v[i];
        norm = sqrt(norm);
        
        if (norm > 1e-9) {
            for (int i = 0; i < r; i++) U[i][col] = v[i] / norm;
            col++;
        }
    }
}

void phanRaEigen_Jacobi(Matrix A, vector<double>& eigenvalues, Matrix& eigenvectors) {
    int n = A.size();
    eigenvectors = Matrix(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; i++) eigenvectors[i][i] = 1.0;

    int max_iter = 1000;
    double tol = 1e-9;

    for (int iter = 0; iter < max_iter; iter++) {
        int p = 0, q = 1;
        double max_val = 0.0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (abs(A[i][j]) > max_val) {
                    max_val = abs(A[i][j]);
                    p = i;
                    q = j;
                }
            }
        }

        if (max_val < tol) break;

        double theta;
        if (A[p][p] == A[q][q]) {
            theta = (A[p][q] > 0) ? M_PI / 4.0 : -M_PI / 4.0;
        } else {
            theta = 0.5 * atan2(2.0 * A[p][q], A[p][p] - A[q][q]);
        }

        double c = cos(theta);
        double s = sin(theta);

        double app = A[p][p];
        double aqq = A[q][q];
        double apq = A[p][q];

        A[p][p] = c * c * app - 2.0 * s * c * apq + s * s * aqq;
        A[q][q] = s * s * app + 2.0 * s * c * apq + c * c * aqq;
        A[p][q] = A[q][p] = 0.0;

        for (int i = 0; i < n; i++) {
            if (i != p && i != q) {
                double aip = A[i][p];
                double aiq = A[i][q];
                A[i][p] = A[p][i] = c * aip - s * aiq;
                A[i][q] = A[q][i] = s * aip + c * aiq;
            }
        }

        for (int i = 0; i < n; i++) {
            double vip = eigenvectors[i][p];
            double viq = eigenvectors[i][q];
            eigenvectors[i][p] = c * vip - s * viq;
            eigenvectors[i][q] = s * vip + c * viq;
        }
    }

    eigenvalues = vector<double>(n, 0.0);
    for (int i = 0; i < n; i++) eigenvalues[i] = A[i][i];
}

void sortEigen(vector<double>& eigenvalues, Matrix& eigenvectors) {
    int n = eigenvalues.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (eigenvalues[i] < eigenvalues[j]) {
                swap(eigenvalues[i], eigenvalues[j]);
                for (int k = 0; k < n; k++) {
                    swap(eigenvectors[k][i], eigenvectors[k][j]);
                }
            }
        }
    }
}

void checkDecomposition(const Matrix& U, const Matrix& Sigma, const Matrix& V) {
    Matrix VT = transpose(V);
    Matrix temp = multiply(U, Sigma);
    Matrix result = multiply(temp, VT);

    cout << "\nKiem tra: U * Sigma * V^T:\n";
    printMatrix(result);
}

void svd(const Matrix& A) {
    int r = A.size();
    int c = A[0].size();

    Matrix At = transpose(A);
    Matrix S = multiply(At, A);

    vector<double> eigenvalues;
    Matrix V;
    phanRaEigen_Jacobi(S, eigenvalues, V);
    sortEigen(eigenvalues, V);

    Matrix Sigma(r, vector<double>(c, 0.0));
    int k = min(r, c);
    for (int i = 0; i < k; i++) {
        Sigma[i][i] = (eigenvalues[i] > 1e-10) ? sqrt(eigenvalues[i]) : 0.0;
    }

    Matrix U(r, vector<double>(r, 0.0));
    int filled = 0;

    for (int j = 0; j < k; j++) {
        double sigma = Sigma[j][j];
        if (sigma > 1e-9) {
            for (int i = 0; i < r; i++) {
                double sum = 0.0;
                for (int l = 0; l < c; l++) {
                    sum += A[i][l] * V[l][j];
                }
                U[i][filled] = sum / sigma;
            }
            filled++;
        }
    }

    if (filled < r) {
        gramSchmidtComplete(U, r, filled);
    }

    cout << "A:\n";
    printMatrix(A);

    cout << "\nA^T * A (dung de tinh V va sigma_i):\n";
    printMatrix(S);

    cout << "\nU  (" << r << " x " << r << "):\n";
    printMatrix(U);

    cout << "\nSigma  (" << r << " x " << c << "):\n";
    printMatrix(Sigma);

    cout << "\nV  (" << c << " x " << c << "):\n";
    printMatrix(V);

    checkDecomposition(U, Sigma, V);
    cout << "\n";
}

int main() {
    int r, c;
    cout << "Nhap so hang (r) va so cot (c): ";
    cin >> r >> c;

    Matrix A(r, vector<double>(c));
    cout << "Nhap cac phan tu cua ma tran:\n";
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> A[i][j];
        }
    }

    cout << "\n--- KET QUA PHAN RA SVD ---\n\n";
    svd(A);

    return 0;
}
