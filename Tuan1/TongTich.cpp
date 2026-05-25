//Liệt kê và tính tổng, tích của các ước số (list and sum, product of factors)
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;
void Tinh(int n){
    if (n < 1) return;
    vector<int> lietke;
    for(int i=1; i*i<=n; i++){
        if(n%i==0){
            lietke.push_back(i);
            if(i!=n/i){
                lietke.push_back(n/i);
            }
        }
    }
    int temp = n;
    int tongSL =1;
    long long tongUS =1;
    if(n%2==0){
        int count =0;
        while(n%2==0){
            count++;
            n/=2;
        }
        tongSL*=(count+1); 
        tongUS*=(pow(2,count+1)-1)/(2-1);
    }
    for(int i =3; i*i<=n; i+=2){
        int count =0;
        if(n%i==0){
            while(n%i==0){
                count++;
                n/=i;
            }
            tongSL*=(count+1);
            tongUS*=(pow(i,count+1)-1)/(i-1);
        }
    }
    if(n>1){
        tongSL*=2;
        tongUS*=(n+1); //(n*n - 1) / (n - 1)
    }

    cout << "Cac uoc so la: ";
    for(auto i :lietke){
        cout <<i << " ";
    }
    cout << endl;
    cout << "TongUS = " << tongUS << endl;
    cout << "TichUS = " << (long long)(pow(temp,(tongSL/2.0)));
}
int main(){
    int n;
    cin>>n;
    Tinh(n);
    return 0;
}