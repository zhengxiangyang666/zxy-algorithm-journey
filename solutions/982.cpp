#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using i128 = __int128;
#define endl '\n'
int n;
struct Node{
    i128 x, y;
    i128 operator *(const Node &other) const { return x * other.x + y * other.y; }
    i128 operator ^(const Node &other) const { return x * other.y - y * other.x; }
    Node operator +(const Node &other) const { return {x + other.x, y + other.y}; }
    Node operator -(const Node &other) const { return {x - other.x, y - other.y}; }
};
Node zero = {0, 0};
i128 len(Node a){ return a.x * a.x + a.y * a.y; }
bool vertical(Node a, Node b){ return (b - a) * (zero - a) > 0 && (zero - b) * (a - b) > 0; }
bool cmp(pair<Node, int> a, pair<Node, int> b){ return a.first.x * b.first.y < b.first.x * a.first.y; }
void solve()
{
    cin >> n;
    vector<Node> p(n);
    for (int i = 0; i < n; ++i){
        i64 x, y;
        cin >> x >> y;
        p[i] = {x, y};
    }
    vector<pair<Node, Node>> line(n);
    for (int i = 0; i < n; ++i) line[i] = {p[i], p[(i + 1) % n]};
    vector<pair<Node, int>> b;
    b.reserve(3 * n);
    for (int i = 0; i < n; ++i){
        Node a = line[i].first, c = line[i].second;
        i128 la = len(a), lc = len(c);
        i128 lo = min(la, lc), hi = max(la, lc);
        i128 cr = a ^ c;
        if (vertical(a, c)){
            b.push_back({{cr * cr, len(a - c)}, 2});
            b.push_back({{lo, 1}, -1});
            b.push_back({{hi, 1}, -1});
        }
        else{
            b.push_back({{lo, 1}, 1});
            b.push_back({{hi, 1}, -1});
        }
    }
    sort(b.begin(), b.end(), cmp);
    int ans = 0, cur = 0, m = b.size();
    for (int i = 0; i < m; ){
        int j = i;
        while (j < m && b[i].first.x * b[j].first.y == b[j].first.x * b[i].first.y) ++j;
        for (int k = i; k < j; ++k) cur += b[k].second;
        ans = max(ans, cur);
        i = j;
    }
    cout << ans << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
