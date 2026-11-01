#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n;
    cin >> n;
    vector<pair<int, int>> pts(n);
    vector<int> xs(n), ys(n);
    for (int i = 0; i < n; ++i) {
        cin >> pts[i].first >> pts[i].second;
        xs[i] = pts[i].first;
        ys[i] = pts[i].second;
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    int nx = xs.size(), ny = ys.size();
    vector<vector<int>> st(nx + 1);
    for (auto& p : pts) {
        int x = lower_bound(xs.begin(), xs.end(), p.first) - xs.begin() + 1;
        int y = lower_bound(ys.begin(), ys.end(), p.second) - ys.begin() + 1;
        st[x].push_back(y);
    }
    vector<int> cntR(ny + 2, 0), cntL(ny + 2, 0);
    vector<int> pref(ny + 2, 0);
    for (int x = 1; x <= nx; ++x) {
        for (int y : st[x]) {
            cntR[y]++;
            pref[y] = 1;   
        }
    }
    for (int i = 1; i <= ny; ++i) pref[i] += pref[i - 1];
    int minR = ny + 1, maxR = 0;
    for (int y = 1; y <= ny; ++y) {
        if (cntR[y]) {
            minR = min(minR, y);
            maxR = max(maxR, y);
        }
    }
    int minL = ny + 1, maxL = 0;
    i64 ans = 0;
    for (int x = 1; x <= nx; ++x) {
        if (st[x].empty()) continue;
        for (int y : st[x]) {
            cntL[y]++;
            cntR[y]--;
            minL = min(minL, y);
            maxL = max(maxL, y);
            if (cntR[y] == 0) {
                if (y == minR) {
                    while (minR <= ny && cntR[minR] == 0) minR++;
                }
                if (y == maxR) {
                    while (maxR >= 1 && cntR[maxR] == 0) maxR--;
                }
            }
        }

        if (minL > maxL || minR > maxR) {
            if (minR > maxR) break; 
            continue;
        }
        int L = max(minL, minR);
        int R = min(maxL, maxR);
        if (L < R) {
            ans += pref[R - 1] - pref[L - 1];
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
