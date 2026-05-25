#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const double EPS = 1e-5;

typedef vector<vector<double>> Matrix;

Matrix createMatrix(int m, int n) {
    return vector<vector<double>>(m, vector<double>(n, 0.0));
}

Matrix transpose(const Matrix& A, int m, int n) {
    Matrix AT = createMatrix(n, m);
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            AT[j][i] = A[i][j];
    return AT;
}

Matrix multiply(const Matrix& A, const Matrix& B, int m, int p, int n) {
    Matrix C = createMatrix(m, n);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < p; k++) C[i][j] += A[i][k] * B[k][j];
        }
    }
    return C;
}

void jacobi(Matrix S, Matrix& V, vector<double>& d, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) V[i][j] = (i == j) ? 1.0 : 0.0;

    for (int iter = 0; iter < 100; iter++) {
        double max_val = 0;
        int p = 0, q = 1;
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                if (abs(S[i][j]) > max_val) { max_val = abs(S[i][j]); p = i; q = j; }
            }
        }
        if (max_val < EPS) break;

        double theta = 0.5 * atan2(2 * S[p][q], S[p][p] - S[q][q]);
        double c = cos(theta), s = sin(theta);
        
        double spp = S[p][p], sqq = S[q][q], spq = S[p][q];
        S[p][p] = c * c * spp + s * s * sqq + 2 * c * s * spq;
        S[q][q] = s * s * spp + c * c * sqq - 2 * c * s * spq;
        S[p][q] = S[q][p] = 0;

        for (int i = 0; i < n; i++) {
            if (i != p && i != q) {
                double sip = S[i][p], siq = S[i][q];
                S[i][p] = S[p][i] = c * sip + s * siq;
                S[i][q] = S[q][i] = -s * sip + c * siq;
            }
            double vip = V[i][p], viq = V[i][q];
            V[i][p] = c * vip + s * viq;
            V[i][q] = -s * vip + c * viq;
        }
    }
    for (int i = 0; i < n; i++) d[i] = S[i][i];
}

void printMatrix(string name, const Matrix& M, int rows, int cols) {
    cout << "\n" << name << " (" << rows << "x" << cols << "):" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double val = (abs(M[i][j]) < EPS) ? 0.0 : M[i][j];
            cout << setw(10) << val << " ";
        }
        cout << endl;
    }
}

int main() {
    int m, n;
    cout << "=== CHUONG TRINH PHAN RA SVD CHO MA TRAN CHU NHAT (m x n) ===\n";
    cout << "Nhap so hang m: "; cin >> m;
    cout << "Nhap so cot n: "; cin >> n;

    Matrix A = createMatrix(m, n);
    Matrix V = createMatrix(n, n);
    Matrix Sigma = createMatrix(m, n);
    Matrix U = createMatrix(m, m);
    vector<double> D_val(n);

    cout << "Nhap cac phan tu cho ma tran A (" << m << "x" << n << "):\n";
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cout << "A[" << i << "][" << j << "] = ";
            cin >> A[i][j];
        }
    }

    Matrix AT = transpose(A, m, n);
    Matrix ATA = multiply(AT, A, n, m, n);
    jacobi(ATA, V, D_val, n);

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (D_val[i] < D_val[j]) {
                swap(D_val[i], D_val[j]);
                for (int k = 0; k < n; k++) swap(V[k][i], V[k][j]);
            }
        }
    }

    for (int i = 0; i < min(m, n); i++) {
        Sigma[i][i] = (D_val[i] > EPS) ? sqrt(D_val[i]) : 0.0;
    }

    int rank = 0;
    for (int j = 0; j < min(m, n); j++) {
        if (Sigma[j][j] > EPS) {
            for (int i = 0; i < m; i++) {
                double sum = 0;
                for (int k = 0; k < n; k++) sum += A[i][k] * V[k][j];
                U[i][j] = sum / Sigma[j][j];
            }
            rank++;
        }
    }

    for (int j = rank; j < m; j++) {
        bool found = false;
        for (int k = 0; k < m && !found; k++) {
            for (int i = 0; i < m; i++) U[i][j] = (i == k) ? 1.0 : 0.0;

            for (int p = 0; p < j; p++) {
                double dot = 0;
                for (int i = 0; i < m; i++) dot += U[i][j] * U[i][p];
                for (int i = 0; i < m; i++) U[i][j] -= dot * U[i][p];
            }

            double norm = 0;
            for (int i = 0; i < m; i++) norm += U[i][j] * U[i][j];

            if (norm > EPS) {
                for (int i = 0; i < m; i++) U[i][j] /= sqrt(norm);
                found = true;
            }
        }
    }

    cout << fixed << setprecision(5);
    printMatrix("Matrix U", U, m, m);
    printMatrix("Matrix Sigma", Sigma, m, n);
    
    Matrix VT = transpose(V, n, n);
    printMatrix("Matrix VT", VT, n, n);

    Matrix USigma = multiply(U, Sigma, m, m, n);
    Matrix USigmaVT = multiply(USigma, VT, m, n, n);
    
    cout << "\nKiem tra A = U * Sigma * VT (phai giong ma tran A ban dau):" << endl;
    for(int i = 0; i < m; i++) {
        for(int j = 0; j < n; j++) {
            double val = (abs(USigmaVT[i][j]) < EPS) ? 0.0 : USigmaVT[i][j];
            cout << setw(10) << val << " ";
        }
        cout << endl;
    }

    return 0;
}