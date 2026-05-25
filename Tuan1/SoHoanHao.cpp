//số hoàn hảo (perfect number)
#include <iostream>
using namespace std;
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
int main(){
    int n;
    cin>>n;
    if(sohoanhao(n)){
        cout<< n<< " la so hoan hao";
    }
    else{
        cout<< n<< " khong la so hoan hao";
    }
    return 0;
}