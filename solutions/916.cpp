#include <bits/stdc++.h>
using namespace std;

long long n;
map<long long, int> mp;

int calc(long long N) {
    if (mp.count(N)) return mp[N];
    vector<long long> vec;
    for (long long i = 1; i * i <= N; ++i) {
        if (N % i == 0) {
            vec.push_back(i);
            if (i != N / i) vec.push_back(N / i);
        }
    }
    sort(vec.begin(), vec.end());
    int d = vec.size();
    vector<int> dp(d, 1e9), stc;
    dp[0] = 0;
    stc.push_back(0);
    for (int i = 1; i < d; ++i) {
        for (int x : stc) {
            dp[i] = min(dp[i], dp[x] + (int)((vec[i] - 1) / vec[x]));
        }
        while (!stc.empty() && dp[stc.back()] >= dp[i]) stc.pop_back();
        stc.push_back(i);
    }
    return mp[N] = dp[d - 1];
}

void solve() {
    cin >> n;
    cout << calc(n + 1) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    n++;
    vector<int> vec;
    for (int i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            vec.push_back(i);
            if (i != n / i) vec.push_back(n / i);
        }
    }
    sort(vec.begin(), vec.end());
    int sz = vec.size();
    vector<int> dp(sz, 1e9);
    dp[0] = 0;
    for (int i = 1; i < sz; ++i) {
        for (int j = 0; j < i; ++j) {
            dp[i] = min(dp[i], dp[j] + (vec[i] - 1) / vec[j]);
        }
    }
    int ans = 1e9;
    for (int i = 0; i < sz; ++i) {
        ans = min(ans, dp[i] + (n - vec[i]) / vec[i]);
    }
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
