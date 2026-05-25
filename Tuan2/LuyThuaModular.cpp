// Lũy thừa Nhanh với phép chia lấy dư (Modular Exponentiation)
#include <iostream>
using namespace std;
long long modpow(long long x,long long n,long long m){
    if(n==0) return 1 % m;
    long long half = modpow(x, n/2, m);
    half = (half * half) % m;
    if(n%2 == 1) half = (half * x) % m;
    return half;
}
long long LuyThuaModular(long long x, long long n, long long m){
    if(n==0) return 1 % m;
    if(n%2==0){
        long long half = LuyThuaModular(x, n/2, m);
        return (half * half) % m;
    }
    else{
        return (x % m * LuyThuaModular(x, n-1, m)) % m;
    }
}
int main(){
    long long x, n, m;
    cin >> x >> n >> m;
    cout << x << "^" << n << " mod " << m << " = " << LuyThuaModular(x, n, m)<< endl;
    cout << x << "^" << n << " mod " << m << " = " << modpow(x, n, m);
    return 0;
}
