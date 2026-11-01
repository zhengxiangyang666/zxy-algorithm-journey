#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 300005;

int n, m, K, w, cnt;
int id[MAXN];
vector<int> ans;

struct Node {
    int p, op;
    bool operator < (const Node &o) const {
        return p < o.p;
    }
} a[MAXN];

void solve() {
    cin >> n >> m >> K >> w;
    cnt = 0;
    for (int i = 1; i <= n; ++i) {
        int p;
        cin >> p;
        a[++cnt] = {p, 0};
    }
    for (int i = 1; i <= m; ++i) {
        int p;
        cin >> p;
        a[++cnt] = {p, 1};
    }
    a[++cnt] = {0, 1};
    a[++cnt] = {w + 1, 1};
    sort(a + 1, a + cnt + 1);
    ans.clear();
    for (int i = 1, j; i < cnt; i = j) {
        if (a[i].op == 1) {
            for (j = i + 1; a[j].op == 0; ++j);
            if (j - i > 1) {
                m = 0;
                id[++m] = a[i + 1].p;
                for (int k = i + 2; k < j; ++k) {
                    if (a[k].p <= id[m] + K - 1);
                    else id[++m] = a[k].p;
                }
                id[m + 1] = a[j].p;
                for (int t = m; t >= 1; --t) {
                    if (id[t] + K - 1 >= id[t + 1]) {
                        id[t] = id[t + 1] - K;
                    }
                }
                if (id[1] <= a[i].p) {
                    cout << -1 << endl;
                    return;
                }
                for (int t = 1; t <= m; ++t) {
                    ans.push_back(id[t]);
                }
            }
        }
    }
    cout << (int)ans.size() << endl;
    for (int x : ans) {
        cout << x << " ";
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
