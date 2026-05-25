#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>
#include <string>

using namespace std;
double EPS = 1e-5;
typedef vector<vector<double>> MaTran;

MaTran taoMaTran(int hang, int cot) {
    return vector<vector<double>>(hang, vector<double>(cot, 0.0));
}

MaTran chuyenVi(const MaTran& A, int hang, int cot) {
    MaTran AT = taoMaTran(cot, hang);
    for (int i = 0; i < hang; i++)
        for (int j = 0; j < cot; j++)
            AT[j][i] = A[i][j];
    return AT;
}

MaTran nhanMaTran(const MaTran& A, int rA, int cA, const MaTran& B, int rB, int cB) {
    MaTran C = taoMaTran(rA, cB);
    for (int i = 0; i < rA; i++) {
        for (int j = 0; j < cB; j++) {
            for (int k = 0; k < cA; k++) C[i][j] += A[i][k] * B[k][j];
        }
    }
    return C;
}

void thuatToanJacobi(MaTran S, MaTran& V, vector<double>& d, int n) {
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

void inMaTran(string ten, const MaTran& M, int hang, int cot) {
    cout << "\n" << ten << endl;
    for (int i = 0; i < hang; i++) {
        for (int j = 0; j < cot; j++) {
            double gia_tri = M[i][j];
            if (abs(gia_tri) < 1e-5) gia_tri = 0.0;
            cout << setw(12) << gia_tri << " ";
        }
        cout << endl;
    }
}

int main() {
    int m, n;
    cout << "Nhap so hang m: "; cin >> m;
    cout << "Nhap so cot n: "; cin >> n;

    MaTran A = taoMaTran(m, n);
    cout << "Nhap ma tran A (" << m << "x" << n << "):\n";
    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) cin >> A[i][j];

    MaTran AT = chuyenVi(A, m, n);
    MaTran ATA = nhanMaTran(AT, n, m, A, m, n);
    MaTran V = taoMaTran(n, n);
    vector<double> tri_rieng(n);
    thuatToanJacobi(ATA, V, tri_rieng, n);

    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (tri_rieng[i] < tri_rieng[j]) {
                swap(tri_rieng[i], tri_rieng[j]);
                for (int k = 0; k < n; k++) swap(V[k][i], V[k][j]);
            }
        }
    }

    MaTran Sigma = taoMaTran(m, n);
    int r = min(m, n);
    for (int i = 0; i < r; i++)
        Sigma[i][i] = (tri_rieng[i] > EPS) ? sqrt(tri_rieng[i]) : 0;

    MaTran U = taoMaTran(m, m);
    for (int j = 0; j < r; j++) {
        if (Sigma[j][j] > EPS) {
            for (int i = 0; i < m; i++) {
                double sum = 0;
                for (int k = 0; k < n; k++) sum += A[i][k] * V[k][j];
                U[i][j] = sum / Sigma[j][j];
            }
        }
    }

    MaTran VT = chuyenVi(V, n, n);
    cout << fixed << setprecision(5);
    inMaTran("Ma tran U (m x m):", U, m, m);
    inMaTran("Ma tran Sigma (m x n):", Sigma, m, n);
    inMaTran("Ma tran V^T (n x n):", VT, n, n);
    MaTran UD = nhanMaTran(U, m, m, Sigma, m, n);
    MaTran UDVT = nhanMaTran(UD, m, n, VT, n, n);
    inMaTran("Kiem tra A = U * Sigma * V^T:", UDVT, m, n);
    return 0;
}