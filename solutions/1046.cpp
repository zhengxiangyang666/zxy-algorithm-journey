#include <bits/stdc++.h>
using namespace std;
using i64=long long;
int n,m;
int gcd(int a,int b){
    return b==0?a:gcd(b,a%b);
}
void solve() {
    cin>>n>>m;
    vector<int>a(n);
    i64 suma=0;
    for(int i=0;i<n;i++){
        cin>>a[i];
        suma+=a[i];
    }
    int d=gcd(n-1,m);
    int l=suma%d;
    i64 w=1LL*n*(m-1);
    i64 sumb=w-(w-l)%d;
    cout<<sumb<<endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while (t--) {
      solve();
    }
    return 0;
}
