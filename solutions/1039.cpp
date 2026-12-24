#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    string role;
    int T;
    cin >> role >> T;

    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<int> lst(n);
        i64 sum = 0;
        for (int i = 0; i < n; ++i) {
            cin >> lst[i];
            sum += lst[i];
        }
        sort(lst.begin(), lst.end());

        if (role == "Alice") {
            vector<bool> vis(n + 1, false);
            for (int x : lst) {
                vis[x] = true;
            }
            vector<int> other;
            for (int i = 1; i <= n; ++i) {
                if (!vis[i]) {
                    other.push_back(i);
                }
            }
            int idx = k - (sum % (k + 1));
            lst.push_back(other[idx]);

            for (int i = 0; i < (int)lst.size(); ++i) {
                cout << lst[i] << (i + 1 == (int)lst.size() ? "" : " ");
            }
            cout << endl;
        } else {
            cout << lst[sum % (k + 1)] << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
