#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n), b(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i] >> b[i];
        }
        vector<bool> keep(n, true);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                if (a[j] <= a[i] && b[i] <= b[j]) {
                    keep[i] = false;
                    break;
                }
            }
        }
        vector<int> ans;
        for (int i = 0; i < n; ++i) {
            if (keep[i]) ans.push_back(i + 1);
        }
        cout << ans.size() << '\n';
        for (size_t i = 0; i < ans.size(); ++i) {
            cout << ans[i] << " \n"[i + 1 == ans.size()];
        }
    }
    return 0;
}
