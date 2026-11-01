#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 400005;
int w[N];

void solve() {
    int n;
    string s;
    cin >> n >> s;
    s = " " + s;

    queue<int> q;
    for (int i = n; i >= 1; --i) {
        if (s[i] == '0') q.push(i);
    }

    int cnt = 0;
    i64 sum = 0;

    for (int i = n; i >= 1; --i) {
        if (s[i] == '1') {
            while (!q.empty() && q.front() >= i) {
                sum += q.front();
                q.pop();
            }
            if (!q.empty()) {
                sum += q.front();
                q.pop();
            } else {
                w[++cnt] = i;
            }
        }
    }

    while (!q.empty()) {
        sum += q.front();
        q.pop();
    }

    sort(w + 1, w + cnt + 1);
    for (int i = cnt / 2 + 1; i <= cnt; ++i) {
        sum += w[i];
    }

    cout << sum << endl;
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
