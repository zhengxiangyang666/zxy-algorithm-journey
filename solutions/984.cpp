#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#define endl '\n'
const int MAXN=1e3+5;
const double PI = acos(-1.0);
int as[5],ae[5];
struct Node{
    double x, y;
    Node operator +(const Node &o) const { return {x+o.x, y+o.y}; }
    Node operator -(const Node &o) const { return {x-o.x, y-o.y}; }
    Node operator *(double k) const { return {x*k, y*k}; }
    double operator *(const Node &o) const { return x*o.x + y*o.y; }
    double operator ^(const Node &o) const { return x*o.y - y*o.x; }
};

Node inter(Node p1, Node p2, Node p3, Node p4)
{
    Node d1 = p2-p1, d2 = p4-p3;
    return p1 + d1 * (((p3-p1)^d2) / (d1^d2));
}

int r;

void solve()
{
    cin>>r;
    for(int i=0;i<5;i++) cin>>as[i];
    for(int i=0;i<5;i++) cin>>ae[i];
    Node p[5][2];
    for(int i=0;i<5;i++){
        double a=as[i]*PI/180,b=ae[i]*PI/180;
        p[i][0]={r*cos(a), r*sin(a)};
        p[i][1]={r*cos(b), r*sin(b)};
    }
    double ans=r*r*PI;
    for(int i=0;i<5;i++){
        int j=(i+1)%5,k=(i+2)%5,h=(i+4)%5;
        Node p1=p[i][1],p2=p[k][0],p3=p[h][1],p4=p[j][0];
        Node X=inter(p1,p2,p3,p4);
        double u=(as[j]-ae[i]+360)%360*PI/180;
        ans-=0.5*r*r*(u-sin(u))+0.5*fabs((p4-p1)^(X-p1));
    }
    cout<<fixed<<setprecision(10)<<ans<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
