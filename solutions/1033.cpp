#include <bits/stdc++.h>
using namespace std;
const int MAXN=1e3+5;
int head[MAXN],nxt[MAXN*2],to[MAXN*2],tot;
int color[MAXN];
void add(int u,int v){ to[++tot]=v; nxt[tot]=head[u]; head[u]=tot; }
void dfs(int u,int c,int f){
    color[u]=c;
    for(int i=head[u];i;i=nxt[i])
        if(to[i]!=f) dfs(to[i],c^1,u);
}
void solve1(){
    int n; string ss;
    cin>>n>>ss;
    vector<int> p1,p0;
    for(int i=1;i<n;i++)
        if(ss[i-1]=='0') p0.push_back(i);
        else p1.push_back(i);
    vector<pair<int,int>> e;
    if(p0.empty()){
        e.push_back({1,2}); e.push_back({2,3}); e.push_back({1,3});
        for(int i=4;i<=n;i++) e.push_back({1,i});
    }else{
        int b0=p0[0];
        for(int b:p0) e.push_back({n,b});
        for(int a:p1) e.push_back({a,b0});
    }
    cout<<e.size()<<'\n';
    for(auto [u,v]:e) cout<<u<<' '<<v<<'\n';
}
void solve2(){
    int n,m;
    cin>>n>>m;
    tot=0;
    for(int i=1;i<=n;i++){ head[i]=0; color[i]=-1; }
    for(int i=1;i<=m;i++){
        int u,v; cin>>u>>v;
        add(u,v); add(v,u);
    }
    if(m==n){
        for(int i=1;i<n;i++) cout<<1;
    }else{
        dfs(n,1,0);
        for(int i=1;i<n;i++) cout<<(color[i]==color[n]?'1':'0');
    }
    cout<<'\n';
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    string s; int t;
    cin>>s>>t;
    if(s=="first"){ while(t--) solve1(); }
    else{ while(t--) solve2(); }
    return 0;
}
