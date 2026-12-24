#include <bits/stdc++.h>
using namespace std;
const int N=102000;
int dis[N],pre[N];
void solve(){
    int a,b;cin>>a>>b;
    int d=b-a;
    if(d==0){cout<<0<<"\n";return;}
    if(__gcd(a,d)==1){cout<<1<<"\n"<<d<<"\n";return;}
    int lim=min(b-1,a+1000);
    for(int p=a+1;p<=lim;p++)
        if(__gcd(p,a)==1&&__gcd(p,b)==1){
            cout<<2<<"\n"<<p-a<<" "<<b-p<<"\n";
            return;
        }
    fill(dis+a,dis+b+1,1e9);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
    dis[a]=0;pre[a]=-1;pq.push({0,a});
    while(!pq.empty()){
        auto [du,u]=pq.top();pq.pop();
        if(du!=dis[u])continue;
        if(u==b)break;
        for(int i=u+1;i<=b;i++)
            if(__gcd(u,i)==1&&du+1<dis[i]){
                dis[i]=du+1;pre[i]=u;pq.push({dis[i],i});
            }
    }
    vector<int> op;
    for(int v=b;v!=a;v=pre[v])op.push_back(v-pre[v]);
    reverse(op.begin(),op.end());
    cout<<op.size()<<"\n";
    for(int x:op)cout<<x<<" ";
    cout<<"\n";
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    int T;cin>>T;
    while(T--)solve();
}
