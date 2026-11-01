#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = 1e18;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> cnt(n, 0);
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            if (x < n) cnt[x]++;
        }
        int mex = 0;
        while (mex < n && cnt[mex] > 0) mex++;  // 初始MEX
        
        vector<ll> dp(mex + 1, INF);
        dp[0] = 0;
        for (int i = 1; i <= mex; ++i) {
            for (int j = 0; j < i; ++j) {
                if (cnt[j] == 0) continue;
                ll cost = 1LL * i * (cnt[j] - 1) + j + dp[j];
                dp[i] = min(dp[i], cost);
            }
        }
        cout << dp[mex] << '\n';
    }
    return 0;
}
