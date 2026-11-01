#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 merge_sort(vector<int>& arr, int l, int r) {
    if (l >= r) return 0;
    int mid = (l + r) >> 1;
    i64 ans = merge_sort(arr, l, mid) + merge_sort(arr, mid + 1, r);
    vector<int> tmp(r - l + 1);
    int i = l, j = mid + 1, k = 0;
    while (i <= mid && j <= r) {
        if (arr[i] <= arr[j]) {
            tmp[k++] = arr[i++];
        } else {
            tmp[k++] = arr[j++];
            ans += mid - i + 1;
        }
    }
    while (i <= mid) tmp[k++] = arr[i++];
    while (j <= r) tmp[k++] = arr[j++];
    for (int p = 0; p < (int)tmp.size(); ++p) arr[l + p] = tmp[p];
    return ans;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    if (n < 4) {
        for (int i = 0; i < n; ++i) {
            cout << a[i] << (i == n - 1 ? '\n' : ' ');
        }
        return;
    }

    vector<int> b, c;
    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) b.push_back(a[i]);
        else c.push_back(a[i]);
    }

    i64 inv_b = merge_sort(b, 0, (int)b.size() - 1);
    i64 inv_c = merge_sort(c, 0, (int)c.size() - 1);

    if ((inv_b & 1) != (inv_c & 1)) {
        if (n % 2 == 1) {
            swap(b[b.size() - 2], b[b.size() - 1]);
        } else {
            swap(c[c.size() - 2], c[c.size() - 1]);
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) cout << b[i / 2] << " ";
        else cout << c[i / 2] << " ";
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
