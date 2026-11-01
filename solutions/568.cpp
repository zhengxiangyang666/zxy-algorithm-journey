#include<bits/stdc++.h>
using namespace std;
using i64 = long long;
const int maxn = 200005;
struct Node {
    int val, id;
} w[maxn];
bool cmp(const Node& a, const Node& b) {
    return a.val > b.val;
}
void solve() {
    int n;
    cin >> n;
    vector<int> degree(n, 0);
    i64 sum = 0;
    for (int i = 0; i < n; i++) {
        cin >> w[i].val;
        w[i].id = i;
        sum += w[i].val;
    }
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        u--; v--;
        degree[u]++;
        degree[v]++;
    }
    vector<int> cnt(n);
    for (int i = 0; i < n; i++) cnt[i] = degree[i] - 1;
    vector<bool> isleaf(n, false);
    for (int i = 0; i < n; i++) {
        if (cnt[i] == 0) isleaf[i] = true;
    }
    sort(w, w + n, cmp);
    cout << sum;
    int extra = n - 2;
    int p = 0;        
    while (extra--) {
        while (p < n && isleaf[w[p].id]) p++;
        int id = w[p].id;
        sum += w[p].val;
        cnt[id]--;
        if (cnt[id] == 0) isleaf[id] = true;
        cout << ' ' << sum;
    }
    cout << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
