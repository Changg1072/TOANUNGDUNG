// Phép Tính chia lấy dư (Modular arthmetic)
//(x + y)mod m = (x mod m + y mod m) mod m 
//(x - y)mod m = (x mod m - y mod m) mod m
//(x * y)mod m = ((x mod m) * (y mod m)) mod m
//(x^n)mod m = ((x mod m)^n) mod m
#include <iostream>
using namespace std;

long long bipow(long long x, long long n, long long m){
    long long res = 1;
    x %= m;
    while(n){
        if(n & 1) res = (res * x) % m;
        x = (x * x) % m;
        n >>= 1;
    }
    return res;
}

int main(){
    long long x, y, n, m;
    
    cout << "Nhap x y m: "; 
    cin >> x >> y >> m;

    cout << "(" << x << " + " << y << ") % " << m << " = " << (x + y) % m << endl;
    cout << "(" << x << " % " << m << " + " << y << " % " << m << ") % " << m << " = " << ((x % m) + (y % m)) % m << endl;

    cout << "(" << x << " - " << y << ") % " << m << " = " << (x - y + m) % m << endl; 
    cout << "(" << x << " % " << m << " - " << y << " % " << m << ") % " << m << " = " << ((x % m - y % m + m) % m) << endl;

    cout << "(" << x << " * " << y << ") % " << m << " = " << (x * y) % m << endl;
    cout << "(" << x << " % " << m << " * " << y << " % " << m << ") % " << m << " = " << ((x % m) * (y % m)) % m << endl;

    cout << "Nhap x n m: "; 
    cin >> x >> n >> m;

    cout << "(" << x << " ^ " << n << ") % " << m << " = " << bipow(x, n, m) << endl;

    long long res = 1;
    for (int i = 1; i <= n; i++){
        res = ((res % m) * (x % m)) % m;
    }
    cout << "((" << x << " % " << m << ")^" << n << ") % " << m << " = " << res << endl;

    return 0;
}