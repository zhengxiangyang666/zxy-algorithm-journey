#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
struct Node {
    i64 x, y;
    string dir;
};
bool operator<(const Node& a, const Node& b) {
    if (a.x != b.x) return a.x < b.x;
    if (a.y != b.y) return a.y < b.y;
    return a.dir < b.dir;
}
string get(string dir, bool hflag, bool lflag) {
    int dx = (dir[0] == 'D') ? 1 : -1;
    int dy = (dir[1] == 'R') ? 1 : -1;
    if (hflag) dx = -dx;
    if (lflag) dy = -dy;
    string nd;
    nd += (dx == 1) ? 'D' : 'U';
    nd += (dy == 1) ? 'R' : 'L';
    return nd;
}
void solve() {
    i64 n, m, x1, y1, x2, y2;
    string dir;
    cin >> n >> m >> x1 >> y1 >> x2 >> y2 >> dir;
    i64 x = x1, y = y1;
    i64 bounce = 0;
    if (x == x2 && y == y2) {
        cout << 0 << endl;
        return;
    }
    map<Node, bool> vis;
    vis[{x, y, dir}] = true;
    while (true) {
        i64 h = (dir[0] == 'D') ? (n - x) : (x - 1);
        i64 l = (dir[1] == 'R') ? (m - y) : (y - 1);
        i64 step = min(h, l);
        i64 nx = x, ny = y;
        if (dir[0] == 'D') nx += step; else nx -= step;
        if (dir[1] == 'R') ny += step; else ny -= step;
        bool onPath = false;
        if (min(x, nx) <= x2 && x2 <= max(x, nx) &&
            min(y, ny) <= y2 && y2 <= max(y, ny) &&
            abs(x2 - x) == abs(y2 - y)) {
            onPath = true;
        }
        if (onPath) {
            cout << bounce << endl;
            return;
        }
        x = nx;
        y = ny;
        bool hflag = (step == h);
        bool lflag = (step == l);
        dir = get(dir, hflag, lflag);
        bounce++;
        Node cur = {x, y, dir};
        if (vis.count(cur)) {
            cout << -1 << endl;
            return;
        }
        vis[cur] = true;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    i64 T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
