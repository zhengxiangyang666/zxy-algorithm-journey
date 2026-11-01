#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

bool isGood(const vector<int>& a, int sz) {
    int diff = 0;
    int n = (int)a.size();
    for (int i = 0; i < n - 1; ++i) {
        if (a[i] != a[i + 1]) ++diff;
    }
    return diff == sz - 1;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<int> sorted = a;
    sort(sorted.begin(), sorted.end());
    sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());
    for (int i = 0; i < n; ++i) {
        a[i] = lower_bound(sorted.begin(), sorted.end(), a[i]) - sorted.begin();
    }
    int sz = sorted.size();

    vector<int> cnt(sz, 0);
    vector<pair<int,int>> intervals;
    int badCnt = 0;

    int l = 0;
    while (l < n) {
        int r = l;
        while (r < n && a[r] == a[l]) ++r;
        int val = a[l];
        ++cnt[val];
        intervals.push_back({l, r - 1});
        l = r;
    }

    for (int i = 0; i < sz; ++i) {
        if (cnt[i] > 1) ++badCnt;
        if (cnt[i] > 3) {
            cout << "NO\n";
            return;
        }
    }

    if (badCnt > 2) {
        cout << "NO\n";
        return;
    }
    if (badCnt == 0) {
        cout << "YES\n";
        return;
    }

    vector<bool> isBad(sz, false);
    for (int i = 0; i < sz; ++i) {
        if (cnt[i] > 1) isBad[i] = true;
    }

    set<int> candidates;
    for (auto &pr : intervals) {
        int L = pr.first, R = pr.second;
        int val = a[L];
        if (isBad[val]) {
            if (L - 1 >= 0) candidates.insert(L - 1);
            candidates.insert(L);
            if (R + 1 < n) candidates.insert(R + 1);
            candidates.insert(R);
        }
    }

    if (isGood(a, sz)) {
        cout << "YES\n";
        return;
    }

    vector<int> pos(candidates.begin(), candidates.end());

    for (int i = 0; i < (int)pos.size(); ++i) {
        for (int j = i; j < (int)pos.size(); ++j) {
            int u = pos[i], v = pos[j];
            if (u == v) continue;
            swap(a[u], a[v]);
            if (isGood(a, sz)) {
                cout << "YES\n";
                return;
            }
            swap(a[u], a[v]);
        }
    }

    cout << "NO\n";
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
