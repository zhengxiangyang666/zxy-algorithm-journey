#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXNODE = 1000005;
const int MAXM = 1000005;
const int MAXN = 500005;

int n;
i64 ans;
string s;
int ch[MAXNODE][26];
int cnt[MAXNODE];
int f[MAXN];
int idx;
vector<int> vec[MAXM];

void insert(const string& s) {
    int p = 0;
    for (char c : s) {
        int x = c - 'a';
        if (!ch[p][x]) ch[p][x] = ++idx;
        p = ch[p][x];
        ++cnt[p];
        for (int v : vec[cnt[p]]) {
            ans ^= f[v];
            f[v] += v;
            ans ^= f[v];
        }
    }
}

void clear() {
    for (int i = 0; i <= idx; ++i) {
        cnt[i] = 0;
        for (int j = 0; j < 26; ++j) {
            ch[i][j] = 0;
        }
    }
    idx = 0;
}

void solve() {
    cin >> n;
    ans = 0;
    for (int i = 1; i <= n; ++i) f[i] = 0;

    for (int i = 1; i <= n; ++i) {
        cin >> s;
        insert(s);
        cout << ans << ' ';
    }
    cout << endl;
    clear();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 1; i <= 1000000; ++i) {
        for (int j = i; j <= 1000000; j += i) {
            vec[j].push_back(i);
        }
    }

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
