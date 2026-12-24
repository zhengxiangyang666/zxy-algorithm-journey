#include <bits/stdc++.h>
using namespace std;
struct Node{
    double x,y;
    double operator *(const Node& other)const{ return x*other.x+y*other.y; }
    double operator ^(const Node& other)const{ return x*other.y-y*other.x; }
    Node operator +(const Node& other)const{ return {x+other.x,y+other.y}; }
    Node operator -(const Node& other)const{ return {x-other.x,y-other.y}; }
};
int n;
vector<Node>p;

void solve(){
    cin>>n;
    p.resize(2*n);
    for(int i=0;i<n;i++) cin>>p[i].x>>p[i].y;
    for(int i=0;i<n;i++) p[i+n]=p[i];
    int ans=0;
    for(int i=n;i<2*n;i++){
        int l=i-1,r=(i+1)%(2*n);
        if(p[i].y<p[l].y&&p[i].y<p[r].y&&((p[i]-p[l])^(p[r]-p[i]))>0) ans++;
    }
    int st=0;
    while(p[st].y==p[(st+1)%n].y) st++; 
    for(int k=0;k<n;){
        int i=(st+k)%n;
        if(p[i].y!=p[(i+1)%n].y){ k++; continue; }
        int j=i,len=0;
        while(p[j].y==p[(j+1)%n].y){ j=(j+1)%n; len++; }
        if(p[j].x>p[i].x&&p[(i+n-1)%n].y>p[i].y&&p[(j+1)%n].y>p[j].y) ans++;
        k+=len;
    }
    cout<<ans<<"\n";
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);
    solve();
    return 0;
}
