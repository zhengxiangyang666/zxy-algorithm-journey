#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n;
string s, t;

void getOps(vector<int>& a, vector<pair<int, int>>& ops) {
    int l = 1;
    while (l <= n) {
        if (a[l] == 0) { ++l; continue; }
        int r = l;
        while (r + 1 <= n && a[r + 1] == 1) ++r;
        if (r > l) {
            ops.push_back({l, r});
            for (int k = l; k <= r; ++k) a[k] = 0;
        }
        l = r + 1;
    }

    int L = 0, R = 0;
    l = 1;
    while (l < n) {
        if (a[l] == 0 && a[l + 1] == 0) {
            L = l;
            R = l + 1;
            break;
        }
        ++l;
    }

    if (L == 0) {
        int mid = n / 2;
        if (a[mid] == 1) ++mid;
        int nl = max(1, mid - 1);
        int nr = min(n, mid + 1);
        ops.push_back({nl, nr});
        for (int k = nl; k <= nr; ++k) a[k] ^= 1;
        l = 1;
        while (l < n) {
            if (a[l] == 0 && a[l + 1] == 0) {
                L = l;
                R = l + 1;
                break;
            }
            ++l;
        }
    }

    while (L != 1 || R != n) {
        while (L > 1 && a[L - 1] == 0) --L;
        while (R < n && a[R + 1] == 0) ++R;
        if (L == 1 && R == n) break;

        ops.push_back({L, R});
        for (int k = L; k <= R; ++k) a[k] ^= 1;

        int fgl = (L != 1);
        int fgr = (R != n);
        int nl = L - fgl;
        int nr = R + fgr;
        ops.push_back({nl, nr});
        for (int k = nl; k <= nr; ++k) a[k] ^= 1;

        L = nl;
        R = nr;
    }
}

void solve() {
    cin >> n >> s >> t;
    vector<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = s[i - 1] - '0';
    for (int i = 1; i <= n; ++i) b[i] = t[i - 1] - '0';

    vector<pair<int, int>> opA, opB;
    getOps(a, opA);
    getOps(b, opB);

    reverse(opB.begin(), opB.end());

    vector<pair<int, int>> all = opA;
    for (auto &p : opB) {
        all.push_back(p);
    }

    cout << all.size() << endl;
    for (auto &p : all) {
        cout << p.first << ' ' << p.second << endl;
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
