#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#define endl '\n'
struct Node{
    long double x, y;
    Node operator +(const Node &o) const { return {x+o.x, y+o.y}; }
    Node operator -(const Node &o) const { return {x-o.x, y-o.y}; }
    Node operator *(long double k) const { return {x*k, y*k}; }
    long double operator *(const Node &o) const { return x*o.x + y*o.y; }
    long double operator ^(const Node &o) const { return x*o.y - y*o.x; }
};
int n, k;
vector<Node> p;

long double sqr(int a, int b, int c)
{
    return fabsl((p[b]-p[a])^(p[c]-p[a]));
}

void solve()
{
    cin>>n>>k;
    p.resize(n);
    for(int i=0;i<n;i++) cin>>p[i].x>>p[i].y;
    long double area=0, ans=0;
    for(int i=0;i<k;i++) area+=p[i]^p[(i+1)%n];
    int j=(k+1)%n;
    for(int b=0;b<n;b++){
        int c=(b+k)%n;
        while(sqr(b,c,(j+1)%n)>=sqr(b,c,j)) j=(j+1)%n;
        ans=max(ans, area+(p[c]^p[b])+sqr(b,c,j));
        area-=p[b]^p[(b+1)%n];
        area+=p[c]^p[(c+1)%n];
    }
    cout<<fixed<<setprecision(10)<<(double)ans/2<<endl;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}
