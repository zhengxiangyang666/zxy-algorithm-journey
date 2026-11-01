#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
i64 l,r,k;
i64 tt[MAXN];
i64 cntt[MAXN];
i64 val[32];
i64 dp[32][100][2][2];
i64 dfs(int pos,int sum,int lim1,int lim2) {
    if(sum>k) return 0;
    if(!pos) return sum==k;
    i64 &res=dp[pos][sum][lim1][lim2];
    if(res!=-1) return res;
    int up=4;
    if(lim2) up=0;
    else if(lim1) up=val[pos];
    res=0;
    for(int i=0;i<=up;i++) res+=dfs(pos-1,sum+i,lim1&&(i==val[pos]),lim2||(i==4));
    return res;
}
void get(i64 x) {
    for(int i=30;i>=1;i--){
        val[i]=x/tt[i];
        x-=val[i]*tt[i];
    }
    memset(dp,-1,sizeof(dp));
    cntt[k]=dfs(30,0,1,0);
}
void solve() {
    cin>>l>>r>>k;
    if(k>91){ cout<<0<<endl; return; }
    get(l-1);
    i64 now=cntt[k];
    get(r);
    i64 noww=cntt[k];
    cout<<noww-now<<endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    tt[1]=1;
    for(int i=2;i<=30;i++){
        tt[i]=4*tt[i-1]+1;
    }
    while (t--) {
        solve();
    }
    return 0;
}
