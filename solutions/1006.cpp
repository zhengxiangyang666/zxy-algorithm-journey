#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
#define endl '\n'

const int MAXN = 1005;
int n, m;
int add[MAXN], idx[MAXN];
struct Node
{
    i64 x, y;
    Node operator -(const Node &o) const { return {x-o.x, y-o.y}; }
    i64 operator ^(const Node &o) const { return x*o.y - y*o.x; }
};
Node p[MAXN], q[MAXN];

bool vis(int i, int j)
{
    return ((p[(j+1) % n] - p[j]) ^ (q[i] - p[j])) <= 0;
}

void solve()
{
    cin >> n >> m;
    for (int i = 0; i < n; i++) cin >> p[i].x >> p[i].y;
    for (int i = 0; i < m; i++) cin >> q[i].x >> q[i].y;
    for (int i = 0; i < n; i++) add[i] = idx[i] = 0;
    for (int i = 0; i < m; i++) {
        int s = -1;
        for (int j = 0; j < n; j++)
            if (vis(i, j)) { s = j; break; }
        if (s < 0) continue;
        int l = s, r = s;
        while (vis(i, (l - 1 + n) % n)) l = (l - 1 + n) % n;
        while (vis(i, r)) r = (r + 1) % n;
        for (int c = l; c != r; c = (c + 1) % n) {
            int reach = (r - c + n) % n;
            if (reach > add[c]) {
                add[c] = reach;
                idx[c] = i;
            }
        }
    }
    int bs = -1, bc = m + 1;
    for (int s = 0; s < n; s++) {
        int pos = s, rem = n, cnt = 0;
        while (rem > 0 && add[pos]) {
            rem -= add[pos];
            pos = (pos + add[pos]) % n;
            cnt++;
        }
        if (rem <= 0 && cnt < bc) {
            bc = cnt;
            bs = s;
        }
    }
    if (bc > m) {
        cout << -1 << endl;
        return;
    }
    cout << bc << endl;
    int pos = bs;
    for (int i = 0; i < bc; i++) {
        cout << idx[pos] + 1 << (i == bc - 1 ? '\n' : ' ');
        pos = (pos + add[pos]) % n;
    }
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
