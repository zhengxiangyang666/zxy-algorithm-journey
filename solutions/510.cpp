#include<bits/stdc++.h>
using namespace std;
int father[1005], sz[1005];
int n;
void build() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
        sz[i] = 1;
    }
}
int find(int x) {
    return father[x] == x ? x : father[x] = find(father[x]);
}
bool isSameSet(int x, int y) {
    return find(x) == find(y);
}
void unionSet(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return;
    if (sz[fx] < sz[fy]) swap(fx, fy);
    father[fy] = fx;
    sz[fx] += sz[fy];
}
void solve() {
    int d;
    cin >> n >> d;
    build();
    vector<int> x(d + 1), y(d + 1);
    for (int i = 1; i <= d; i++) cin >> x[i] >> y[i];
    int cnt = 0; 
    for (int i = 1; i <= d; i++) {
        if (isSameSet(x[i], y[i]))
            cnt++;
        else unionSet(x[i], y[i]);
        vector<int> s;
        vector<int> vis(n + 1, false);
        for (int j = 1; j <= n; j++) {
            int root = find(j);
            if (!vis[root]) {
                vis[root] = true;
                s.push_back(sz[root]);
            }
        }
        sort(s.begin(), s.end(), greater<int>());
        int sum = 0;
        for (int j = 0; j < (int)s.size() && j <= cnt; j++)
            sum += s[j];
        cout << sum - 1 << (i == d ? '\n' : ' ');
   }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
