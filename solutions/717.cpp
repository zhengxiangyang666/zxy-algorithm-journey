#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const i64 INF = (i64)4e18;

struct Drug {
    int day, z, d;
};

int getMask(const string& s) {
    int res = 0;
    for (char c : s) {
        res = (res << 1) | (c - '0');
    }
    return res;
}

void solve() {
    int n, m;
    cin >> n >> m;

    int total = 1 << n;
    vector<i64> dist(total, INF);

    string s;
    cin >> s;
    int start = getMask(s);
    dist[start] = 0;

    vector<Drug> drugs(m);
    for (int i = 0; i < m; ++i) {
        cin >> drugs[i].day >> s;
        drugs[i].z = getMask(s);
        cin >> s;
        drugs[i].d = getMask(s);
    }

    priority_queue<pair<i64, int>, vector<pair<i64, int>>, greater<pair<i64, int>>> pq;
    pq.push({0, start});

    while (!pq.empty()) {
        i64 d = pq.top().first;
        int v = pq.top().second;
        pq.pop();

        if (d != dist[v]) continue;
        if (v == 0) break;

        for (int i = 0; i < m; ++i) {
            int u = (v & (~drugs[i].z)) | drugs[i].d;
            if (dist[u] > d + drugs[i].day) {
                dist[u] = d + drugs[i].day;
                pq.push({dist[u], u});
            }
        }
    }

    if (dist[0] >= INF) cout << -1 << endl;
    else cout << dist[0] << endl;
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
