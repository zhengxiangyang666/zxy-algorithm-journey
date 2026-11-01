#include<bits/stdc++.h>
using namespace std;
using i64=long long;
const int maxn=200005;
const int LOG=18;
int head[maxn],to[maxn*2],nxt[maxn*2],tot;
i64 w[maxn*2],bval[maxn*2];
int deep[maxn];
i64 A[maxn],B[maxn];
int up[maxn][LOG];
int ans[maxn];
void add(int u,int v,i64 a,i64 b){
    to[++tot]=v;
    w[tot]=a;
    bval[tot]=b;
    nxt[tot]=head[u];
    head[u]=tot;
}
int query(int u){
    int cur=u;
    for(int j=LOG-1;j>=0;j--){
        int anc=up[cur][j];
        if(anc!=0 && B[anc]>A[u]){
            cur=anc;
        }
    }
    if(B[cur]>A[u]) cur=up[cur][0];
    return deep[cur];
}
void dfs(int u,int f){
    up[u][0]=f;
    for(int j=1;j<LOG;j++){
        if(up[u][j-1]!=0) up[u][j]=up[up[u][j-1]][j-1];
        else up[u][j]=0;
    }
    if(u!=1) ans[u]=query(u);
    for(int e=head[u];e;e=nxt[e]){
        int v=to[e];
        if(v==f) continue;
        deep[v]=deep[u]+1;
        A[v]=A[u]+w[e];
        B[v]=B[u]+bval[e];
        dfs(v,u);
    }
}
void solve(){
    int n;
    cin>>n;
    tot=0;
    for(int i=1;i<=n;i++){
        head[i]=0;
        deep[i]=0;
        A[i]=B[i]=0;
        ans[i]=0;
        for(int j=0;j<LOG;j++) up[i][j]=0;
    }
    for(int i=2;i<=n;i++){
        int p; i64 a,b;
        cin>>p>>a>>b;
        add(p,i,a,b);
        add(i,p,a,b);
    }
    deep[1]=0;
    A[1]=B[1]=0;
    ans[1]=0;
    dfs(1,0);
    for(int i=2;i<=n;i++){
        if(i>2) cout<<' ';
        cout<<ans[i];
    }
    cout<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}
