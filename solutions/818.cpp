#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;

int son1[MAXN], son2[MAXN];
bool tag[MAXN];
bool leaveNode[MAXN];   
bool val[MAXN];       
vector<string> a;       

void dfs1(int u) {
    if (son1[u]) dfs1(son1[u]);
    if (son2[u]) dfs1(son2[u]);

    if (a[u] == "XOR") {
        val[u] = val[son1[u]] ^ val[son2[u]];
    }
    else if (a[u] == "AND") {
        val[u] = val[son1[u]] & val[son2[u]];
    }
    else if (a[u] == "OR") {
        val[u] = val[son1[u]] | val[son2[u]];
    }
    else if (a[u] == "NOT") {
        val[u] = !val[son1[u]];
    }
}

void dfs2(int u) {
    if (!tag[u]) return;   

    int s1 = son1[u], s2 = son2[u];

    if (a[u] == "AND") {
        // 按你的分支判断
        if (val[s1] == 0 && val[s2] == 1) {
            tag[s1] = true;
            tag[s2] = false;
        }
        else if (val[s1] == 1 && val[s2] == 0) {
            tag[s1] = false;
            tag[s2] = true;
        }
        else if (val[s1] == 1 && val[s2] == 1) {
            tag[s1] = true;
            tag[s2] = true;
        }
        else { // 0 0
            tag[s1] = false;
            tag[s2] = false;
        }
    }
    else if (a[u] == "OR") {
        if (val[s1] == 0 && val[s2] == 0) {
            tag[s1] = true;
            tag[s2] = true;
        }
        else if (val[s1] == 1 && val[s2] == 0) {
            tag[s1] = true;
            tag[s2] = false;
        }
        else if (val[s1] == 0 && val[s2] == 1) {
            tag[s1] = false;
            tag[s2] = true;
        }
        else { // 1 1
            tag[s1] = false;
            tag[s2] = false;
        }
    }
    else if (a[u] == "XOR") {
        tag[s1] = true;
        tag[s2] = true;
    }
    else if (a[u] == "NOT") {
        tag[s1] = true;
    }

    if (s1) dfs2(s1);
    if (s2) dfs2(s2);
}

void solve() {
    int n;
    cin >> n;
    a.resize(n + 1);
    for (int i = 1; i <= n; i++) {
        son1[i] = son2[i] = 0;
        tag[i] = false;
        leaveNode[i] = false;
        val[i] = false;
        a[i].clear();
    }

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        if (a[i] == "IN") {
            int x;
            cin >> x;
            val[i] = x;
            leaveNode[i] = true;
        }
        else if (a[i] == "NOT") {
            cin >> son1[i];
        }
        else { 
            cin >> son1[i] >> son2[i];
        }
    }
    dfs1(1);
    tag[1] = true;   
    dfs2(1);
    int root_val = val[1];
    for (int i = 1; i <= n; i++) {
        if (leaveNode[i]) {
            cout << (tag[i] ? (root_val ^ 1) : root_val) << '\n';
        }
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
