#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;
#define MAX 100

int Duong(int n, int a[MAX][MAX]){
    for(int i=0; i<n; i++){
        if(a[i][i] <= 0) return 0;
    }
    return 1;
}

int DoiXung(int n, int a[MAX][MAX]){
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(a[i][j] != a[j][i]) return 0;
        }
    }
    return 1;
} 

void PhanRa(int a[MAX][MAX], int n){
    double l[MAX][MAX] = {0}; 
    
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++) l[i][j] = 0;
    }

    for(int i=0; i<n; i++){
        for(int j=0; j<=i; j++){
            double sum = 0;
            
            if(j == i) { 
                for(int k=0; k<j; k++) {
                    sum += pow(l[j][k], 2);
                }
                double val = a[j][j] - sum;
                if(val <= 0) {
                    cout << "\n[LOI]: Ma tran khong xac dinh duong!" << endl;
                    return;
                }
                l[j][j] = sqrt(val);
            } else { 
                for(int k=0; k<j; k++) {
                    sum += (l[i][k] * l[j][k]);
                }
                l[i][j] = (a[i][j] - sum) / l[j][j];
            }
        }
    }
    
    cout << "\n" << string(50, '-') << endl;
    cout << "KET QUA PHAN RA CHOLESKY (A = L * L^T)" << endl;
    cout << string(50, '-') << endl;

    cout << fixed << setprecision(2);

    cout << "\nMa tran L (tam giac duoi):" << setw(n * 10 - 5) << "" << "Ma tran LT (tam giac tren):" << endl;
    
    for(int i=0; i<n; i++){
        cout << "|";
        for(int j=0; j<n; j++){
            cout << setw(8) << l[i][j] << " ";
        }
        cout << "|";

        cout << "    ";

        cout << "|";
        for(int j=0; j<n; j++){
            cout << setw(8) << l[j][i] << " ";
        }
        cout << "|";
        cout << endl;
    }
    cout << string(50, '-') << endl;
}   

int main(){
    int n;
    int a[MAX][MAX];
    
    cout << "Nhap kich thuoc ma tran n: ";
    cin >> n;
    
    cout << "Nhap cac phan tu cua ma tran A:" << endl;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            cout << "A[" << i << "][" << j << "] = ";
            cin >> a[i][j];
        }
    }
    
    if(DoiXung(n,a) == 0) {
        cout << "\n=> Ma tran khong doi xung!" << endl;
    } else if(Duong(n,a) == 0) {
        cout << "\n=> Ma tran co phan tu duong cheo <= 0 (khong xac dinh duong)!" << endl;
    } else {
        PhanRa(a,n);
    }
    
    return 0;
}