#include <bits/stdc++.h>
using namespace std;

vector<int> b;

bool dfs(int idx, int sum, int target) {
    if (sum == target) return true;
    if (idx == (int)b.size()) return false;
    bool ans = false;
    ans = ans || dfs(idx + 1, sum, target);
    ans = ans || dfs(idx + 1, sum + b[idx], target);
    return ans;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    for (int i = 0; i < n; ++i) {
        int target = abs(a[i]);
        b.clear();
        for (int j = 0; j < n; ++j) {
            if (j == i) continue;
            b.push_back(abs(a[j]));
        }
        if (dfs(0, 0, target)) {
            cout << "YES" << endl;
            return;
        }
    }
    cout << "NO" << endl;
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
