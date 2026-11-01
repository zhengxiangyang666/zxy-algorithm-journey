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
        int total = 1 << n;
        vector<bool> used(total, false);
        
        cout << total - 1;
        used[total - 1] = true;
        
        for (int i = n - 1; i >= 1; --i) {
            int num = (1 << i) - 1;
            int limit = 1 << (n - i - 1);
            // 先输出 j = 0 的情况
            int val0 = num;
            cout << ' ' << val0;
            used[val0] = true;
            // 然后 j 从 1 开始
            for (int j = 1; j < limit; ++j) {
                int val = (j << (i + 1)) + num;
                cout << ' ' << val;
                used[val] = true;
            }
        }
        
        for (int i = 0; i < total; ++i) {
            if (!used[i]) {
                cout << ' ' << i;
            }
        }
        cout << '\n';
    }
    return 0;
}
