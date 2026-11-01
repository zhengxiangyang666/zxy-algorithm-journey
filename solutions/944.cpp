#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using i64 = long long;

const int MAXN = 200005;
int vis[MAXN], cnt[MAXN], fir[MAXN], mk[MAXN];
int timer;

void solve() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> s(n);
        vector<int> all;
        for (int i = 0; i < n; i++) {
            int k;
            cin >> k;
            s[i].resize(k);
            for (int j = 0; j < k; j++) {
                cin >> s[i][j];
                all.push_back(s[i][j]);
            }
        }
        sort(all.begin(), all.end());
        all.erase(unique(all.begin(), all.end()), all.end());
        int V = all.size();
        for (int i = 0; i < n; i++)
            for (int j = 0; j < (int)s[i].size(); j++)
                s[i][j] = lower_bound(all.begin(), all.end(), s[i][j]) - all.begin() + 1;

        int M = 0;
        for (int i = 0; i < n; i++) M += s[i].size();
        int B = max(1, (int)sqrt((double)M));

        vector<int> big;
        for (int i = 0; i < n; i++)
            if ((int)s[i].size() > B) big.push_back(i);

        int ai = -1, aj = -1;

        for (int a : big) {
            for (int v : s[a]) mk[v] = 1;
            for (int j = 0; j < n; j++) {
                if (j == a) continue;
                int c = 0;
                for (int v : s[j]) {
                    if (!mk[v]) continue;
                    c++;
                    if (c == 2) break;
                }
                if (c == 2) { ai = a; aj = j; break; }
            }
            for (int v : s[a]) mk[v] = 0;
            if (ai != -1) break;
        }

        if (ai == -1) {
            vector<vector<int>> L(V + 1);
            for (int i = 0; i < n; i++) {
                if ((int)s[i].size() > B) continue;
                for (int v : s[i]) L[v].push_back(i);
            }
            for (int u = 1; u <= V && ai == -1; u++) {
                int sz = L[u].size();
                if (sz < 2) continue;
                timer++;
                for (int p = 0; p < sz && ai == -1; p++) {
                    int T = L[u][p];
                    for (int w : s[T]) {
                        if (w == u) continue;
                        if (vis[w] != timer) {
                            vis[w] = timer;
                            cnt[w] = 1;
                            fir[w] = T;
                        } else {
                            cnt[w]++;
                            if (cnt[w] == 2) { ai = fir[w]; aj = T; break; }
                        }
                    }
                }
            }
        }

        if (ai == -1) cout << -1 << endl;
        else {
            if (ai > aj) swap(ai, aj);
            cout << ai + 1 << ' ' << aj + 1 << endl;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
