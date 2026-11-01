#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

bool check() {
    int n, c;
    cin >> n >> c;
    vector<int> mat(c + 1, 0), s(c + 1, 0);

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        mat[x] = 1;
    }

    if (!mat[1]) return false;

    for (int i = 1; i <= c; ++i) {
        s[i] = s[i - 1] + mat[i];
    }

    for (int i = 2; i <= c; ++i) {
        if (!mat[i]) continue;
        for (int j = i; j <= c; j += i) {
            int r = min(c, j + i - 1);
            if (s[r] - s[j - 1] > 0) {
                if (!mat[j / i]) return false;
            }
        }
    }
    return true;
}

void solve() {
    cout << (check() ? "Yes" : "No") << endl;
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
