#include <bits/stdc++.h>
using namespace std;

bool check(vector<int>& a, int k, int m) {
    int n = a.size();
    vector<int> cnt(m + 2, 0);  
    int seg = 0, cur_mex = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] <= m) cnt[a[i]]++;
        while (cur_mex <= m && cnt[cur_mex] > 0) cur_mex++;
        if (cur_mex >= m) {          
            seg++;
            fill(cnt.begin(), cnt.begin() + m + 1, 0);
            cur_mex = 0;
        }
    }
    return seg >= k;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        int l = 0, r = n + 1;
        int ans = 0;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (check(a, k, mid)) {
                ans = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
