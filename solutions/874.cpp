#include <bits/stdc++.h>
using namespace std;
const int MAXN = 2005;
int n;
bool vis[MAXN][MAXN];
struct Node{
    int a,b,c,id;
};
bool cmp(const Node&a,const Node&b){
    return a.c<b.c;
}
void add(int u,int v){
    if(vis[u][v]) return;
    for(int i=1;i<=n;i++){
        if(!vis[i][u]) continue;
        for(int j=1;j<=n;j++){
            if(vis[v][j]) vis[i][j]=true;
        }
    }
}
int qry(int a,int b){
    return vis[a][b]?1:0;
}
void change(vector<int>&e){
    vector<int>cnt(n+1,0);
    for(int i=1;i<=n;i++) cnt[e[i]]++;
    int one=0,two=0;
    for(int i=1;i<=n;i++){
        if(cnt[i]==0){
            if(one) return ;
            else one=i;
        }
        if(cnt[i]==2){
            if(two) return ;
            else two=i;
        }
    }
    if(one){
        for(int i=1;i<=n;i++){
            if(e[i]==two) add(i,one);
        }
    }
    else{
        for(int i=1;i<=n;i++)
            add(i,e[i]);
    }
}
int get(){
    char c1, c2;
    cin >> c1 >> c2;
    return (c1 - '0') * 50 + (c2 - '0');
}
void solve() {
    int l, q;
    cin >> n >> l >> q;
    vector<vector<int>>e(l+1,vector<int>(n+1));
    for(int i=1;i<=l;i++){
        for(int j=1;j<=n;j++){
            e[i][j]=get();
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            vis[i][j]=false;
        }
        vis[i][i]=true;
    }
    vector<int>ans(q+1);
    vector<Node>query;
    for(int i=1;i<=q;i++){
        int a=get(),b=get(),c=get();
        query.push_back({a,b,c,i});
    }
    sort(query.begin(),query.end(),cmp);
    int nc=0;
    for(int i=0;i<q;i++){
        int cc=query[i].c;
        for(int j=nc+1;j<=cc;j++){
            change(e[j]);
        }
        nc=cc;
        ans[query[i].id]=qry(query[i].a,query[i].b);
    }
    for(int i=1;i<=q;i++) cout<<ans[i];
    cout<<endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
