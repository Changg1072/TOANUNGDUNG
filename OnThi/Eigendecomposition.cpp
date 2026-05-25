#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;

const double EPS = 1e-5;

typedef vector<vector<double>> Matrix;

Matrix taoMaTran(int n) {
    return vector<vector<double>>(n, vector<double>(n, 0.0));
}

Matrix nhanMaTran(const Matrix& A, const Matrix& B, int n) {
    Matrix C = taoMaTran(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

Matrix chuyenVi(const Matrix& A, int n) {
    Matrix res = taoMaTran(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            res[i][j] = A[j][i];
        }
    }
    return res;
}

bool kiemTraDoiXung(const Matrix& A, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (abs(A[i][j] - A[j][i]) > EPS) return false;
        }
    }
    return true;
}

void cheoHoaJacobi(Matrix A, Matrix& P, Matrix& D, int n) {
    for (int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            P[i][j] = (i == j) ? 1.0 : 0.0;
        }
    }

    for (int iter = 0; iter < 100; iter++) {
        double max_val = 0;
        int p = 0, q = 1;
        
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                if (abs(A[i][j]) > max_val) { 
                    max_val = abs(A[i][j]); 
                    p = i; 
                    q = j; 
                }
            }
        }
        
        if (max_val < EPS) break;

        double theta = 0.5 * atan2(2 * A[p][q], A[p][p] - A[q][q]);
        double c = cos(theta), s = sin(theta);
        
        double app = A[p][p], aqq = A[q][q], apq = A[p][q];
        A[p][p] = c * c * app + s * s * aqq + 2 * c * s * apq;
        A[q][q] = s * s * app + c * c * aqq - 2 * c * s * apq;
        A[p][q] = A[q][p] = 0.0;

        for (int i = 0; i < n; i++) {
            if (i != p && i != q) {
                double aip = A[i][p], aiq = A[i][q];
                A[i][p] = A[p][i] = c * aip + s * aiq;
                A[i][q] = A[q][i] = -s * aip + c * aiq;
            }
            double pip = P[i][p], piq = P[i][q];
            P[i][p] = c * pip + s * piq;
            P[i][q] = -s * pip + c * piq;
        }
    }
    D = A;
}

void inMaTran(string ten, const Matrix& M, int n) {
    cout << "\n" << ten << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double val = (abs(M[i][j]) < EPS) ? 0.0 : M[i][j];
            cout << setw(12) << val << " ";
        }
        cout << endl;
    }
}

int main() {
    int n;
    cout << "=== CHUONG TRINH CHEO HOA MA TRAN DOI XUNG (n x n) ===\n";
    cout << "Nhap kich thuoc ma tran vuong n: ";
    cin >> n;

    Matrix A = taoMaTran(n);
    Matrix P = taoMaTran(n);
    Matrix D = taoMaTran(n);

    cout << "Nhap cac phan tu cho ma tran DOI XUNG A (" << n << "x" << n << "):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << "A[" << i << "][" << j << "] = ";
            cin >> A[i][j];
        }
    }

    if (!kiemTraDoiXung(A, n)) {
        cout << "\n[CANH BAO] Ma tran ban nhap KHONG doi xung.\n";
        cout << "Chi ap dung Jacobi cho ma tran doi xung!" << endl;
        return 1;
    }

    cheoHoaJacobi(A, P, D, n);

    cout << fixed << setprecision(5);
    inMaTran("Ma tran D (tri rieng)", D, n);
    inMaTran("Ma tran P (vector rieng)", P, n);

    Matrix P_inv = chuyenVi(P, n);
    inMaTran("Ma tran P^-1", P_inv, n);

    Matrix PD = nhanMaTran(P, D, n);
    Matrix PDP_inv = nhanMaTran(PD, P_inv, n);
    
    cout << "\nKiem tra A = P * D * P^-1:\n";
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            double val = (abs(PDP_inv[i][j]) < EPS) ? 0.0 : PDP_inv[i][j];
            cout << setw(12) << val << " ";
        }
        cout << endl;
    }

    return 0;
}