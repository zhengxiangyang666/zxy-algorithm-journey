#include <bits/stdc++.h>
using namespace std;
int n;
int ask(int x){ cout<<"? "<<x+1<<'\n'; cout.flush(); int d; cin>>d; return d; }
int findLast(int lo,int hi,int v){
    int ans=lo;
    while(lo<=hi){ int m=(lo+hi)>>1; if(ask(m)==v) ans=m, lo=m+1; else hi=m-1; }
    return ans;
}
void solve(){
    cin>>n;
    int v0=ask(0), v1=ask(1), vm=ask(n-1), a, b;
    if((v1>v0 && vm<v0) || (v1<v0 && vm>v0)){
        int dir=(v1>v0)? -1 : 1;
        int mid=(dir*(v0/2)%n+n)%n;
        int s=ask(mid);
        int w=(v0-s)/2;
        a=(dir*w%n+n)%n;
        b=(a+dir*s%n+n)%n;
    }else{
        int s=(2*v0<n)? v0 : n-v0;
        int d=findLast(0, (2*v0<n)? s : s-1, v0);
        if(2*v0<n){ b=d; a=(d-s+n)%n; }
        else{ int L=(n-2*s+1)/2; a=(d+L)%n; b=(a+s)%n; }
    }
    cout<<"! "<<a+1<<" "<<b+1<<'\n'; cout.flush();
}
int main(){ ios::sync_with_stdio(false); cin.tie(nullptr); int T; cin>>T; while(T--) solve(); return 0; }
