#include<bits/stdc++.h>
using namespace std;
using i64=long long;
void solve(){
    int n;
    cin>>n;
    vector<int> p(n+1);
    for(int i=1;i<=n;i++) cin>>p[i];
    vector<int> pre(n+2),suf(n+2);
    pre[0]=1e9;
    for(int i=1;i<=n;i++) pre[i]=min(pre[i-1],p[i]);
    suf[n+1]=-1e9;
    for(int i=n;i>=1;i--) suf[i]=max(suf[i+1],p[i]);
    for(int i=1;i<n;i++){
        if(pre[i]>suf[i+1]){
            cout<<"NO"<<endl;
            return;
        }
    }
    cout<<"YES"<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
