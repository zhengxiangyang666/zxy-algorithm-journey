#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 1e5 + 5;
int len[MAXN];

vector<int> get(int x, int id) {
    vector<int> ans;
    int cnt = 0;
    while (x > 0) {
        ans.push_back(x % 2);
        x /= 2;
        cnt++;
    }
    len[id] = cnt;
    reverse(ans.begin(), ans.end());
    return ans;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    vector<vector<int>> b(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        b[i] = get(a[i], i);
    }

    i64 ans = 0;
    int maxLen = 0;
    for (int i = 0; i < n; ++i) maxLen = max(maxLen, len[i]);

    for (int j = 0; j < maxLen; ++j) {
        bool f1 = false, f0 = false;
        for (int i = 0; i < n; ++i) {
            if (j >= len[i]) {
                f0 = true;
                continue;
            }
            if (b[i][j] == 1) f1 = true;
            else f0 = true;
            if (f1 && f0) break;
        }
        if (f1 && f0) {
            for (int i = 0; i < n; ++i) {
                if (j < len[i] && b[i][j] == 1) {
                    ans += len[i] - j;
                    len[i] = j;
                }
            }
        }
    }

    sort(len, len + n);
    int mid = len[n / 2];
    for (int i = 0; i < n; ++i) {
        ans += abs(len[i] - mid);
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}1
