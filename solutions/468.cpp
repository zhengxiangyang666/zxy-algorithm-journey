#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n), b(n);
        for (int &x : a) cin >> x;
        for (int &x : b) cin >> x;
        vector<int> sorta = a;
        sort(sorta.begin(), sorta.end());
        bool ok = true;
        for (int i = 0; i < n; i++) {
            if (sorta[i] > b[i]) { ok = false; break; }
        }
        if (!ok) {
            cout << -1 << '\n';
            continue;
        }
        vector<int> L(n);
        for (int i = 0; i < n; i++) {
            L[i] = lower_bound(b.begin(), b.end(), a[i]) - b.begin();
        }
        vector<bool> used(n, false);
        vector<int> perm(n);
        for (int p = 0; p < n; p++) {
            int best = -1;
            for (int i = 0; i < n; i++) {
                if (!used[i] && L[i] <= p) {
                    if (best == -1 || i < best) best = i;
                }
            }
            used[best] = true;
            perm[p] = best;
        }
        i64 ans = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (perm[i] > perm[j]) ans++;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n), b(n);
        for (int& x : a) cin >> x;
        for (int& x : b) cin >> x;

        vector<int> sorta = a;
        sort(sorta.begin(), sorta.end());
        bool ok = true;
        for (int i = 0; i < n; i++) {
            if (sorta[i] > b[i]) { ok = false; break; }
        }
        if (!ok) {
            cout << -1 << '\n';
            continue;
        }

        vector<vector<int>> bucket(n);
        for (int i = 0; i < n; i++) {
            int L = lower_bound(b.begin(), b.end(), a[i]) - b.begin();
            bucket[L].push_back(i);
        }

        vector<bool> used(n, false);
        vector<int> cand;      // 所有已释放但未分配的元素
        vector<int> perm(n);

        for (int p = 0; p < n; p++) {
            // 将 L == p 的元素加入候选池
            for (int idx : bucket[p]) cand.push_back(idx);

            // 在候选池中选最小未使用的下标
            int best = -1;
            for (int idx : cand) {
                if (!used[idx]) {
                    if (best == -1 || idx < best) best = idx;
                }
            }
            used[best] = true;
            perm[p] = best;
        }

        i64 ans = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (perm[i] > perm[j]) ans++;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
