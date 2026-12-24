#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 400005;
int n, d, tot;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1];
int fa[MAXN], siz[MAXN], son[MAXN], dep[MAXN];
int ans[MAXN], id[MAXN];
set<pair<int,int> > st[MAXN];

void addEdge(int u,int v){
    to[++tot]=v; nxt[tot]=head[u]; head[u]=tot;
}

void dfs1(int u,int f){
    fa[u]=f; siz[u]=1; son[u]=0; dep[u]=dep[f]+1;
    for(int e=head[u];e;e=nxt[e]){
        int v=to[e];
        if(v==f) continue;
        dfs1(v,u);
        siz[u]+=siz[v];
        if(son[u]==0 || siz[son[u]]<siz[v]) son[u]=v;
    }
}

void cutTail(int c,int lim,int du){
    while(!st[c].empty()){
        pair<int,int> p=*st[c].rbegin();
        if(p.first<lim) break;
        ans[p.first]=p.second-dep[du];
        st[c].erase(p);
    }
}

void dfs2(int u){
    if(u<=n){
        id[u]=u;
        st[u].insert(make_pair(u,dep[u]));
        return;
    }
    int c1=son[u], c2=0;
    for(int e=head[u];e;e=nxt[e]){
        int v=to[e];
        if(v!=fa[u] && v!=c1) c2=v;
    }
    dfs2(c1);
    dfs2(c2);
    pair<int,int> A=*st[id[c1]].rbegin(), B=*st[id[c2]].rbegin(); 
    cutTail(id[c1],B.first+d,u);
    cutTail(id[c2],A.first+d,u);
    int big=id[c1], sml=id[c2];
    if(st[big].size()<st[sml].size()) swap(big,sml);
    for(pair<int,int> p:st[sml]) st[big].insert(p);
    st[sml].clear();
    id[u]=big;
}

void solve(){
    cin>>n>>d;
    tot=0;
    for(int i=1;i<=2*n-1;i++) head[i]=0;
    for(int i=n+1;i<=2*n-1;i++){
        int p1,p2;
        cin>>p1>>p2;
        addEdge(i,p1); addEdge(p1,i);
        addEdge(i,p2); addEdge(p2,i);
    }
    dep[0]=-1;
    dfs1(2*n-1,0);
    for(int i=1;i<=n;i++) ans[i]=0;
    dfs2(2*n-1);
    for(pair<int,int> p:st[id[2*n-1]]) ans[p.first]=p.second;
    st[id[2*n-1]].clear();
    for(int i=1;i<=n;i++) cout<<ans[i]<<" \n"[i==n];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin>>t;
    while(t--) solve();
    return 0;
}
