#include <bits/stdc++.h>
using namespace std;

const int K = 676;
const int MAXN = 51000;
const int MAXE = 200010;
const int INF = 1e9;

int head[MAXN], to[MAXE], nxt[MAXE], w[MAXE], tot;
int dist[K][MAXN];

void add(int u, int v, int c) {
    to[++tot] = v;
    w[tot] = c;
    nxt[tot] = head[u];
    head[u] = tot;
}

void solve() {
    string s;
    cin >> s;
    int n = s.size(), N = n - 1, M = N + K;

    fill(head, head + M, -1);
    tot = 0;

    for (int i = 0; i + 1 < N; i++) {
        add(i, i + 1, 1);
        add(i + 1, i, 1);
    }
    for (int i = 0; i < N; i++) {
        int c = (s[i] - 'a') * 26 + (s[i + 1] - 'a');
        add(i, N + c, 0);
        add(N + c, i, 1);
    }

    for (int c = 0; c < K; c++) {
        int *d = dist[c];
        fill(d, d + M, INF);
        queue<int> q;
        d[N + c] = 0;
        q.push(N + c);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int e = head[u]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (d[v] > d[u] + w[e]) {
                    d[v] = d[u] + w[e];
                    q.push(v);
                }
            }
        }
    }

    int m;
    cin >> m;
    while (m--) {
        int f, t;
        cin >> f >> t;
        --f;
        --t;
        int ans = abs(f - t);
        for (int c = 0; c < K; c++)
            ans = min(ans, dist[c][f] + dist[c][t] - 1);
        cout << ans << '\n';
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}
