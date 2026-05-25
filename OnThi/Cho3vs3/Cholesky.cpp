#include <iostream>
#include <cmath>
using namespace std;

const int n = 3;

bool laDoiXung(int a[n][n]) {
    for(int i=0; i<n; i++)
        for(int j=0; j<n; j++)
            if(a[i][j] != a[j][i]) return false;
    return true;
}

void PhanRaCholesky(int a[n][n]) {
    double l[n][n] = {0};
    for(int i=0; i<n; i++) {
        for(int j=0; j<=i; j++) {
            double sum = 0;
            if(j == i) {
                for(int k=0; k<j; k++) sum += pow(l[j][k], 2);
                if(a[j][j] - sum <= 0) {
                    cout << "Loi: Ma tran khong xac dinh duong!" << endl;
                    return;
                }
                l[j][j] = sqrt(a[j][j] - sum);
            } else {
                for(int k=0; k<j; k++) sum += (l[i][k] * l[j][k]);
                l[i][j] = (a[i][j] - sum) / l[j][j];
            }
        }
    }

    cout << "\nMa tran L (ben trai) va L^T (ben phai):\n";
    for(int i=0; i<n; i++) {
        cout << "| ";
        for(int j=0; j<n; j++) cout << l[i][j] << " ";
        cout << "|\t| ";
        for(int j=0; j<n; j++) cout << l[j][i] << " ";
        cout << "|" << endl;
    }
}

int main() {
    int a[n][n];
    cout << "Nhap ma tran A (3x3):\n";
    for(int i=0; i<n; i++)
        for(int j=0; j<n; j++) cin >> a[i][j];

    if(!laDoiXung(a)) cout << "Ma tran khong doi xung!" << endl;
    else PhanRaCholesky(a);
    return 0;
}