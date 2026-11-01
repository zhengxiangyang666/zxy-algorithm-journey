#include<bits/stdc++.h>
#define ll long long
using namespace std;

void solve(){
    ll n,a,b,x,y; cin>>n>>a>>b>>x>>y;
    if(a<x&&b<y) cout<<min(x,y)+abs(x-y);
    else if(a<x&&b>y) cout<<min(x,(n-y))+abs(x-(n-y));
    else if(a>x&&b<y) cout<<min((n-x),y)+abs((n-x)-y);
    else if(a>x&&b>y) cout<<min((n-x),(n-y))+abs((n-x)-(n-y));
    else if(a==x&&b>y)cout<<n-y;
    else if(a==x&&b<y)cout<<y;
    else if(a>x&&b==y)cout<<n-x;
    else if(a<x&&b==y)cout<<x;
    cout<<"\n";
}

int main(){
    int t; cin>>t;
    while(t--){
        solve();
    }
    return 0;
}

