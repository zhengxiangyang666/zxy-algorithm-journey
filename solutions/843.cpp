#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXV = 500000;
const int MOD = 1e9 + 7;

int notp[MAXV + 5], prime[MAXV + 5], ptot, minp[MAXV + 5];

void sieve() {
    notp[1] = 1;
    for (int i = 2; i <= MAXV; ++i) {
        if (!notp[i]) {
            prime[++ptot] = i;
            minp[i] = i;
        }
        for (int j = 1; j <= ptot && i * prime[j] <= MAXV; ++j) {
            notp[i * prime[j]] = 1;
            minp[i * prime[j]] = prime[j];
            if (i % prime[j] == 0) break;
        }
    }
}

// 分解质因数，返回质数 -> 指数
map<int, int> factorize(int x) {
    map<int, int> mp;
    while (x > 1) {
        int p = minp[x];
        int cnt = 0;
        while (x % p == 0) {
            x /= p;
            cnt++;
        }
        mp[p] = cnt;
    }
    return mp;
}

// 求解单个质数 p 的方案数
int solve_prime(int c, vector<int>& e) {
    if (e.empty()) {
        return (c == 0) ? 1 : 0;
    }
    int siz = e.size();
    int max_e = *max_element(e.begin(), e.end());
    int ans = 0;

    // c == 0 时，最大值可以全为 0，方案至少有 1
    if (c == 0) ans = 1;

    for (int L = 1; L <= max_e; ++L) {
        // 前缀 DP：pre[i][j] 前 i 个元素（上限 min(e, L)）凑出 j
        vector<vector<int>> pre(siz + 1, vector<int>(c + 1, 0));
        pre[0][0] = 1;
        for (int i = 1; i <= siz; ++i) {
            int ei = e[i - 1];
            int up = min(ei, L);
            for (int j = 0; j <= c; ++j) {
                if (!pre[i - 1][j]) continue;
                for (int k = 0; k <= up && j + k <= c; ++k) {
                    pre[i][j + k] = (pre[i][j + k] + pre[i - 1][j]) % MOD;
                }
            }
        }

        // 后缀 DP：suf[i][j] 从 i 到末尾（上限 min(e, L-1)）凑出 j
        vector<vector<int>> suf(siz + 2, vector<int>(c + 1, 0));
        suf[siz + 1][0] = 1;
        for (int i = siz; i >= 1; --i) {
            int ei = e[i - 1];
            int up = min(ei, L - 1);
            for (int j = 0; j <= c; ++j) {
                if (!suf[i + 1][j]) continue;
                for (int k = 0; k <= up && j + k <= c; ++k) {
                    suf[i][j + k] = (suf[i][j + k] + suf[i + 1][j]) % MOD;
                }
            }
        }

        // 枚举最后一个取到 L 的位置 i
        for (int i = 1; i <= siz; ++i) {
            if (e[i - 1] < L) continue;
            for (int j = 0; j <= c; ++j) {
                ans = (ans + 1LL * pre[i - 1][j] * suf[i + 1][c - j]) % MOD;
            }
        }
    }
    return ans;
}

void solve() {
    int n, x;
    cin >> n >> x;

    map<int, vector<int>> p_exps;   // 质数 -> 指数列表
    for (int i = 0; i < n; ++i) {
        int a;
        cin >> a;
        int tmp = a;
        while (tmp > 1) {
            int p = minp[tmp];
            int cnt = 0;
            while (tmp % p == 0) {
                tmp /= p;
                cnt++;
            }
            p_exps[p].push_back(cnt);
        }
    }

    map<int, int> x_fac = factorize(x);
    set<int> primes;
    for (auto &kv : p_exps) primes.insert(kv.first);
    for (auto &kv : x_fac) primes.insert(kv.first);

    i64 ans = 1;
    for (int p : primes) {
        int c = (x_fac.count(p) ? x_fac[p] : 0);
        vector<int>& e = p_exps[p];   // 若不存在则自动创建空 vector
        ans = ans * solve_prime(c, e) % MOD;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
