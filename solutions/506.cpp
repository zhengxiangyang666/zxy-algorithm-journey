#include<bits/stdc++.h>
using namespace std;
using i64=long long;
const int maxn=200005;
int head[maxn],to[maxn*2],nxt[maxn*2],tot;
i64 l[maxn],r[maxn],f[maxn],g[maxn];
void add(int u,int v){
    to[++tot]=v;
    nxt[tot]=head[u];
    head[u]=tot;
}
void dfs(int u,int fa){
    bool isLeaf=true;
    i64 sumF=0,sumG=0;
    for(int e=head[u];e;e=nxt[e]){
        int v=to[e];
        if(v==fa) continue;
        isLeaf=false;
        dfs(v,u);
        sumF+=f[v];
        sumG+=g[v];
    }
    if(isLeaf){
        f[u]=1;
        g[u]=r[u];
    }else{
        if(sumG>=l[u]){
            f[u]=sumF;
            g[u]=min(r[u],sumG);
        }else{
            f[u]=sumF+1;
            g[u]=r[u];
        }
    }
}
void solve(){
    int n;
    cin>>n;
    tot=0;
    for(int i=1;i<=n;i++) head[i]=0;
    for(int i=2;i<=n;i++){
        int p;
        cin>>p;
        add(p,i);
        add(i,p);
    }
    for(int i=1;i<=n;i++) cin>>l[i]>>r[i];
    dfs(1,0);
    cout<<f[1]<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}
