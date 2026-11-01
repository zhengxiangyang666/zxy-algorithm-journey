#include<iostream>
#include<vector>
#include<set>
#include<algorithm>
#include<queue>
using namespace std;

struct monster {
    long long life, c;
};

bool cmp(monster a, monster b) {
    if (a.life == b.life)
        return a.c > b.c;
    return a.life < b.life;
}

void solve() {
    int n, m;
    cin >> n >> m;
    vector<long long> a(n);
    multiset<long long> st;          
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        st.insert(a[i]);
    }
   vector<monster> b(m);
    for (int i = 0; i < m; i++)
        cin >> b[i].life;
    for (int i = 0; i < m; i++)
        cin >> b[i].c;
    sort(b.begin(), b.end(), cmp);

    priority_queue<long long> pq;
    long long ans = 0;

    for (int i = 0; i < m; i++) {
        if (b[i].c == 0) {
            pq.push(b[i].life);
            continue;
        }
    
        auto it = st.lower_bound(b[i].life);
        if (it == st.end()) {          // 修正：不能用 *it == *a.end()
            pq.push(b[i].life);
            continue;
        }
        if (*it > b[i].c) {
            ++ans;
            continue;
        }
        ++ans;
        st.erase(it);
        st.insert(b[i].c);
    }

    // 修正：条件应为两个都非空
    while (!pq.empty() && !st.empty()) {
        // 修正：取最大值用 rbegin()
        if (*st.rbegin() >= pq.top()) {
            st.erase(--st.end());
            pq.pop();
            ++ans;
        } else {
            pq.pop();
        }
    }
    cout << ans << "\n";
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
