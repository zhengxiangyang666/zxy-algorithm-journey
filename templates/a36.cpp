
//凸包
//顶点在格点上的多边形 面积=内部点数+边界点数/2-1
//顶点在格点上的线段 点数=gcd(Δx,Δy)+1
double cross(const Node& a, const Node& b, const Node& c) {
    return (b - a) ^ (c - a);
}
Node inter(Node p1, Node p2, Node p3, Node p4)
{
    Node d1 = p2-p1, d2 = p4-p3;
    return p1 + d1 * (((p3-p1)^d2) / (d1^d2));
}//已知两个向量求交点
bool cmpx(const Node& a, const Node& b) {
    return a.x == b.x ? a.y < b.y : a.x < b.x;
}

vector<Node> convexHull(vector<Node> p) {
    sort(p.begin(), p.end(), cmpx);
    int n = p.size();
    if (n <= 2) return p;
    vector<Node> h;
    for (int i = 0; i < n; i++) {
        while (h.size() >= 2 && cross(h[h.size()-2], h.back(), p[i]) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    int t = h.size() + 1;
    for (int i = n - 2; i >= 0; i--) {
        while (h.size() >= t && cross(h[h.size()-2], h.back(), p[i]) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();
    return h;
}
int half(const Node&p){ //极角排序
    return (p.y>0||(p.y==0&&p.x>0))?0:1;
}//因为叉积超过180会变，所以要分上下两个区域，但是注意这是以原点为圆心的
double len(const Node&a){
    return a.x*a.x+a.y*a.y;
}
bool cmp(const Node&a,const Node&b){
    if(half(a)!=half(b)) return half(a)<half(b);
    double c=a^b;
    if(c!=0) return c>0;
    return len(a)<len(b);
}
//判断点内直接取水平角然后看穿过的奇偶
struct Node{
    double x,y;
    double operator *(const Node& other)const{
        return x*other.x+y*other.y;
    }
    //大于0说明在下面
    double operator ^(const Node&other)const{
        return x*other.y-y*other.x;
    }
    Node operator +(const Node &other)const{
        return {x+other.x,y+other.y};
    }
    Node operator -(const Node &other)const{
        return {x-other.x,y-other.y};
    }

};
bool intersect(Node a, Node b, Node c, Node d){
    double c1=(b-a)^(c-a), c2=(b-a)^(d-a);
    double c3=(d-c)^(a-c), c4=(d-c)^(b-c);

    if(((c1>0&&c2<0)||(c1<0&&c2>0)) && ((c3>0&&c4<0)||(c3<0&&c4>0)))
        return true;

    if(c1==0 && min(a.x,b.x)<=c.x && c.x<=max(a.x,b.x)
             && min(a.y,b.y)<=c.y && c.y<=max(a.y,b.y)) return true;
    if(c2==0 && min(a.x,b.x)<=d.x && d.x<=max(a.x,b.x)
             && min(a.y,b.y)<=d.y && d.y<=max(a.y,b.y)) return true;
    if(c3==0 && min(c.x,d.x)<=a.x && a.x<=max(c.x,d.x)
             && min(c.y,d.y)<=a.y && a.y<=max(c.y,d.y)) return true;
    if(c4==0 && min(c.x,d.x)<=b.x && b.x<=max(c.x,d.x)
             && min(c.y,d.y)<=b.y && b.y<=max(c.y,d.y)) return true;

    return false;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#define endl '\n'

struct Node{
    i64 x, y;
    i64 operator *(const Node &other) const { return x * other.x + y * other.y; }
    i64 operator ^(const Node &other) const { return x * other.y - y * other.x; }
    Node operator +(const Node &other) const { return {x + other.x, y + other.y}; }
    Node operator -(const Node &other) const { return {x - other.x, y - other.y}; }
};

bool cmpx(Node a, Node b){
    if (a.x != b.x) return a.x < b.x;
    return a.y < b.y;
}

i64 cross(Node a, Node b, Node c){ return (b - a) ^ (c - a); }

i64 dis(Node a, Node b){ Node d = a - b; return d * d; }

vector<Node> convexHull(vector<Node> p)
{
    sort(p.begin(), p.end(), cmpx);
    int n = p.size();
    if (n <= 2) return p;
    vector<Node> h;//第一次求下凸，第二次求上凸
    for (int i = 0; i < n; i++){
        while (h.size() >= 2 && cross(h[h.size() - 2], h.back(), p[i]) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    int t = h.size() + 1;
    for (int i = n - 2; i >= 0; i--){
        while (h.size() >= t && cross(h[h.size() - 2], h.back(), p[i]) <= 0)
            h.pop_back();
        h.push_back(p[i]);
    }
    h.pop_back();
    return h;
}

void solve()
{
    int n;
    cin >> n;
    vector<Node> p(n);
    for (int i = 0; i < n; ++i) cin >> p[i].x >> p[i].y;

    p = convexHull(p);
    n = p.size();
    if (n == 1){
        cout << 0 << endl;
        return;
    }
    for (int i = 0; i < n; ++i) p.push_back(p[i]);

    i64 ans = 0;
    int j = 1;
    for (int i = 0; i < n; ++i){
        while (cross(p[i], p[i + 1], p[j + 1]) > cross(p[i], p[i + 1], p[j])) ++j;
        ans = max(ans, dis(p[i], p[j]));
        ans = max(ans, dis(p[i + 1], p[j]));
    }
    cout << ans << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#define endl '\n'
vector<Node>point;
struct Node{//分治求最短距离
    double x,y;
    double operator *(const Node& other)const{
        return x*other.x+y*other.y;
    }
    //大于0说明在下面
    double operator ^(const Node&other)const{
        return x*other.y-y*other.x;
    }
    Node operator +(const Node &other)const{
        return {x+other.x,y+other.y};
    }
    Node operator -(const Node &other)const{
        return {x-other.x,y-other.y};
    }

};
double len(const Node&a){
    return a.x*a.x+a.y*a.y;
}
bool cmp(Node a,Node b){
    return a.x<b.x;
}
bool cmpy(Node a, Node b)
{
    return a.y < b.y;
}

double merge(int l, int r)
{
    if (l == r) return 1e18;
    int mid = (l + r) >> 1;
    double midx = point[mid].x;
    double d = min(merge(l, mid), merge(mid + 1, r));

    vector<Node> v;
    for (int i = l; i <= r; ++i)
        if (fabs(point[i].x - midx) < d) v.push_back(point[i]);

    sort(v.begin(), v.end(), cmpy);
    for (int i = 0; i < (int)v.size(); ++i)
        for (int j = i + 1; j < (int)v.size(); ++j){
            if ((v[j].y - v[i].y) * (v[j].y - v[i].y) >= d) break;
            d = min(d, len(v[i] - v[j]));
        }
    return d;
}
void solve()
{   
    int n;
    cin>>n;
    point.resize(n);
    for(int i=0;i<n;i++) cin>>point[i].x>>point[i].y;
    sort(point.begin(),point.end(),cmp);
    double ans=merge(0,n-1);
    cout<<fixed<<setprecision(4)<<ans<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#define endl '\n'

const int MAXN = 255;

struct Node{
    double x,y;
    double operator *(const Node& other)const{
        return x*other.x+y*other.y;
    }
    double operator ^(const Node& other)const{
        return x*other.y-y*other.x;
    }
    Node operator +(const Node& other)const{
        return {x+other.x,y+other.y};
    }
    Node operator -(const Node& other)const{
        return {x-other.x,y-other.y};
    }
};

Node p[MAXN], q[MAXN], o;
int dp[MAXN][MAXN];

double check(const Node& a, const Node& b, const Node& c){
    return (b - a) ^ (c - a);
}

double len(const Node& a){
    return a.x*a.x + a.y*a.y;
}

int half(const Node& a){
    Node v = a - o;
    return (v.y > 0 || (v.y == 0 && v.x > 0)) ? 0 : 1;
}

bool cmp(const Node& a, const Node& b){
    if (half(a) != half(b)) return half(a) < half(b);
    double c = check(o, a, b);
    if (c != 0) return c > 0;
    return len(a - o) < len(b - o);
}

void solve()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) cin >> p[i].x >> p[i].y;

    int ans = 3;
    for (int s = 0; s < n; s++){
        o = p[s];
        int m = 0;
        for (int i = 0; i < n; i++){
            if (i == s) continue;
            if (p[i].y < p[s].y) continue;
            if (p[i].y == p[s].y && p[i].x < p[s].x) continue;
            q[m++] = p[i];
        }
        if (m < 2) continue;
        sort(q, q + m, cmp);

        for (int i = 0; i < m; i++)
            for (int j = i + 1; j < m; j++)
                dp[i][j] = 3;

        for (int k = 0; k < m; k++)
            for (int i = k + 1; i < m; i++){
                for (int j = 0; j < k; j++)
                    if (check(q[j], q[k], q[i]) > 0)
                        dp[k][i] = max(dp[k][i], dp[j][k] + 1);
                ans = max(ans, dp[k][i]);
            }
    }
    cout << ans << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}




#include <bits/stdc++.h>
#define endl '\n'
using namespace std;
using i64 = long long;

struct Edge {
    int l, r;
    double a;
};
//利用方向角表示可以优化
const int MAXN = 270;
const int MAXM = MAXN * MAXN;

int n, m, ans;
int px[MAXN], py[MAXN];
Edge e[MAXM];
int dp[MAXN];

bool cmp(Edge x, Edge y) {
    return x.a < y.a;
}

void solve() {
    cin >> n;
    for (int i = 0; i < n; i++) cin >> px[i] >> py[i];

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            e[m].l = i, e[m].r = j;
            e[m].a = atan2(py[j] - py[i], px[j] - px[i]);
            m++;
        }

    sort(e, e + m, cmp);

    for (int s = 0; s < n; s++) {
        memset(dp, -0x3f, sizeof dp);
        dp[s] = 0;
        for (int k = 0; k < m; k++)
            dp[e[k].r] = max(dp[e[k].r], dp[e[k].l] + 1);
        ans = max(ans, dp[s]);
    }

    cout << ans << endl;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
算直线截椭圆的面积
using i64 = long long;
int a,b,k,c;
const double PI=acos(-1.0);
void solve() {
    cin>>a>>b>>k>>c;
    double d=fabs(c)/sqrt(1.0*a*a*k*k+1.0*b*b);
    double seita=2*acos(d);
    double area=seita/2-d*sqrt(1-d*d);
    cout<<fixed<<setprecision(9)<<a*b*(PI-area)<<'\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
