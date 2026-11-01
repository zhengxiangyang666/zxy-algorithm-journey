#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
const int MAXM = MAXN * 4;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
i64 w1[MAXM], w2[MAXM];   
int n, m;
i64 t0, t1, t2;
void addEdge(int u, int v, i64 cost1, i64 cost2) {
    to[++tot] = v;
    w1[tot] = cost1;
    w2[tot] = cost2;
    nxt[tot] = head[u];
    head[u] = tot;
}
vector<i64> dijkstra(i64 start_time) {
    const i64 INF = 4e18;
    vector<i64> dist(n + 1, INF);
    priority_queue<pair<i64, int>, vector<pair<i64, int>>, greater<pair<i64, int>>> pq;
    dist[1] = start_time;
    pq.push({ start_time, 1 });
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        i64 cur = dist[u];
        if (cur >= t1 && cur < t2) {
            cur = t2;
            dist[u] = cur;
            pq.push({ cur, u });
            continue;
        }

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            i64 bus = w1[e];
            i64 walk = w2[e];
            if (dist[v] > cur + walk) {
                dist[v] = cur + walk;
                pq.push({ dist[v], v });
            }    
            i64 arr = INF;
            if (cur < t1) {
             
                if (cur + bus <= t1) {
                    arr = cur + bus;
                }
                else {
                    
                    arr = t2 + bus;
                }
            }
            else if (cur >= t2) {
            
                arr = cur + bus;
            }
            else {
                arr = t2 + bus;
            }

            if (arr < INF && dist[v] > arr) {
                dist[v] = arr;
                pq.push({ dist[v], v });
            }
        }
    }
    return dist;
}
bool check(i64 start_time) {
    vector<i64> dist = dijkstra(start_time);
    return dist[n] <= t0;
}
void solve() {
    cin >> n >> m;
    cin >> t0 >> t1 >> t2;
    tot = 0;
    for (int i = 1; i <= n; i++) head[i] = 0;
    for (int i = 1; i <= m; i++) {
        int u, v;
        i64 cost1, cost2;
        cin >> u >> v >> cost1 >> cost2;
        addEdge(u, v, cost1, cost2);
        addEdge(v, u, cost1, cost2);
    }
    i64 l = 0, r = t0;          
    i64 ans = -1;
    while (l <= r) {
        i64 mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        }
        else {
            r = mid - 1;
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
