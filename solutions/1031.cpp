#include <bits/stdc++.h>
using namespace std;
const int LIM=31623;
vector<int> pr;
bool isp(int x){
    if(x<2)return false;
    for(int p:pr){
        if(1LL*p*p>x)break;
        if(x%p==0)return false;
    }
    return true;
}
void solve(){
    int n;cin>>n;
    vector<pair<int,int>> op;
    for(int i=1;i<=n;i++){
        int v;cin>>v;
        int w=v;
        while(!isp(w))w++;          // 一步一步往上找最近素数
        if(w>v)op.push_back({i,w-v});
    }
    cout<<op.size()<<'\n';
    for(auto&[i,x]:op)cout<<i<<' '<<x<<'\n';
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    vector<char> vis(LIM+1);
    for(int i=2;i<=LIM;i++)if(!vis[i]){
        pr.push_back(i);
        for(int j=i*i;j<=LIM;j+=i)vis[j]=1;
    }
    int T;cin>>T;
    while(T--)solve();
}
