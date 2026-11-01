#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
int tag[MAXN], fa[MAXN];
int tagcnt;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void solve() {
    int n, m, s;
    cin >> n >> m >> s;

    tot = 0;
    tagcnt = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        tag[i] = 0;
        fa[i] = 0;
    }

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
    }

    queue<int> q;
    for (int e = head[s]; e; e = nxt[e]) {
        int v = to[e];
        if (v == s) continue;
        if (tag[v] == 0) {
            tag[v] = ++tagcnt;
            fa[v] = s;
            q.push(v);
        }
    }

    bool flag = false;
    vector<int> path1, path2;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        int curTag = tag[u];

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == s) continue;

            if (tag[v] == 0) {
                tag[v] = curTag;
                fa[v] = u;
                q.push(v);
            } else if (tag[v] != curTag) {
                flag = true;

                path1.clear();
                path1.push_back(v);
                int cur = u;
                while (cur != s) {
                    path1.push_back(cur);
                    cur = fa[cur];
                }
                path1.push_back(s);

                path2.clear();
                cur = v;
                while (cur != s) {
                    path2.push_back(cur);
                    cur = fa[cur];
                }
                path2.push_back(s);

                break;
            }
        }
        if (flag) break;
    }

    if (!flag) {
        cout << "Impossible" << endl;
        return;
    }

    cout << "Possible" << endl;
    cout << path1.size() << endl;
    for (int i = (int)path1.size() - 1; i >= 0; --i) {
        cout << path1[i] << (i ? ' ' : '\n');
    }
    cout << path2.size() << endl;
    for (int i = (int)path2.size() - 1; i >= 0; --i) {
        cout << path2[i] << (i ? ' ' : '\n');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
