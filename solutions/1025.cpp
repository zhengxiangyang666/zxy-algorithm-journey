#include<bits/stdc++.h>
using namespace std;
typedef long long i64;
const int N=300005;
i64 w[N],h[N],P2[N];
void solve(){
    i64 S; int q;
    cin>>S>>q;
    int cnt=0; w[0]=0;
    for(i64 d=1;d*d<=S;d++) if(S%d==0){ w[++cnt]=d; if(d*d!=S) w[++cnt]=S/d; }
    sort(w+1,w+cnt+1);
    for(int r=1;r<=cnt;r++){
        h[r]=S/w[r];
        P2[r]=P2[r-1]+(w[r]-w[r-1])*h[r];
    }
    while(q--){
        i64 x,y; cin>>x>>y;
        if(x>S) x=S;
        int r=lower_bound(w+1,w+cnt+1,x)-w;
        int m=r-1;
        int s=upper_bound(w+1,w+cnt+1,S/y)-w-1;
        i64 xx=w[s];
        i64 ans;
        if(xx>=x) ans=x*y;
        else ans=y*xx+(P2[m]-P2[s])+(x-w[m])*h[r];
        cout<<ans<<"\n";
    }
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    int T;cin>>T;while(T--)solve();
    return 0;
}
