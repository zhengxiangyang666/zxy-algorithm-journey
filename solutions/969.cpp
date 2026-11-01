#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;

int n, ecnt;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1];
int siz[MAXN], son[MAXN], rt, all;
bool vis[MAXN];
int a[4];

void add(int u, int v) {
	to[++ecnt] = v;
	nxt[ecnt] = head[u];
	head[u] = ecnt;
}

int ask(int u, int v) {
	cout << "? " << u << " " << v << endl;
	int w;
	cin >> w;
	return w;
}

int getSiz(int u, int f) {
	int res = 1;
	for (int e = head[u], v; e; e = nxt[e]) {
		v = to[e];
		if (vis[v] || v == f) continue;
		res += getSiz(v, u);
	}
	return res;
}

void dfs(int u, int f) {
	siz[u] = 1;
	son[u] = 0;
	for (int e = head[u], v; e; e = nxt[e]) {
		v = to[e];
		if (vis[v] || v == f) continue;
		dfs(v, u);
		siz[u] += siz[v];
		son[u] = max(son[u], siz[v]);
	}
	son[u] = max(son[u], all - siz[u]);
	if (son[u] < son[rt]) rt = u;
}

void find(int u) {
	int tot = getSiz(u, 0);
	if (tot == 1) {
		cout << "! " << u << endl;
		return;
	}
	if (tot == 2) {
		for (int e = head[u], v; e; e = nxt[e]) {
			v = to[e];
			if (vis[v]) continue;
			cout << "! " << (ask(u, v) == 0 ? u : v) << endl;
			return;
		}
	}
	rt = 0;
	son[0] = 1e9;
	all = tot;
	dfs(u, 0);
	int k = 0;
	for (int e = head[rt], v; e; e = nxt[e]) {
		v = to[e];
		if (vis[v]) continue;
		siz[v] = getSiz(v, rt);
		a[++k] = v;
	}
	for (int i = 1; i <= k; ++i)
		for (int j = i + 1; j <= k; ++j)
			if (siz[a[j]] > siz[a[i]]) swap(a[i], a[j]);
	int w = ask(a[1], a[2]);
	if (w == 0) {
		vis[rt] = true;
		find(a[1]);
	} else if (w == 1) {
		vis[a[1]] = vis[a[2]] = true;
		find(rt);
	} else {
		vis[rt] = true;
		find(a[2]);
	}
}

void solve() {
	cin >> n;
	ecnt = 0;
	for (int i = 1; i <= n; ++i) {
		head[i] = 0;
		vis[i] = false;
	}
	for (int i = 1; i <= n; ++i) {
		int x, y;
		cin >> x >> y;
		if (x) {
			add(i, x);
			add(x, i);
		}
		if (y) {
			add(i, y);
			add(y, i);
		}
	}
	find(1);
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin >> T;
	while (T--) solve();
	return 0;
}
