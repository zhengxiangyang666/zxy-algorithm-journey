#include<bits/stdc++.h>
using namespace std;
using i64=long long;
void solve(){
    i64 n,k;
    cin>>n>>k;
    string s1,s2;
    cin>>s1>>s2;
    string a=s1,b=s2;
    sort(a.begin(),a.end());
    sort(b.begin(),b.end());
    if(a!=b){ cout<<"NO"<<endl; return; }
    bool ok=true;
    for(i64 i=0;i<n;i++){
        if(i-k<0 && i+k>=n){
            if(s1[i]!=s2[i]){ ok=false; break; }
        }
    }
    cout<<(ok?"YES":"NO")<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 T;
    cin>>T;
    while(T--) solve();
    return 0;
}
