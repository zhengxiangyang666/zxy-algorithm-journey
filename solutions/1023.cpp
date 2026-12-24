#include <bits/stdc++.h>
#define i64 long long
using namespace std;
const int N=500005;
int n;
i64 L,a[N],suf[N];
i64 G(i64 u){
    int q=upper_bound(a,a+n,u)-a;
    return suf[q]-u*(n-q);
}
void solve(){
    i64 mx=0;
    for(int i=0;i<n;i++){cin>>a[i];mx=max(mx,a[i]);}
    sort(a,a+n);
    suf[n]=0;
    for(int i=n-1;i>=0;i--)suf[i]=suf[i+1]+a[i];
    i64 M=L-1,S=sqrt((long double)M);
    i64 ans=min(G(S),G(M/mx)+M/mx-mx);
    for(i64 u=M/(S+1);u>=1;u--){
        i64 v=M/u;
        if(v>mx)break;
        ans=min(ans,G(u)+u-v);
    }
    cout<<ans<<"\n";
}
int main(){ios::sync_with_stdio(false);cin.tie(0);int T;cin>>T;while(T--){cin>>n>>L;solve();}return 0;}
