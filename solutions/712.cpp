#include <bits/stdc++.h>
using namespace std;
const int MAXN = 1000001;
int father[MAXN];
int sz[MAXN];        
int n;               
void build() {
    for (int i = 0; i <= n; i++) {
        father[i] = i;
        sz[i] = 1;
    }
}
int find(int x) {
    if (father[x] != x) {
        father[x] = find(father[x]);
    }
    return father[x];
}
bool isSameSet(int x, int y) {
    return find(x) == find(y);
}
void unionSet(int x, int y) {
    int fx = find(x);
    int fy = find(y);
    if (fx != fy) {
        if (sz[fx] >= sz[fy]) {
            sz[fx] += sz[fy];
            father[fy] = fx;
        }
        else {
            sz[fy] += sz[fx];
            father[fx] = fy;
        }
    }
}
void solve() {
    int m;
    cin >> n >> m;      
    build();
    vector<pair<int, int>> segs[11][11];
    for (int i = 0; i < m; ++i) {
        int a, d, k;
        cin >> a >> d >> k;
        segs[d][a % d].push_back({ a, a + k * d });
    }
    int ans = n;
    for (int d = 1; d <= 10; ++d) {
        for (int rem = 0; rem < d; ++rem) {
            auto& seg = segs[d][rem];
            sort(seg.begin(), seg.end());
            int sz_seg = (int)seg.size();
            int l = 0;
            while (l < sz_seg) {
                int L = seg[l].first;
                int R = seg[l].second;
                int r = l + 1;
                while (r < sz_seg && seg[r].first <= R) {
                    R = max(R, seg[r].second);
                    ++r;
                }
                for (int pos = L; pos < R; pos += d) {
                    if (!isSameSet(pos, pos + d)) {
                        unionSet(pos, pos + d);
                        --ans;
                    }
                }
                l = r;
            }
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
