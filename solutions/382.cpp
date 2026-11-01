#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 5010;
int diff[MAXN];
int n;
string s;

bool check(int k) {
    memset(diff, 0, sizeof(diff));
    int cur = 0;
    for (int i = 1; i <= n - k + 1; ++i) {
        cur += diff[i];
        int c = s[i] - '0';
        if (cur & 1) c = 1 - c;
        if (c == 0) {
            ++cur;
            ++diff[i];
            --diff[i + k];
        }
    }
    for (int i = n - k + 2; i <= n; ++i) {
        cur += diff[i];
        int c = s[i] - '0';
        if (cur & 1) c = 1 - c;
        if (c == 0) return false;
    }
    return true;
}

void solve() {
    cin >> n >> s;
    s = " " + s;
    for (int k = n; k >= 1; --k) {
        if (check(k)) {
            cout << k << '\n';
            break;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
