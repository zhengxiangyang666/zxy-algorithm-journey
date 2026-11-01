const int MAXN = 100005;   
int father[MAXN];
long long dist[MAXN];
int n, m, q;
void prepare() {
    for (int i = 0; i <= n; i++) {
        father[i] = i;
        dist[i] = 0;
    }
}
int find(int i) {
    if (i != father[i]) {
        int tmp = father[i];
        father[i] = find(tmp);
        dist[i] += dist[tmp];
    }
    return father[i];
}
void unionSet(int l, int r, long long v) {
    int lf = find(l), rf = find(r);
    if (lf != rf) {
        father[lf] = rf;
        dist[lf] = v + dist[r] - dist[l];
    }
}
long long query(int l, int r) {
    if (find(l) != find(r)) {
        return LLONG_MAX;   
    }
    return dist[l] - dist[r];
}
