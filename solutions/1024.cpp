#include<bits/stdc++.h>
using namespace std;
typedef long long i64;
struct Node{
    i64 mx,p;int id1,id2;
    bool operator<(const Node&o)const{return mx>o.mx;}
};
void solve(){
    int n; i64 x;
    cin>>n>>x;
    vector<vector<i64>> cost(n+1),profit(n+1);
    for(int i=1;i<=n;i++){
        int m;cin>>m;
        cost[i].assign(m+1,0);profit[i].assign(m+1,0);
        for(int j=1;j<=m;j++)cin>>cost[i][j];
        for(int j=1;j<=m;j++)cin>>profit[i][j];
    }
    vector<vector<Node>> block(n+1);
    for(int i=1;i<=n;i++){
        int m=cost[i].size()-1,j=1;
        while(j<=m){
            i64 s=0,need=0;int r=j;
            for(;r<=m;r++){
                need=max(need,cost[i][r]-s);
                s+=profit[i][r]-cost[i][r];
                if(s>=0)break;
            }
            if(s>=0)block[i].push_back({need,s,i,r});
            j=r+1;
        }
    }
    priority_queue<Node> pq;
    vector<int> ptr(n+1),h(n+1);
    for(int i=1;i<=n;i++)if(!block[i].empty())pq.push(block[i][0]);
    i64 money=x;
    while(!pq.empty()){
        Node u=pq.top();
        if(u.mx>money)break;
        pq.pop();
        money+=u.p;
        int i=u.id1;
        ptr[i]++;
        h[i]=u.id2;
        if(ptr[i]<(int)block[i].size())pq.push(block[i][ptr[i]]);
    }
    int best=0;
    for(int i=1;i<=n;i++){
        int m=cost[i].size()-1,cur=h[i];
        i64 mm=money;
        while(cur<m&&mm>=cost[i][cur+1]){mm+=profit[i][cur+1]-cost[i][cur+1];cur++;}
        best=max(best,cur);
    }
    cout<<best<<endl;
}
int main(){ios::sync_with_stdio(false);cin.tie(0);solve();return 0;}
