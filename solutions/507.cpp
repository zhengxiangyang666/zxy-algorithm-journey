#include<bits/stdc++.h>
using namespace std;
using i64=long long;
const int maxn=300005;
int head[maxn],to[maxn*2],nxt[maxn*2],tot;
int sz[maxn],dp[maxn],son[maxn];
int son1[maxn],son2[maxn];

void add(int u,int v){
    to[++tot]=v;
    nxt[tot]=head[u];
    head[u]=tot;
}

void dfs(int u,int fa){
    sz[u]=1;
    son[u]=0;
    son1[u]=son2[u]=0;
    for(int e=head[u];e;e=nxt[e]){
        int v=to[e];
        if(v==fa) continue;
        dfs(v,u);
        sz[u]+=sz[v];
        son[u]++;
        if(!son1[u]) son1[u]=v;
        else son2[u]=v;
    }
    if(son[u]==0) dp[u]=0;
    else if(son[u]==1){
        int v=son1[u];
        dp[u]=max(sz[v]-1,dp[v]);
    }else{
        int a=son1[u],b=son2[u];
        dp[u]=max(sz[a]-1+dp[b],dp[a]+sz[b]-1);
    }
}

void solve(){
    int n;
    cin>>n;
    tot=0;
    for(int i=1;i<=n;i++) head[i]=0;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        add(u,v);
        add(v,u);
    }
    dfs(1,0);
    int ans=0;
    for(int e=head[1];e;e=nxt[e]){
        int v=to[e];
        int cur=sz[v]-1;
        for(int e2=head[1];e2;e2=nxt[e2]){
            int w=to[e2];
            if(w!=v) cur+=dp[w];
        }
        ans=max(ans,cur);
    }
    cout<<ans<<endl;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}
