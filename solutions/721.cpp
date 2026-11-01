#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
int n;
int a[MAXN], b[MAXN], ansx[MAXN], ansy[MAXN];
bool vis[MAXN];
map<int, map<int, int>> mp;
int dx[4] = { 1, 0, -1, 0 };
int dy[4] = { 0, 1, 0, -1 };
void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i] >> b[i];
        mp[a[i]][b[i]] = i;
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < 4; ++j) {
            int x = a[i] + dx[j], y = b[i] + dy[j];
            if (!mp[x][y]) {
                q.push(i);
                ansx[i] = x;
                ansy[i] = y;
                vis[i] = true;
                break;
            }
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int j = 0; j < 4; ++j) {
            int x = a[u] + dx[j], y = b[u] + dy[j];
            if (mp[x][y] && !vis[mp[x][y]]) {
                int v = mp[x][y];
                vis[v] = true;
                ansx[v] = ansx[u];
                ansy[v] = ansy[u];
                q.push(v);
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << ansx[i] << ' ' << ansy[i] << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
