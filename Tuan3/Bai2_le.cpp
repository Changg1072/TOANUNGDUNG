/*
câu 2: c++ ( hàm)
làm những công việc sau m = 350 , n = 550
m = 550, n = 750
a, tìm số lượng số nguyên tố trong khoảng từ m đến n
b, trong các số nguyên tố vừa tìm thì số nào gần vs số 
416
636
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
int cau_a(int m,int n,int a[]){
    int count = 0;
    for(int i =m; i <=n;i++){
        if(sont(i)){
            a[count]= i;
            count++;
        }
    }
    return count;
}
int cau_b(int m,int n,int x){
    int a[1000];
    int ca = cau_a(m,n,a);
    int cantren = n;
    int canduoi = m;
    for(int i = 0;i<ca;i++){
        if(a[i]>=x){
            cantren = a[i];
            break;
        }
    }
    for(int i = ca -1 ;i >=0;i--){
        if(a[i]<=x){
            canduoi = a[i];
            break;
        }
    }
    if((x - canduoi) <= (cantren - x)){
        return canduoi;
    }
    else{
        return cantren;
    }
}
int main(){
    int m1 = 350, n1 = 550;
    int a[1000];
    cout << "De le: " << endl;
    int ca1 = cau_a(m1,n1,a);
    cout << "Cau a: So luong so nguyen to tu " << m1 << " den " << n1 << " la: " << ca1 << endl;
    int x = 416;
    int cb1 = cau_b(m1,n1,x);
    return 0;
}

