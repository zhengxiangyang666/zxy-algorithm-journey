#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        long long m;
        cin >> n >> m;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        int max_len = 1, cur_len = 1;
        for (int i = 1; i < n; ++i) {
            if (a[i] == a[i-1]) cur_len++;
            else cur_len = 1;
            max_len = max(max_len, cur_len);
        }
        cout << (max_len >= m ? "NO" : "YES") << '\n';
    }
    return 0;
}
