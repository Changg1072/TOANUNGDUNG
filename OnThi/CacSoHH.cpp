#include <iostream>

using namespace std;

bool isPrime(long long num) {
    if (num < 2) return false;
    if (num == 2 || num == 3) return true;
    if (num % 2 == 0 || num % 3 == 0) return false;
    
    for (long long i = 5; i * i <= num; i += 6) {
        if (num % i == 0 || num % (i + 2) == 0) return false;
    }
    return true;
}

void printPerfectNumbers(long long n) {
    cout << "Cac so hoan hao khong vuot qua " << n << " la:\n";
    
    for (int p = 2; p <= 31; p++) {
        if (isPrime(p)) {
            long long mersenne = (1LL << p) - 1; 
            
            if (isPrime(mersenne)) {
                long long perfectNumber = (1LL << (p - 1)) * mersenne; 
                
                if (perfectNumber <= n) {
                    cout << perfectNumber << " ";
                } else {
                    break; 
                }
            }
        }
    }
    cout << endl;
}

int main() {
    long long n;
    cout << "Nhap N: ";
    cin >> n;

    printPerfectNumbers(n);

    return 0;
}