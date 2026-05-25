#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>

using namespace std;

const int n = 3;
double EPS = 1e-5;
typedef vector<vector<double>> Matrix;

Matrix multiply(const Matrix& A, const Matrix& B) {
    Matrix C(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++) C[i][j] += A[i][k] * B[k][j];
    return C;
}

Matrix inverse(Matrix A) {
    Matrix res(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; i++) res[i][i] = 1.0;
    for (int i = 0; i < n; i++) {
        double pivot = A[i][i];
        for (int j = 0; j < n; j++) { A[i][j] /= pivot; res[i][j] /= pivot; }
        for (int k = 0; k < n; k++) {
            if (k != i) {
                double f = A[k][i];
                for (int j = 0; j < n; j++) { A[k][j] -= f * A[i][j]; res[k][j] -= f * res[i][j]; }
            }
        }
    }
    return res;
}

void compute(Matrix A, Matrix& P, Matrix& D) {
    for (int i = 0; i < n; i++) P[i][i] = 1.0;
    for (int iter = 0; iter < 100; iter++) {
        int p = 0, q = 1; double max_v = 0;
        for (int i = 0; i < n - 1; i++)
            for (int j = i + 1; j < n; j++)
                if (abs(A[i][j]) > max_v) { max_v = abs(A[i][j]); p = i; q = j; }
        if (max_v < EPS) break;
        double theta = 0.5 * atan2(2 * A[p][q], A[p][p] - A[q][q]);
        double c = cos(theta), s = sin(theta);
        double app = A[p][p], aqq = A[q][q], apq = A[p][q];
        A[p][p] = c*c*app + s*s*aqq + 2*c*s*apq;
        A[q][q] = s*s*app + c*c*aqq - 2*c*s*apq;
        A[p][q] = A[q][p] = 0;
        for (int i = 0; i < n; i++) {
            if (i != p && i != q) {
                double aip = A[i][p], aiq = A[i][q];
                A[i][p] = A[p][i] = c*aip + s*aiq;
                A[i][q] = A[q][i] = -s*aip + c*aiq;
            }
            double pip = P[i][p], piq = P[i][q];
            P[i][p] = c*pip + s*piq; P[i][q] = -s*pip + c*piq;
        }
    }
    D = A;
}

int main() {
    Matrix A(n, vector<double>(n)), P(n, vector<double>(n, 0.0)), D;
    cout << "Nhap ma tran A (3x3):\n";
    for(int i=0; i<n; i++) for(int j=0; j<n; j++) cin >> A[i][j];

    compute(A, P, D);
    cout << fixed << setprecision(4) << "\nMatrix D (Eigenvalues):\n";
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) cout << setw(10) << (i==j? D[i][j] : 0.0) << " ";
        cout << endl;
    }
    
    Matrix P_inv = inverse(P);
    Matrix check = multiply(multiply(P, D), P_inv);
    cout << "\nKiem tra lai A = P*D*P^-1:\n";
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) cout << setw(10) << check[i][j] << " ";
        cout << endl;
    }
    return 0;
}