#include <bits/stdc++.h>
using namespace std;
using i64=long long;
int n,m;
int gcd(int a,int b){
    return b==0?a:gcd(b,a%b);
}
i64 exgcd(i64 a,i64 b,i64 &x,i64 &y){
    if(b==0){x=1;y=0;return a;}
    i64 g=exgcd(b,a%b,x,y);
    i64 t=x;x=y;y=t-a/b*y;
    return g;
}
void solve() {
    cin>>n>>m;
    vector<i64>a(n);
    i64 suma=0;
    for(int i=0;i<n;i++){
        cin>>a[i];
        suma+=a[i];
    }
    int d=gcd(n-1,m);
    int l=suma%d;
    i64 W=1LL*n*(m-1);
    i64 sumb=W-(W-l)%d;
    i64 delta=W-sumb;
    vector<i64>w(n);
    i64 sw=0;
    for(int i=0;i<n;i++){
        i64 b=m-1;
        if(i==n-1) b-=delta;
        w[i]=((b-a[i])%m+m)%m;
        sw+=w[i];
    }
    int M=m/d;
    i64 K=0;
    if(M>1){
        i64 A=(n-1)/d;
        i64 B=(sw/d)%M;
        i64 x,y;
        exgcd(A%M,M,x,y);
        x=(x%M+M)%M;
        K=B*x%M;
    }
    for(int i=0;i<n;i++){
        cout<<(K-w[i]+m)%m<<" \n"[i==n-1];
    }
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
