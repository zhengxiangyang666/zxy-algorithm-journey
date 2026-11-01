#include<bits/stdc++.h>
using namespace std;
using i64=long long;
const int N=1e6+6;
int T,n;
i64 p[N];
void solve(){
    cin>>n;
    for(int i=1;i<=2*n;i++) cin>>p[i];
    sort(p+1,p+1+2*n);
    if(n==1){
        cout<<abs(p[2]-p[1])<<endl;
        return;
    }
    i64 ans=2e15,cur=0;
    if(n==2){
        for(int i=1;i<=2*n;i++) cur+=abs(p[i]);
        ans=min(ans,cur);
        cur=0;
        for(int i=1;i<=2*n;i++) cur+=abs(p[i]-2);
        ans=min(ans,cur);
        cur=0;
        for(int i=1;i<2*n;i++) cur+=abs(p[i]+1);
        cur+=abs(p[2*n]-2);
        ans=min(ans,cur);
        cout<<ans<<endl;
        return;
    }
    if(n%2==1){
        for(int i=1;i<=2*n;i++) cur+=abs(p[i]);
        ans=min(ans,cur);
        cout<<ans<<endl;
    }
    else{
        for(int i=1;i<=2*n;i++) cur+=abs(p[i]);
        ans=min(ans,cur);
        cur=0;
        for(int i=1;i<2*n;i++) cur+=abs(p[i]+1);
        cur+=abs(p[2*n]-n);
        ans=min(ans,cur);
        cout<<ans<<endl;
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>T;
    while(T--) solve();
    return 0;
}
