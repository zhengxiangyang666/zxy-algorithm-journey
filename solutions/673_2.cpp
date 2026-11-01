#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;

int lp[MAXN];
int rankVal[MAXN];

void sieve() {
    vector<int> primes;
    for (int i = 2; i < MAXN; ++i) {
        if (!lp[i]) {
            lp[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            if (p > lp[i] || 1LL * i * p >= MAXN) break;
            lp[i * p] = p;
        }
    }
}

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(m + 1);
    for (int i = 1; i <= m; ++i) cin >> a[i];
    sort(a.begin() + 1, a.end(), greater<int>());

    bool ok = true;
    for (int i = 1; i <= n; ++i) {
        if (rankVal[i] > m) {
            ok = false;
            break;
        }
    }
    if (!ok) {
        cout << -1 << endl;
        return;
    }

    for (int i = 1; i <= n; ++i) {
        cout << a[rankVal[i]] << (i == n ? "" : " ");
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve();

    rankVal[1] = 1;
    for (int i = 2; i < MAXN; ++i) {
        rankVal[i] = rankVal[i / lp[i]] + 1;
    }

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
