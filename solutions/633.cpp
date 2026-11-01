#include <bits/stdc++.h>
using namespace std;
离线
const int MAXN = 200002;
int arr[MAXN];
int sum[MAXN << 2];
int pos[MAXN << 2];
int lastPos[MAXN];

struct Query {
    int l, r, id;
};

bool cmp(const Query& a, const Query& b) {
    if (a.l != b.l) return a.l > b.l;
    return a.r < b.r;
}

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

void build(int l, int r, int i) {
    if (l == r) {
        pos[i] = 0;
        sum[i] = 0;
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void update(int num, int val, int l, int r, int i) {
    if (l == r) {
        pos[i] += val;
        sum[i] += val;
        return;
    }
    int mid = (l + r) >> 1;
    if (num <= mid)
        update(num, val, l, mid, i << 1);
    else
        update(num, val, mid + 1, r, i << 1 | 1);
    up(i);
}

int query(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        return sum[i];
    }
    int mid = (l + r) >> 1;
    int ans = 0;
    if (jobl <= mid) ans += query(jobl, jobr, l, mid, i << 1);
    if (jobr > mid) ans += query(jobl, jobr, mid + 1, r, i << 1 | 1);
    return ans;
}

int kth(int k, int l, int r, int i) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (sum[i << 1] >= k)
        return kth(k, l, mid, i << 1);
    else
        return kth(k - sum[i << 1], mid + 1, r, i << 1 | 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> arr[i];

    vector<Query> queries(m);
    for (int i = 0; i < m; ++i) {
        cin >> queries[i].l >> queries[i].r;
        queries[i].id = i;
    }

    sort(queries.begin(), queries.end(), cmp);

    vector<int> ans(m);
    build(1, n, 1);
    memset(lastPos, 0, sizeof(lastPos));

    int cur = n + 1;
    for (const Query& q : queries) {
        while (cur > q.l) {
            --cur;
            int c = arr[cur];
            if (lastPos[c] != 0) {
                update(lastPos[c], -1, 1, n, 1);
            }
            lastPos[c] = cur;
            update(cur, 1, 1, n, 1);
        }

        int s = query(q.l, q.r, 1, n, 1);
        int k = (s + 1) / 2;
        int before = query(1, q.l - 1, 1, n, 1);
        int position = kth(before + k, 1, n, 1);
        ans[q.id] = position;
    }

    for (int i = 0; i < m; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}

在线
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200002;
int arr[MAXN];
int sum[MAXN << 2];
int pos[MAXN << 2];
int lastPos[MAXN];

struct Query {
    int l, r, id;
};

bool cmp(const Query& a, const Query& b) {
    if (a.l != b.l) return a.l > b.l;
    return a.r < b.r;
}

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

void build(int l, int r, int i) {
    if (l == r) {
        pos[i] = 0;
        sum[i] = 0;
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void update(int num, int val, int l, int r, int i) {
    if (l == r) {
        pos[i] += val;
        sum[i] += val;
        return;
    }
    int mid = (l + r) >> 1;
    if (num <= mid)
        update(num, val, l, mid, i << 1);
    else
        update(num, val, mid + 1, r, i << 1 | 1);
    up(i);
}

int query(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        return sum[i];
    }
    int mid = (l + r) >> 1;
    int ans = 0;
    if (jobl <= mid) ans += query(jobl, jobr, l, mid, i << 1);
    if (jobr > mid) ans += query(jobl, jobr, mid + 1, r, i << 1 | 1);
    return ans;
}

int kth(int k, int l, int r, int i) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (sum[i << 1] >= k)
        return kth(k, l, mid, i << 1);
    else
        return kth(k - sum[i << 1], mid + 1, r, i << 1 | 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> arr[i];

    vector<Query> queries(m);
    for (int i = 0; i < m; ++i) {
        cin >> queries[i].l >> queries[i].r;
        queries[i].id = i;
    }

    sort(queries.begin(), queries.end(), cmp);

    vector<int> ans(m);
    build(1, n, 1);
    memset(lastPos, 0, sizeof(lastPos));

    int cur = n + 1;
    for (const Query& q : queries) {
        while (cur > q.l) {
            --cur;
            int c = arr[cur];
            if (lastPos[c] != 0) {
                update(lastPos[c], -1, 1, n, 1);
            }
            lastPos[c] = cur;
            update(cur, 1, 1, n, 1);
        }

        int s = query(q.l, q.r, 1, n, 1);
        int k = (s + 1) / 2;
        int before = query(1, q.l - 1, 1, n, 1);
        int position = kth(before + k, 1, n, 1);
        ans[q.id] = position;
    }

    for (int i = 0; i < m; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}
