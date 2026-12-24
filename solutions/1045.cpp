#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> dep, range;
void solve1() {
    cin >> n;
    dep.assign(n + 2, 0);
    range.assign(n + 2, 0);
    dep[1] = 1;
    for (int i = 1; i < n; i++) {
        int p;
        cin >> p;
        dep[i + 1] = dep[p] + 1;
        range[p] = max(range[p], i + 1);
    }
    int scmx = 0, cnt = 0;
    for (int i = 2; i <= n; i++) {
        if (dep[i] == 2) {
            scmx = i;
            cnt++;
        }
    }
    cout << cnt << "\n";
    if (scmx < n) cout << scmx << " ";
    for (int i = 2; i <= scmx; i++) {
        if (range[i] == 0) cout << i - 1 << " ";
        else if (range[i] == n) continue;
        else cout << range[i] << " ";
    }
    cout << "\n";
}
void solve2() {
    int m;
    cin >> n >> m;
    vector<int> p(m);
    for (int i = 0; i < m; i++) cin >> p[i];
    sort(p.begin(), p.end());
    if (m == n - 1) {
        for (int i = 2; i <= n; i++) cout << 1 << " ";
        cout << "\n";
        return;
    }
    int siz = m + 1;
    vector<int> par(n + 1, 1);
    vector<char> emp(siz + 2, 0);
    vector<int> r;
    for (int i = 0; i < m; i++) {
        if (p[i] < siz) emp[p[i] + 1] = 1;
        else if (p[i] > siz) r.push_back(p[i]);
    }
    r.push_back(n);
    int ptr = 0, lst = siz;
    for (int i = 2; i <= siz; i++) {
        if (emp[i]) continue;
        while (lst < r[ptr]) par[++lst] = i;
        ptr++;
    }
    for (int i = 2; i <= n; i++) cout << par[i] << " ";
    cout << "\n";
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int t;
    cin >> s >> t;
    while (t--) {
        if (s == "first") solve1();
        else solve2();
    }
    return 0;
}
