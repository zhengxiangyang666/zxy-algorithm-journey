#include<bits/stdc++.h>
using namespace std;

void solve(){
    int n,x,s;
    cin>>n>>x>>s;
    string a;
    cin>>a;
    a=" "+a;
    int ans=0;
    int sum=0;
    int hs=0,A=0;
    for(int i=1;i<=n;i++){
        if(a[i]=='I'){
            if(sum<x)sum++,hs+=s-1,ans++;
        }else if(a[i]=='E'){
            if(hs){
                hs--;
                ans++;
            }else if(A){
                if(sum<x)A--,sum++,hs+=s-1,ans++;
            }
        }else{
            A++;
            if(hs){
                hs--;
                ans++;
            }else if(A){
                if(sum<x)A--,sum++,hs+=s-1,ans++;
            }
        }
    }
    cout<<ans<<'\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
