#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
i64 C2(i64 x) {
    return x * (x - 1) / 2;
}

void solve() {
    int n, k, q;
    cin >> n >> k >> q;

    vector<vector<int>> rank(k, vector<int>(n));
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> rank[i][j];
        }
    }

    vector<vector<int>> L(k), R(k);
    vector<vector<i64>> pref(k);

    for (int id = 0; id < k; ++id) {
        set<int> st;
        vector<int> pos;
        for (int i = 0; i < n; ++i) {
            st.insert(rank[id][i]);
            if ((int)st.size() == i + 1) {
                pos.push_back(i);
            }
        }

        int m = (int)pos.size();
        L[id].resize(m);
        R[id].resize(m);
        pref[id].assign(m + 1, 0);

        int prev = -1;
        for (int b = 0; b < m; ++b) {
            int l = (b == 0 ? 0 : pos[b - 1] + 1);
            int r = pos[b];
            L[id][b] = l;
            R[id][b] = r;
            i64 len = r - l + 1;
            pref[id][b + 1] = pref[id][b] + C2(len);
        }
    }

    i64 last = 0;
    while (q--) {
        int id, l, r;
        cin >> id >> l >> r;

        id = (id + last) % k;
        l = (l + last) % n;
        r = (r + last) % n;
        if (l > r) swap(l, r);

        int bl = upper_bound(R[id].begin(), R[id].end(), l) - R[id].begin();
        int br = upper_bound(R[id].begin(), R[id].end(), r) - R[id].begin();

        i64 ans = 0;
        if (bl == br) {
            ans = C2(r - l + 1);
        }
        else {
            ans += C2(R[id][bl] - l + 1);
            ans += C2(r - L[id][br] + 1);
            if (bl + 1 <= br - 1) {
                ans += pref[id][br] - pref[id][bl + 1];
            }
        }

        cout << ans << '\n';
        last = ans;
    }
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
