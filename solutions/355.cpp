#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;
int father[MAXN], sz[MAXN];
int n;

void build() {
    for (int i = 0; i <= n; i++) {
        father[i] = i;
        sz[i] = 1;
    }
}

int find(int x) {
    if (father[x] != x) father[x] = find(father[x]);
    return father[x];
}

void unionSet(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return;
    if (sz[fx] >= sz[fy]) {
        sz[fx] += sz[fy];
        father[fy] = fx;
    } else {
        sz[fy] += sz[fx];
        father[fx] = fy;
    }
}

int getId(int x, int y, int m) {
    return (x - 1) * m + y;
}

void solve() {
    int rows, cols;
    cin >> rows >> cols;
    n = rows * cols;
    build();

    vector<string> grid(rows + 2);
    for (int i = 1; i <= rows; i++) {
        cin >> grid[i];
        grid[i] = " " + grid[i];
    }

    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= cols; j++) {
            int idx = getId(i, j, cols);
            if (grid[i][j] != '#') {
                father[idx] = 0;
                sz[idx] = 0;
            }
        }
    }
    sz[0] = 0;

    for (int i = 1; i <= rows; i++) {
        for (int j = 1; j <= cols; j++) {
            if (grid[i][j] != '#') continue;
            int idx = getId(i, j, cols);
            if (i < rows && grid[i + 1][j] == '#')
                unionSet(idx, getId(i + 1, j, cols));
            if (j < cols && grid[i][j + 1] == '#')
                unionSet(idx, getId(i, j + 1, cols));
        }
    }

    int ans = 0;
    set<int> st;

    for (int i = 1; i <= rows; i++) {
        int cnt = 0;
        st.clear();
        for (int j = 1; j <= cols; j++) {
            int idx = getId(i, j, cols);
            if (grid[i][j] == '#') {
                cnt++;
                st.insert(find(idx));
            }
            if (i > 1 && grid[i - 1][j] == '#')
                st.insert(find(getId(i - 1, j, cols)));
            if (i < rows && grid[i + 1][j] == '#')
                st.insert(find(getId(i + 1, j, cols)));
        }
        int sum = cols - cnt;
        for (int x : st) {
            if (x) sum += sz[x];
        }
        ans = max(ans, sum);
    }

    for (int j = 1; j <= cols; j++) {
        int cnt = 0;
        st.clear();
        for (int i = 1; i <= rows; i++) {
            int idx = getId(i, j, cols);
            if (grid[i][j] == '#') {
                cnt++;
                st.insert(find(idx));
            }
            if (j > 1 && grid[i][j - 1] == '#')
                st.insert(find(getId(i, j - 1, cols)));
            if (j < cols && grid[i][j + 1] == '#')
                st.insert(find(getId(i, j + 1, cols)));
        }
        int sum = rows - cnt;
        for (int x : st) {
            if (x) sum += sz[x];
        }
        ans = max(ans, sum);
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
