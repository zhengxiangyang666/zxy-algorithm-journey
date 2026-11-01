#include<bits/stdc++.h>
using namespace std;
using i64=long long;
void solve(){
    i64 n,m;
    cin>>n>>m;
    vector<i64>k(n);
    for(i64 i=0;i<n;++i)cin>>k[i];
    sort(k.begin(),k.end());
    while(m--){
        i64 a,b,c;
        cin>>a>>b>>c;
        if(c<=0){cout<<"NO"<<endl;continue;}
        ld d=2*sqrtl((ld)a*c);
        ld L=b-d,R=b+d;
        auto it=upper_bound(k.begin(),k.end(),L);
        if(it!=k.end()&&*it<R){
            cout<<"YES"<<endl<<*it<<endl;
        }else{
            cout<<"NO"<<endl;
        }
    }
    cout<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 T;
    cin>>T;
    while(T--){
    solve();
    }
    return 0;
}
