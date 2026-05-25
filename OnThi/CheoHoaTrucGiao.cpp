#include <iostream>
#include <cmath>
#include <iomanip>
#include <vector>

using namespace std;

const double EPS = 1e-15;

bool laDoiXung(int n, const vector<vector<double>>& a) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (abs(a[i][j] - a[j][i]) > 1e-9) return false;
        }
    }
    return true;
}

void tinhCheoHoaTrucGiao(int n, vector<vector<double>> A, vector<vector<double>>& P, vector<double>& D) {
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
    int n;
    cout << "Nhap cap cua ma tran vuong n: ";
    cin >> n;

    vector<vector<double>> A(n, vector<double>(n));
    vector<vector<double>> P(n, vector<double>(n));
    vector<double> D(n);

    cout << "Nhap cac phan tu cua ma tran A:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << "A[" << i << "][" << j << "] = ";
            cin >> A[i][j];
        }
    }

    if (!laDoiXung(n, A)) {
        cout << "\nLoi: Ma tran phai doi xung moi co the cheo hoa truc giao!\n";
        return 0;
    }

    tinhCheoHoaTrucGiao(n, A, P, D);

    cout << fixed << setprecision(6);
    cout << "\n1. Ma tran truc giao P (cac vector rieng truc chuan):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << setw(12) << P[i][j] << " ";
        cout << endl;
    }

    cout << "\n2. Ma tran duong cheo D (cac tri rieng):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) cout << setw(12) << D[i] << " ";
            else cout << setw(12) << 0.0 << " ";
        }
        cout << endl;
    }

    cout << "\n3. Ma tran P chuyen vi (PT = P^-1):\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << setw(12) << P[j][i] << " ";
        cout << endl;
    }

    return 0;
}