#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 n, k;
    cin >> n >> k;
    vector<int> arr(n);
    for (i64 i = 0; i < n; ++i) {
        cin >> arr[i];
    }
    i64 cur = 1, idx = 0;
    while (k--) {
        cur += idx;
        while (idx < n && arr[idx] <= cur) {
            ++idx;
            ++cur;
        }
    }
    cout << cur << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
