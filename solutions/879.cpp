#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;

int n, m;
int parent[MAXN];
i64 sz[MAXN], edgeCnt[MAXN];

int find(int x) {
    if (parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        parent[i] = i;
        sz[i] = 1;
        edgeCnt[i] = 0;
    }
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        int ru = find(u), rv = find(v);
        if (ru != rv) {
            parent[ru] = rv;
            sz[rv] += sz[ru];
            edgeCnt[rv] += edgeCnt[ru] + 1;
        } else {
            edgeCnt[ru]++;
        }
    }
    i64 totalCost = 0;
    vector<i64> compSizes;
    for (int i = 1; i <= n; ++i) {
        if (find(i) == i) {
            i64 s = sz[i], e = edgeCnt[i];
            i64 complete = s * (s - 1) / 2;
            totalCost += complete - e;
            compSizes.push_back(s);
        }
    }
    if (totalCost > 0) {
        cout << totalCost << endl;
    } else {
        sort(compSizes.begin(), compSizes.end());
        cout << compSizes[0] * compSizes[1] << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
