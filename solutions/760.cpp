#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXS = 512;
const int INF = 1e9;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<int> best(MAXS, INF);
    best[0] = -1;

    for (int x : a) {
        for (int s = 0; s < MAXS; ++s) {
            if (best[s] < x) {
                int ns = s ^ x;
                if (x < best[ns]) {
                    best[ns] = x;
                }
            }
        }
    }

    vector<int> ans;
    for (int s = 0; s < MAXS; ++s) {
        if (best[s] != INF) ans.push_back(s);
    }

    cout << ans.size() << endl;
    for (int i = 0; i < (int)ans.size(); ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
