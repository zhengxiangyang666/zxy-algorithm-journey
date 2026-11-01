#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int INF = 1e9;

int n, m;
vector<pair<int, int>> raw;
vector<int> tp, tc, d;
vector<int> px, cy;
vector<vector<int>> st;
int log2(int x) {
    int res = -1;
    while (x) {
        x >>= 1;
        ++res;
    }
    return res;

void compress() {
    sort(raw.begin(), raw.end());
    int min_c = INF;
    for (auto& p : raw) {
        if (p.second < min_c) {
            px.push_back(p.first);
            cy.push_back(p.second);
            min_c = p.second;
        }
    }
}
void build_st() {
    int N = px.size();
    int K = log2(N) + 1;
    st.assign(K, vector<int>(N));
    for (int i = 0; i < N; ++i) st[0][i] = px[i] + cy[i];
    for (int k = 1; k < K; ++k) {
        int len = 1 << k;
        int half = len >> 1;
        for (int i = 0; i + len <= N; ++i) {
            st[k][i] = min(st[k - 1][i], st[k - 1][i + half]);
        }
    }
}

int rmq(int l, int r) {
    if (l > r) return INF;
    int len = r - l + 1;
    int k = log2(len);
    return min(st[k][l], st[k][r - (1 << k) + 1]);
}

int calc(int idx, int j) {
    int p = px[idx], c = cy[idx];
    int tpj = tp[j], tcj = tc[j], dj = d[j];
    int ip = (p < tpj) ? 0 : min(p, tpj + dj);
    int ic = (c < tcj) ? 0 : min(c, tcj + dj);
    return ip + ic;
}

void solve() {
    cin >> n;
    raw.resize(n);
    for (int i = 0; i < n; ++i) cin >> raw[i].first >> raw[i].second;

    cin >> m;
    tp.resize(m); tc.resize(m); d.resize(m);
    for (int i = 0; i < m; ++i) cin >> tp[i];
    for (int i = 0; i < m; ++i) cin >> tc[i];
    for (int i = 0; i < m; ++i) cin >> d[i];

    compress();
    build_st();

    for (int j = 0; j < m; ++j) {
        int ans = INF;

        int tpj = tp[j], tcj = tc[j], dj = d[j];

        int lm = lower_bound(px.begin(), px.end(), tpj) - px.begin() - 1;
        if (lm >= 0) ans = min(ans, calc(lm, j));
        if (lm + 1 < (int)px.size()) ans = min(ans, calc(lm + 1, j));

        int rm = upper_bound(cy.begin(), cy.end(), tcj, greater<int>()) - cy.begin() - 1;
        if (rm >= 0) ans = min(ans, calc(rm, j));
        if (rm + 1 < (int)cy.size()) ans = min(ans, calc(rm + 1, j));

        int Lp = lower_bound(px.begin(), px.end(), tpj) - px.begin();
        int Rp = upper_bound(px.begin(), px.end(), tpj + dj) - px.begin() - 1;

        int Lc = lower_bound(cy.begin(), cy.end(), tcj + dj, greater<int>()) - cy.begin();
        int Rc = upper_bound(cy.begin(), cy.end(), tcj, greater<int>()) - cy.begin() - 1;

        int L = max(Lp, Lc);
        int R = min(Rp, Rc);
        if (L <= R) ans = min(ans, rmq(L, R));

        cout << ans << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
