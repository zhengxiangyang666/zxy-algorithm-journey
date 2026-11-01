#include <bits/stdc++.h>
using namespace std;
const int MAXN = 500005;
const int ALPHA = 26;
int n;
int ch[MAXN][ALPHA];
int passCnt[MAXN];
int idx = 0;
int bit[MAXN];
int lowbit(int x) {
    return x & -x;
}
void add(int pos, int val) {
    while (pos <= n) {
        bit[pos] += val;
        pos += lowbit(pos);
    }
}
int sum(int pos) {
    int res = 0;
    while (pos > 0) {
        res += bit[pos];
        pos -= lowbit(pos);
    }
    return res;
}
int query(int l, int r) {
    if (l > r) return 0;
    return sum(r) - sum(l - 1);
}
void init() {
    for (int j = 1; j <= n; ++j) {
        add(j, j);
    }
}
void insert_word(const string& s) {
    int u = 0;
    int len = 0;
    passCnt[u]++;
    for (char chh : s) {
        int c = chh - 'a';
        if (!ch[u][c]) {
            ch[u][c] = ++idx;
        }
        u = ch[u][c];
        passCnt[u]++;
        len++;
        int j = passCnt[u];
        int old_val = query(j, j);
        int old_f = old_val ^ j;
        int new_f = len;
        if (new_f > old_f) {
            int new_val = new_f ^ j;
            add(j, new_val - old_val);
        }
    }
}
void solve() {
    cin >> n;

    idx = 0;
    memset(ch, 0, sizeof(ch));
    memset(passCnt, 0, sizeof(passCnt));
    memset(bit, 0, sizeof(bit));

    init();

    for (int i = 1; i <= n; ++i) {
        string s;
        cin >> s;
        insert_word(s);
        cout << sum(i) << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
