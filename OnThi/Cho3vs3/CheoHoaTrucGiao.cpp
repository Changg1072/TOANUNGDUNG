#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>

using namespace std;

const double EPS = 1e-15;
const int n = 3; // Cố định kích thước 3x3

bool laDoiXung(const vector<vector<double>>& a) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (abs(a[i][j] - a[j][i]) > 1e-9) return false;
        }
    }
    return true;
}

void tinhCheoHoaTrucGiao(vector<vector<double>> A, vector<vector<double>>& P, vector<double>& D) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) P[i][j] = (i == j) ? 1.0 : 0.0;

    int iter = 0;
    while (iter < 100) {
        double max_val = 0;
        int p = 0, q = 1;
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                if (abs(A[i][j]) > max_val) {
                    max_val = abs(A[i][j]);
                    p = i; q = j;
                }
            }
        }
        if (max_val < EPS) break;

        double theta = 0.5 * atan2(2 * A[p][q], A[p][p] - A[q][q]);
        double c = cos(theta), s = sin(theta);

        double app = A[p][p], aqq = A[q][q], apq = A[p][q];
        A[p][p] = c * c * app + s * s * aqq + 2 * c * s * apq;
        A[q][q] = s * s * app + c * c * aqq - 2 * c * s * apq;
        A[p][q] = A[q][p] = 0;

        for (int i = 0; i < n; i++) {
            if (i != p && i != q) {
                double aip = A[i][p], aiq = A[i][q];
                A[i][p] = A[p][i] = c * aip + s * aiq;
                A[i][q] = A[q][i] = -s * aip + c * aiq;
            }
            double vip = P[i][p], viq = P[i][q];
            P[i][p] = c * vip + s * viq;
            P[i][q] = -s * vip + c * viq;
        }
        iter++;
    }
    for (int i = 0; i < n; i++) D[i] = A[i][i];
}

int main() {
    vector<vector<double>> A(n, vector<double>(n));
    vector<vector<double>> P(n, vector<double>(n));
    vector<double> D(n);

    cout << "Nhap cac phan tu cua ma tran A (3x3):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> A[i][j];

    if (!laDoiXung(A)) {
        cout << "\nLoi: Ma tran phai doi xung!\n";
        return 0;
    }

    tinhCheoHoaTrucGiao(A, P, D);
    cout << fixed << setprecision(6);
    cout << "\n1. Ma tran truc giao P:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << setw(12) << P[i][j] << " ";
        cout << endl;
    }
    cout << "\n2. Ma tran duong cheo D:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << setw(12) << (i == j ? D[i] : 0.0) << " ";
        cout << endl;
    }
    return 0;
}