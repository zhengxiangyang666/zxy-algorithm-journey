#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
struct Node {
    i64 x, y;
    i64 operator^(const Node& o) const { return x * o.y - y * o.x; }
    Node operator-(const Node& o) const { return {x - o.x, y - o.y}; }
};
int n, m; i64 x,y,r;
double len(Node p){ return sqrt((double)p.x*p.x+(double)p.y*p.y); }
Node center;
bool check(Node p1,Node p2){
    double dist=((center-p1)^(center-p2))/len(p1-p2);
    return dist>=(double)r-1e-9;
}
void solve() {
    cin >> n >> m>>x>>y>>r;
    vector<Node>p(2*n);
    for(int i=0;i<n;i++){
        cin>>p[i].x>>p[i].y;
        p[i+n]=p[i];
    }
    center={x,y};
    double ans=0,area=0;
    int j=0;
    for(int i=0;i<n;i++){
        if(j<i+1){ j=i+1; area=(p[i]^p[i+1])/2.0; }
        while(j+1<=i+n-1&&check(p[i],p[j+1])){
            j++;
            area+=(p[j-1]^p[j])/2.0;
        }
        ans=max(ans,fabs(area+(p[j]^p[i])/2.0));
        area-=(p[i]^p[i+1])/2.0;
    }
    cout<<fixed<<setprecision(10)<<ans<<'\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
