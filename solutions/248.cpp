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
        for (int i = 0; i < n; ++i) cin >> a[i];
        for (int i = 0; i < n; ++i) cin >> b[i];

        bool ok = true;
        // 最后一个元素必须相等
        if (a[n-1] != b[n-1]) {
            ok = false;
        } else {
            // 从右向左检查每个位置
            for (int i = n-2; i >= 0; --i) {
                if (a[i] == b[i]) continue;
                if ((a[i] ^ a[i+1]) == b[i]) continue;
                if ((a[i] ^ b[i+1]) == b[i]) continue;
                ok = false;
                break;
            }
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}
