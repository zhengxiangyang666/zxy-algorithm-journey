#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int MOD=998244353,MAXN=3005;
int c[MAXN],S[MAXN],g[MAXN][MAXN];
ll p2[MAXN],A[MAXN];
map<int,int> fac[MAXN];
void solve(){
    int n;cin>>n;
    for(int v=1;v<=n;v++)c[v]=0;
    for(int i=0;i<n;i++){int x;cin>>x;c[x]++;}
    for(int v=1;v<=n;v++)S[v]=S[v-1]+c[v],A[v]=(p2[c[v]]-1+MOD)%MOD;
    for(int j=1;j<=n;j++)g[1][j]=1;              
    for(int i=2;i<=n;i++){
        g[i][i]=i;
        for(int j=i+1;j<=n;j++){
            bool ok=true;
            for(auto &kv:fac[j])if(!fac[i].count(kv.first)){ok=false;break;}
            g[i][j]=ok?g[i-1][j-1]:g[i][j-1];
        }
    }
    ll ans=0;
    for(int i=1;i<=n;i++)for(int j=i;j<=n;j++)
        if(c[i]&&c[j])
            ans=(ans+A[i]*g[i][j]%MOD*(i==j?1:A[j]*p2[S[j-1]-S[i]]%MOD))%MOD;
    cout<<ans<<'\n';
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    vector<char> isp(MAXN,1);
    for(int p=2;p<MAXN;p++)if(isp[p])
        for(int j=p;j<MAXN;j+=p){fac[j][p]=1;if(j>p)isp[j]=0;}
    p2[0]=1;
    for(int i=1;i<MAXN;i++)p2[i]=p2[i-1]*2%MOD;
    int T;cin>>T;
    while(T--)solve();
}
