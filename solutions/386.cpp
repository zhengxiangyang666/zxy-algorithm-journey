#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

vector<int> getDiv(int n) {
    vector<int> res;
    for (int i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            res.push_back(i);
            if (i != n / i) res.push_back(n / i);
        }
    }
    sort(res.begin(), res.end());
    return res;
}

int diffCnt(const string& s, int len, const string& pat) {
    int cnt = 0;
    for (int i = 0; i < (int)s.size(); ++i) {
        if (s[i] != pat[i % len]) {
            ++cnt;
            if (cnt > 1) return cnt;
        }
    }
    return cnt;
}

void solve() {
    int n;
    string s;
    cin >> n >> s;

    vector<int> divs = getDiv(n);
    int ans = n;

    for (int p : divs) {
        string pre = s.substr(0, p);
        if (diffCnt(s, p, pre) <= 1) {
            ans = p;
            break;
        }
        string suf = s.substr(n - p, p);
        if (diffCnt(s, p, suf) <= 1) {
            ans = p;
            break;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
