#include <bits/stdc++.h>
using namespace std;
const int N = 1e6 + 10;
int a[N];
int gcd(int a, int b){
    if(b == 0)return a;
    return gcd(b, a % b);
}
int lcm(int a, int b){
    return a / gcd(a, b) * b;
}
void Main(){
    int n;
    cin >> n;
    int ans = 1;
    for(int i = 1; i <= n; i++)cin >> a[i];
    for(int i = 1; i < n; i++){
        if(a[i + 1] % a[i] != 0){
            ans = lcm(ans, a[i] / gcd(a[i], a[i + 1]));
        }
    }
    cout << ((ans == 0) ? 114514 : ans) << endl;
}
int main(){
    int T;
    cin >> T;
    while(T--)Main();
    return 0;
}

