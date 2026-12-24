#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 300005;

int T, n, q, X, V, I;
int cnt0, cnt1, cnt, ans, tot;
char c[MAXN];

void init() {
    cnt = cnt0 = cnt1 = ans = tot = 0;

    for (int i = 1; i <= n; ++i) {
        if (c[i] == 'I') {
            if (i < n && (c[i + 1] == 'V' || c[i + 1] == 'X')) --ans;
            else ++ans;
        } else if (c[i] == 'V') {
            ans += 5;
        } else if (c[i] == 'X') {
            ans += 10;
        }
    }

    for (int i = 1; i <= n; ) {
        if (c[i] != '?') {
            ++i;
            continue;
        }

        int j = i;
        while (j <= n && c[j] == '?') ++j;

        int len = j - i;
        int L = (i > 1 && c[i - 1] == 'I');
        int R = (j <= n && (c[j] == 'V' || c[j] == 'X'));

        cnt += len;
        if (len == 1 && L && R) {
            ans -= 2;
        } else {
            cnt0 += L;
            cnt1 += R;
            tot += (len - L - R) / 2;
        }

        i = j;
    }
}

void solve() {
    I = min(I, cnt);
    V = min(V, cnt - I);
    X = cnt - I - V;

    int res = ans + I + V * 5 + X * 10;
    V += X;

    int d1 = min(cnt1, I);
    I -= d1;

    int d2 = min(cnt0, V);
    V -= d2;

    res -= 2 * (d1 + d2 + min({tot, I, V}));
    cout << res << '\n';
}
