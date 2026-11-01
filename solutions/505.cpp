#include<bits/stdc++.h>
using namespace std;
using i64=long long;
const int maxn=200005;
int head[maxn],to[maxn],nxt[maxn],tot;
int deg[maxn],r[maxn];
void add(int u,int v){
    to[++tot]=v;
    nxt[tot]=head[u];
    head[u]=tot;
}
void solve(){
    int n;
    cin>>n;
    tot=0;
    for(int i=1;i<=n;i++) head[i]=0,deg[i]=0;
    for(int i=1;i<=n;i++){
        cin>>r[i];
        add(i,r[i]);
        deg[r[i]]++;
    }
    queue<int>q;
    for(int i=1;i<=n;i++){
        if(deg[i]==0) q.push(i);
    }
    int ans=2;
    while(!q.empty()){
        ans++;
        int sz=q.size();
        for(int i=0;i<sz;i++){
            int u=q.front();q.pop();
            for(int e=head[u];e;e=nxt[e]){
                int v=to[e];
                deg[v]--;
                if(deg[v]==0) q.push(v);
            }
        }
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
