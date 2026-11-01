#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1005;
int fa1[MAXN], sz1[MAXN], fa2[MAXN], sz2[MAXN];
void build1(int n) {
    for (int i = 0; i <= n; i++) {
        fa1[i] = i;
        sz1[i] = 1;
    }
}
void build2(int n) {
    for (int i = 0; i <= n; i++) {
        fa2[i] = i;
        sz2[i] = 1;
    }
}
int find1(int x) {
    return fa1[x] == x ? x : fa1[x] = find1(fa1[x]);
}
int find2(int x) {
    return fa2[x] == x ? x : fa2[x] = find2(fa2[x]);
}
bool same1(int x, int y) {
    return find1(x) == find1(y);
}
bool same2(int x, int y) {
    return find2(x) == find2(y);
}
void unite1(int x, int y) {
    int fx = find1(x), fy = find1(y);
    if (fx != fy) {
        if (sz1[fx] >= sz1[fy]) {
            sz1[fx] += sz1[fy];
            fa1[fy] = fx;
        } else {
            sz1[fy] += sz1[fx];
            fa1[fx] = fy;
        }
    }
}
void unite2(int x, int y) {
    int fx = find2(x), fy = find2(y);
    if (fx != fy) {
        if (sz2[fx] >= sz2[fy]) {
            sz2[fx] += sz2[fy];
            fa2[fy] = fx;
        } else {
            sz2[fy] += sz2[fx];
            fa2[fx] = fy;
        }
    }
}
void solve() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    build1(n);
    build2(n);
    int m1;
    cin >> m1;
    for (int i = 0; i < m1; i++) {
        int u, v;
        cin >> u >> v;
        unite1(u, v);
    }
    int m2;
    cin >> m2;
    for (int i = 0; i < m2; i++) {
        int u, v;
        cin >> u >> v;
        unite2(u, v);
    }
    vector<pair<int, int>> ans;
    for (int u = 1; u <= n; u++) {
        for (int v = u + 1; v <= n; v++) {
            if (!same1(u, v) && !same2(u, v)) {
                ans.emplace_back(u, v);
                unite1(u, v);
                unite2(u, v);
            }
        }
    }
    cout << ans.size() << endl;
    for (auto &e : ans) {
        cout << e.first << ' ' << e.second << endl;
    }
}   // 这里补上 solve() 的闭合括号
int main() {
    solve();
    return 0;
}
