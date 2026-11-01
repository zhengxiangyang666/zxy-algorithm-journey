#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 300005;

int T, n, q, X, V, I;
int tag[MAXN], cnt0, cnt1, cnt, ans, tot;
char c[MAXN];

void init() {
    cnt = cnt0 = cnt1 = ans = tot = 0;
    for (int i = 1; i <= n; ++i) tag[i] = 0;
    for (int i = 1; i <= n; ++i) {
        if (c[i] == '?') {
            if (i > 1 && c[i - 1] == 'I') ++tag[i];
            if (i < n && (c[i + 1] == 'V' || c[i + 1] == 'X')) ++tag[i];
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (tag[i] == 1) {
            if (i > 1 && c[i - 1] == 'I') ++cnt0;
            if (i < n && (c[i + 1] == 'V' || c[i + 1] == 'X')) ++cnt1;
        } else if (tag[i] == 2) {
            ans -= 2;
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (c[i] == '?') ++cnt;
    }
    for (int i = 1; i <= n; ++i) {
        if (c[i] == 'I') {
            if (i != n && (c[i + 1] == 'V' || c[i + 1] == 'X')) --ans;
            else ++ans;
        } else if (c[i] == 'V') {
            ans += 5;
        } else if (c[i] == 'X') {
            ans += 10;
        }
    }
    for (int i = 1; i <= n; ++i) {
        if (c[i] != '?' || tag[i]) continue;
        int j = i;
        while (j + 1 <= n && c[j + 1] == '?' && !tag[j + 1]) ++j;
        tot += (j - i + 1) / 2;
        i = j;
    }
}

void solve() {
    if (I > cnt) {
        I = cnt;
        V = 0;
        X = 0;
    } else if (V > cnt - I) {
        V = cnt - I;
        X = 0;
    } else {
        X = cnt - I - V;
    }

    int nowans = ans + I + V * 5 + X * 10;
    V += X;
    X = 0;

    int delta = min(cnt1, I);
    I -= delta;
    nowans -= 2 * delta;

    delta = min(cnt0, V);
    V -= delta;
    nowans -= 2 * delta;

    cout << nowans - 2 * min({tot, I, V}) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> T;
    while (T--) {
        cin >> n >> q;
        for (int i = 1; i <= n; ++i) cin >> c[i];
        init();
        while (q--) {
            cin >> X >> V >> I;
            solve();
        }
    }
    return 0;
}
