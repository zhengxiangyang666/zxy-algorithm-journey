#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

bool check(i64 x, i64 y, vector<pair<i64, i64>> a, bool f) {
    map<pair<i64, i64>, i64, greater<pair<i64, i64>>> m1, m2;
    for (auto& p : a) {
        m1[{p.first, p.second}]++;
        m2[{p.second, p.first}]++;
    }

    i64 X = x, Y = y;
    int used = 0;
    bool turn = f;

    while (used < (int)a.size()) {
        if (turn) {
            if (m1.empty() || (*m1.begin()).first.first != X) return false;
            while (!m1.empty() && (*m1.begin()).first.first == X) {
                auto it = m1.begin();
                i64 yy = (*it).first.second;
                i64 cnt = (*it).second;
                Y -= yy * cnt;
                used += cnt;

                m1.erase(it);
                m2.erase({ yy, X });
            }
        }
        else {
            if (m2.empty() || (*m2.begin()).first.first != Y) return false;
            while (!m2.empty() && (*m2.begin()).first.first == Y) {
                auto it = m2.begin();
                i64 xx = (*it).first.second;
                i64 cnt = (*it).second;
                X -= xx * cnt;
                used += cnt;

                m2.erase(it);
                m1.erase({ xx, Y });
            }
        }
        turn = !turn;
    }
    return true;
}

void solve() {
    int n;
    cin >> n;
    vector<pair<i64, i64>> a(n);
    i64 mx = 0, my = 0, total = 0;
    for (auto& p : a) {
        cin >> p.first >> p.second;
        mx = max(mx, p.first);
        my = max(my, p.second);
        total += p.first * p.second;
    }

    vector<pair<i64, i64>> ans;
    if (total % mx == 0) {
        i64 y = total / mx;
        if (check(mx, y, a, true)) ans.push_back({ mx, y });
    }
    if (mx != total / my && total % my == 0) {
        i64 x = total / my;
        if (check(x, my, a, false)) ans.push_back({ x, my });
    }

    cout << ans.size() << '\n';
    for (auto& p : ans) {
        cout << p.first << ' ' << p.second << '\n';
    }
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
