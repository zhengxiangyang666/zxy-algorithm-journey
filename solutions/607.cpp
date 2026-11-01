#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], weight[MAXN << 1], tot;
int dfn[MAXN], cntd;
int fromNode[MAXN], fromWeight[MAXN];
bool cycle[MAXN];
int arr[MAXN], val[MAXN], cnta;
i64 dist[MAXN], diameter;
i64 height[MAXN];
i64 preMax[MAXN], preDiameter[MAXN];
i64 sufMax[MAXN], sufDiameter[MAXN];
int n;

void addEdge(int u, int v, int w) {
    to[++tot] = v;
    weight[tot] = w;
    nxt[tot] = head[u];
    head[u] = tot;
}

// 递归 DFS 找环（对应 Java 的 dfs1）
void dfs1(int u) {
    dfn[u] = ++cntd;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (!dfn[v]) {
            fromNode[v] = u;
            fromWeight[v] = weight[e];
            dfs1(v);
        } else if (dfn[u] < dfn[v]) {
            // 找到环
            cycle[u] = true;
            arr[++cnta] = u;
            val[cnta] = weight[e];
            for (int i = v; i != u; i = fromNode[i]) {
                cycle[i] = true;
                arr[++cnta] = i;
                val[cnta] = fromWeight[i];
            }
        }
    }
}

void dpOnTree(int u, int fa) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        int w = weight[e];
        if (v != fa && !cycle[v]) {
            dpOnTree(v, u);
            diameter = max(diameter, dist[u] + dist[v] + w);
            dist[u] = max(dist[u], dist[v] + w);
        }
    }
}

i64 dpOnCycle() {
    i64 best = 0;
    i64 sum = 0;
    for (int i = 1; i <= cnta; ++i) {
        preMax[i] = max(preMax[i - 1], height[i] + sum);
        preDiameter[i] = max(preDiameter[i - 1], sum + height[i] + best);
        best = max(best, height[i] - sum);
        sum += val[i];
    }

    sufMax[cnta] = height[cnta] + val[cnta];
    sufDiameter[cnta] = height[cnta];
    best = height[cnta] - val[cnta];
    sum = val[cnta] + val[cnta - 1];
    for (int i = cnta - 1; i >= 1; --i) {
        sufMax[i] = max(sufMax[i + 1], height[i] + sum);
        sufDiameter[i] = max(sufDiameter[i + 1], sum + height[i] + best);
        best = max(best, height[i] - sum);
        sum += val[i - 1];
    }

    i64 ans = (1LL << 62);
    for (int i = 1; i < cnta; ++i) {
        ans = min(ans, max(preMax[i] + sufMax[i + 1], max(preDiameter[i], sufDiameter[i + 1])));
    }
    ans = min(ans, preDiameter[cnta]);
    return ans;
}

void solve() {
    cin >> n;
    for (int i = 1, u, v, w; i <= n; ++i) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }

    dfs1(1);

    i64 ans1 = 0;
    for (int i = 1; i <= cnta; ++i) {
        diameter = 0;
        dpOnTree(arr[i], 0);
        ans1 = max(ans1, diameter);
        height[i] = dist[arr[i]];
    }

    i64 ans2 = dpOnCycle();
    i64 ans = max(ans1, ans2);

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
