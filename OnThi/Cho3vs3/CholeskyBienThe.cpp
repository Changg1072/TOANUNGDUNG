#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

const int n = 3;
const double EPS = 1e-15;

void PhanRaLDLT(double a[n][n]) {
    double l[n][n] = {0}, d[n] = {0};
    for (int i = 0; i < n; i++) l[i][i] = 1.0;

    for (int j = 0; j < n; j++) {
        double tongD = 0;
        for (int k = 0; k < j; k++) tongD += l[j][k] * l[j][k] * d[k];
        d[j] = a[j][j] - tongD;

        if (abs(d[j]) < EPS) {
            cout << "Loi: Khong the phan ra LDL^T!" << endl;
            return;
        }

        for (int i = j + 1; i < n; i++) {
            double tongL = 0;
            for (int k = 0; k < j; k++) tongL += l[i][k] * l[j][k] * d[k];
            l[i][j] = (a[i][j] - tongL) / d[j];
        }
    }

    cout << fixed << setprecision(4) << "\n--- KET QUA LDL^T ---";
    cout << "\nMa tran duong cheo D: ";
    for (int i = 0; i < n; i++) cout << d[i] << "  ";
    cout << "\n\nMa tran tam giac duoi L:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) cout << l[i][j] << "\t";
        cout << endl;
    }
}

int main() {
    double a[n][n];
    cout << "Nhap ma tran A (3x3):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) cin >> a[i][j];
    PhanRaLDLT(a);
    return 0;
}