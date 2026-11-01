#include<bits/stdc++.h>
using namespace std;
using i64=long long;
const int maxn=200000+5;
int head[maxn],to[maxn*2],nxt[maxn*2],deg[maxn];
int dis[maxn],dep[maxn];
int tot;
bool ok;
 const int INF=1e9;
void add(int u,int v){
    to[++tot]=v;
    nxt[tot]=head[u];
    head[u]=tot;
}
void dfs(int u,int p){
    if(dis[u]<=dep[u]-1) return;
    if(u!=1 && deg[u]==1){ ok=true; return; }
    for(int e=head[u];e;e=nxt[e]){
        int v=to[e];
        if(v!=p) dfs(v,u);
    }
}
void dfs2(int u,int p){
    for(int e=head[u];e;e=nxt[e]){
        int v=to[e];
        if(v==p) continue;
        dep[v]=dep[u]+1;
        dfs2(v,u);
    }
}
void solve(){
    int n,k;
    cin>>n>>k;
    tot=0;
    for(int i=1;i<=n;i++) head[i]=0, deg[i]=0;
    vector<int> friends(k);
    for(int i=0;i<k;i++) cin>>friends[i];
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        add(u,v);
        add(v,u);
        deg[u]++;
        deg[v]++;
    }
    for(int i=1;i<=n;i++) dis[i]=INF;
    queue<int> q;
    for(int x:friends){
        if(dis[x]==INF){
            dis[x]=0;
            q.push(x);
        }
    }
    while(!q.empty()){
        int u=q.front(); q.pop();
        for(int e=head[u];e;e=nxt[e]){
            int v=to[e];
            if(dis[v]==INF){
                dis[v]=dis[u]+1;
                q.push(v);
            }
        }
    }
    for(int i=1;i<=n;i++) dep[i]=0;
    dep[1]=1;
    dfs2(1,0);
    ok=false;
    dfs(1,0);
    cout<<(ok?"YES":"NO")<<endl;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}
