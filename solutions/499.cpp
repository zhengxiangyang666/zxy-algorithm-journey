#include<bits/stdc++.h>
using namespace std;
using i64=long long;
void solve(){
    i64 n,x,p;
    cin>>n>>x>>p;
    i64 lim=min(p,2*n);
    for(i64 i=1;i<=lim;i++){
        i64 s=i*(i+1)/2;
        if((x+s)%n==0){cout<<"YES"<<endl;return;}
    }
    cout<<"NO"<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}
