#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

#define MAX 100
#define EPS 1e-5

int kiemTraDoiXung(int n, double a[MAX][MAX]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (abs(a[i][j] - a[j][i]) > EPS) return 0;
        }
    }
    return 1;
}

void phanRaLDLT(double a[MAX][MAX], int n) {
    double l[MAX][MAX];
    double d[MAX];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) l[i][j] = 1.0;
            else l[i][j] = 0.0;
        }
    }

    for (int j = 0; j < n; j++) {
        double tongD = 0;
        for (int k = 0; k < j; k++) {
            tongD += l[j][k] * l[j][k] * d[k];
        }
        d[j] = a[j][j] - tongD;

        if (abs(d[j]) < EPS) {
            cout << "Loi: Ma tran khong the phan ra LDLT!" << endl;
            return;
        }

        for (int i = j + 1; i < n; i++) {
            double tongL = 0;
            for (int k = 0; k < j; k++) {
                tongL += l[i][k] * l[j][k] * d[k];
            }
            l[i][j] = (a[i][j] - tongL) / d[j];
        }
    }

    cout << fixed << setprecision(4);
    cout << "\n--- KET QUA PHAN RA LDLT ---" << endl;

    cout << "Ma tran D:" << endl;
    for (int i = 0; i < n; i++) cout << d[i] << "\t";

    cout << "\n\nMa tran L:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cout << l[i][j] << "\t";
        }
        cout << endl;
    }
}

int main() {
    int n;
    double a[MAX][MAX];

    cout << "Nhap cap ma tran n: ";
    cin >> n;

    cout << "Nhap ma tran A:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> a[i][j];
        }
    }

    if (!kiemTraDoiXung(n, a)) {
        cout << "Ma tran khong doi xung!" << endl;
    } else {
        phanRaLDLT(a, n);
    }

    return 0;
}