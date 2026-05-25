//Phân tích thừa số nguyên tố(Euler's totient function)
#include <iostream>
using namespace std;
int sont(int n){
    if(n<2) return 0;
    for(int i=2;i*i<=n;i++){
        if(n%i==0) return 0;
    }
    return 1;
}
int UCLN (int a,int b){
    if(b==0) return a;
    return UCLN(b,a%b);
}
int phi(int n){
    int result = n;
    for(int p=2;p*p<=n;p++){
        if(n%p==0 && sont(p)){ 
            result -= result / p;
            while(n%p==0) n/=p;
        }
    }
    if (n > 1) {
        result -= result / n;
    }
    return result;
}
void dem(int n){
    cout << "Cac so nguyen to cung nhau voi " << n << " la: ";
    for(int i = 1;i<n;i++){
        if(UCLN(i,n) == 1){
            cout << i << " ";
        }
    }
}
int main(){
    int n;
    cin >> n;
    cout << "phi(" << n << ") = " << phi(n) << endl;
    cout << n << " co phai la so nguyen to khong? :" << endl;
    cout << "   Cach 1: Truyen thong" << endl;
    cout << (sont(n) ? "Day la so nguyen to" : "Day khong phai la so nguyen to") << endl;
    cout << "   Cach 2: Bang phi function" << endl;
    cout << (phi(n) == n - 1 ? "Day la so nguyen to" : "Day khong phai la so nguyen to") << endl;
    dem(n);
    return 0;
}