vector<int> dist;
vector<vector<int>> g;
普通bfs权值相同
void bfs(int s) {
    fill(dist.begin(), dist.end(), -1);
    queue<int> q;
    dist[s] = 0;
    q.push(s);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
}

void multi_bfs(vector<int>& src) {
    fill(dist.begin(), dist.end(), -1);
    queue<int> q;
    for (int s : src) {
        dist[s] = 0;
        q.push(s);
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int v : g[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
}多源bfs

01bfsvector<vector<pair<int,int>>> g01;
vector<int> dist01;
const int INF = 1e9;

void zero_one_bfs(int s) {
    fill(dist01.begin(), dist01.end(), INF);
    deque<int> q;
    dist01[s] = 0;
    q.push_front(s);
    while (!q.empty()) {
        int u = q.front(); q.pop_front();
        for (auto [v, w] : g01[u]) {
            if (dist01[v] > dist01[u] + w) {
                dist01[v] = dist01[u] + w;
                if (w == 0) q.push_front(v);
                else q.push_back(v);
            }
        }
    }
}
