//tìm số lượng ước số (number of factors)
#include <iostream>
using namespace std;
void SLUocSo(int n){
    if (n < 1) return;
    int ketqua =1;
    if(n%2==0){
        int count =0;
        while(n%2==0){
            count++;
            n/=2;
        }
        ketqua*=(count+1); 
    }
    for(int i =3; i*i<=n; i+=2){
        int count =0;
        if(n%i==0){
            while(n%i==0){
                count++;
                n/=i;
            }
            ketqua*=(count+1);
        }
    }
    if(n>1){
        ketqua*=2;
    }
    cout << ketqua;
}
int main(){
    int n;
    cin>>n;
    SLUocSo(n);
    return 0;
}