#include <iostream>
using namespace std;

const int MAXN = 200005;

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], cnt;

void add_edge(int u, int v) {
    to[++cnt] = v;
    nxt[cnt] = head[u];
    head[u] = cnt;
}

bool dfs(int u, int pre) {
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == pre) continue;
        if (!dfs(v, u)) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, t;
    cin >> n >> t;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        add_edge(u, v);
        add_edge(v, u);
    }

    int start;
    cin >> start;

    if (dfs(start, 0)) cout << "Ron\n";
    else cout << "Hermione\n";

    return 0;
}
