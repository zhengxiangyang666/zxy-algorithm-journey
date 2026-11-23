
void dfs(int u) {
    dfn[u] = ++cntd;
    all[cntb]++;               
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {   
            from[v] = u;
            dfs(v);
        } else if (dfn[u] < dfn[v]) { 
            cycle[cntb]++;      
            for (int i = v; i != u; i = from[i]) {
                cycle[cntb]++;  
            }
        }
    

void dfs(int u) {
    dfn[u] = ++cntd;
    ins[u] = 1;                          // 加：入栈标记
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {
            from[v] = u;
            dfs(v);
        } else if (ins[v]) {             // 改：回边 = v 还在栈上
            int len = 0;
            for (int i = u; ; i = from[i]) {   // 从 u 沿树边往上走到 v
                onc[i] = 1;              // i 在某个环上
                ++len;
                if (i == v) break;
            }
            // len 就是这个环的长度
        }
    }
    ins[u] = 0;                          // 加：出栈
}

#include <bits/stdc++.h>
using namespace std;
const int MAXN = 100005;
const int MAXM = 200005;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
int n, m;
int col[MAXN];

void addEdge(int u, int v) { to[++tot] = v; nxt[tot] = head[u]; head[u] = tot; }

bool dfs(int u) {
    col[u] = 1;
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (col[v] == 1) return true;
        if (col[v] == 0 && dfs(v)) return true;
    }
    col[u] = 2;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
    }
    bool cyc = false;
    for (int i = 1; i <= n; ++i) {
        if (col[i] == 0 && dfs(i)) {
            cyc = true;
            break;
        }
    }
    cout << (cyc ? "YES" : "NO") << '\n';
    return 0;
}//0没有放完，1在递归链上，2已经完成
