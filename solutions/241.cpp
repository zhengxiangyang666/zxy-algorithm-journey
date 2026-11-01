#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int n;
vector<int> a, b;
map<tuple<int, int, int>, int> memo;  // (i, lastA, lastB) -> 方案数

// 递归函数：处理第 i 列，上一列结束时 a 的值为 lastA，b 的值为 lastB
int dfs(int i, int lastA, int lastB) {
    if (i == n) return 1;  // 所有列处理完毕，一种方案
    auto key = make_tuple(i, lastA, lastB);
    if (memo.count(key)) return memo[key];

    int curA = a[i], curB = b[i];
    int res = 0;

    // 不交换
    if (curA >= lastA && curB >= lastB) {
        res = (res + dfs(i + 1, curA, curB)) % MOD;
    }
    // 交换
    if (curB >= lastA && curA >= lastB) {
        res = (res + dfs(i + 1, curB, curA)) % MOD;
    }

    return memo[key] = res;
}

void solve() {
    cin >> n;
    a.resize(n); b.resize(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    memo.clear();
    // 初始时 lastA = lastB = -1，保证任何值都满足 >= -1
    int ans = dfs(0, -1, -1);
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

#include<bits/stdc++.h>
using namespace std;

constexpr long long MOD = 998244353;

int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	int t;
	cin >> t;
	
	while(t--) {
		int n;
		cin >> n;
		
		vector<int> a(n), b(n);
		
		for(auto &ai : a) cin >> ai;
		for(auto &bi : b) cin >> bi;
		
		vector<vector<long long>> dp(2, vector<long long>(n));
		
		dp[0][0] = dp[1][0] = 1;
		
		for(int i=1; i < n; i++) {
			if (a[i] >= a[i-1] && b[i] >= b[i-1])
				dp[0][i] += dp[0][i-1], dp[1][i] += dp[1][i-1];
			
			if (a[i] >= b[i-1] && b[i] >= a[i-1])
				dp[1][i] += dp[0][i-1], dp[0][i] += dp[1][i-1];
				
				dp[0][i] %= MOD;
				dp[1][i] %= MOD;
		}
		
		cout << (dp[0][n-1] + dp[1][n-1]) % MOD << "\n";
	}
}这个ac了
