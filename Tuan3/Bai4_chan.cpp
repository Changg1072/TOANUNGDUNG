/*
câu 4: cho số nguyên dương n = 82300
n = 25000
đề 1: tính số lượng các ước số của số nguyên dương n trong các ước số của n đấy có bao nhiêu số nguyên tố, liệt kê và tính tổng các ước số này
b, tìm các số lượng hoàn hảo giữa 1-n 
đề 2: tìm số lượng các số nguyên dương giữa 1-n là số nguyên tố cùng nhau vs n, liệt kê và tính tổng của chúng 
b, tìm số nguyên tố gần nhất vs số n + 1 nhất
*/
#include <iostream>
using namespace std;
int sont(int n){
    if(n<2) return 0;
    for(int i=2;i*i<=n;i++){
        if(n%i==0) return 0;
    }
    return 1;
}
bool sohoanhao(int n){
    if(n<=1) return false;
    int sum =1; 
    for(int i=2; i*i<=n;i++){
        if(n%i==0){
            sum+=i;
            if(i!=n/i){
                sum+=(n/i);
            }
        }
    }
    return (sum==n);
}
int UCLN (int a,int b){
    if(b==0) return a;
    return UCLN(b,a%b);
}
void cau_a_chan(int n){
    long long sum = 0;
    int count = 0;
    cout << "Cac so nguyen to cung nhau voi " << n << " la: ";
    for(int i =1;i<= n;i++){
        if(UCLN(i,n) == 1){
            cout << i << " ";
            sum += i;
            count++;
        }
    }
    cout << "\nSo luong so nguyen to cung nhau voi " << n << " la: " << count << endl;
    cout << "Tong cac so nguyen to cung nhau voi " << n << " la: " << sum << endl;
}
void cau_b_chan(int n){
    n +=1;
    int cantren,canduoi;
    for(int i = n + 1;;i++){
        if(sont(i)){
            cantren = i;
            break;
        }
    }
    for(int i = n -1 ;i >= 1;i--){
        if(sont(i)){
            canduoi = i;
            break;
        }
    }
    if((n - canduoi) <= (cantren - n)){
        cout << "So nguyen to gan nhat voi " << n + 1 << " la: " << canduoi << endl;
    }
    else{
        cout << "So nguyen to gan nhat voi " << n + 1 << " la: " << cantren << endl;
    }
}
int main(){
    cout << endl << "De chan: " << endl;
    int n = 25000;
    cau_a_chan(n);
    cau_b_chan(n);
    return 0;
}