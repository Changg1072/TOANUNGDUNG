/*
câu 1: c++ ( hàm)
với n = 211 
n = 251 ( đề 2)
a, tìm số nguyên tố gần n nhất 
Lưu ý : là số cận trên or cận dưới 
b, cho tập m { ...} sao cho i từ 1 đến 9000 . 
Là tập chứa các số nguyên tố cùng nhau so với n. 
hãy xác định có bao nhiêu phần tử thuộc m là số hoàn hảo.
Liệt kê và tính tổng của chúng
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
int cau_a(int n){
    int cantren = n;
    int canduoi = n;
    for(int i = n -1 ;i >= 1;i--){
        if(sont(i)){
            canduoi = i;
            break;
        }
    }
    for(int i = n + 1;i <= n+ 1000; i++){
        if(sont(i)){
            cantren = i;
            break;
        }
    }
    if((n - canduoi) <= (cantren - n)){
        return canduoi;
    }
    else{
        return cantren;
    }
}
int UCLN (int a,int b){
    if(b==0) return a;
    return UCLN(b,a%b);
}
void cau_b(int n){
    int count = 0;
    int sum = 0;
    long long dem = 0;
    int i = 1;
    while(count<=9000){
        if(sohoanhao(i)){
            dem++;
        }
        if(UCLN(i,n) == 1){
            if(sohoanhao(i)){
                sum += i;
                cout << i << " ";
            }
            count++;
        }
        i++;
    }
    cout << endl << "So Luong so hoan hao "<< dem << endl;
    cout << "Tong cac so hoan hao: " << sum << endl;
}
int main (){
    cout << "De le: " << endl;
    int n = 211;
    cout << "So nguyen to gan nhat voi " << n << " la: " << cau_a(n) << endl;
    cout << "Cac so nguyen to cung nhau voi " << n << " la so hoan hao: ";
    cau_b(n);
    cout << endl << "De chan: " << endl;
    n = 251;
    cout << "So nguyen to gan nhat voi " << n << " la: " << cau_a(n) << endl;
    cout << "Cac so nguyen to cung nhau voi " << n << " la so hoan hao: ";
    cau_b(n);
    return 0;
}