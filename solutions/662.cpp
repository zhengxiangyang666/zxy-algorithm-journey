#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n;

void solve() {
    cin >> n;
    if (n == 1) {
        int l; cin >> l;
        for (int i = 0, x; i < l; ++i) cin >> x;
        cout << 0 << '\n';
        return;
    }

    vector<vector<int>> a(n);
    vector<int> mex(n);
    vector<int> cntmex(n);
    vector<map<int, int>> glo(n);
    unordered_map<int, int> total_cnt;

    i64 ans = 0;
    int sum = 0;
    int summex = 0;

    for (int i = 0, l; i < n; i++) {
        cin >> l;
        sum += l;
        for (int j = 0, x; j < l; j++) {
            cin >> x;
            glo[i][x]++;
            total_cnt[x]++;
            a[i].push_back(x);
        }
        int cur = 0;
        while (glo[i].count(cur)) cur++;
        mex[i] = cur;
        cntmex[cur]++;
        summex += cur;
    }
没有选中的贡献
    i64 fixed = 0;
    for (int i = 0; i < n; ++i) {
        fixed += 1LL * mex[i] * (sum - (int)a[i].size());
    }
    fixed *= (n - 2);
    //删除自己的
    i64 source = 0;
    for (int i = 0; i < n; ++i) {
        for (int x : a[i]) {
            source += (x < mex[i] ? x : mex[i]);
        }
    }
    source *= (n - 1);
    //增加的贡献
    vector<int> delta(n);
    for (int i = 0; i < n; ++i) {
        int v = mex[i] + 1;
        while (glo[i].count(v)) ++v;
        delta[i] = v - mex[i];
    }

    i64 target = 0;
    for (int i = 0; i < n; ++i) {
        target += 1LL * mex[i] * (sum - (int)a[i].size()) + 1LL * delta[i] * total_cnt[mex[i]];
    }

    ans = fixed + source + target;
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
