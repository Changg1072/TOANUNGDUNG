//phân tích thừa số nguyên tố (prime factorization)
#include <iostream>
#include <vector>
using namespace std;
void prime(int n){
    if (n <= 1) return;
    if(n%2==0){
        int count =0;
        while(n%2==0){
            count++;
            n/=2;
        }
        cout << 2 <<"^" << count;
        if(n>1) cout << "*";
    }
    for(int i =3; i*i<=n; i+=2){
        int count =0;
        if(n%i==0){
            while(n%i==0){
                count++;
                n/=i;
            }
            cout << i <<"^" << count;
            if(n>1) cout << "*";
        }
    }
    if(n>1){
        cout << n << "^1";
    }
}
int main(){
    int n;
    cin>>n;
    prime(n); 
    return 0;
}