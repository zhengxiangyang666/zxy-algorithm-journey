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
    for (int i = 0; i < (int)tmp.size(); ++i) arr[l + i] = tmp[i];
    return ans;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; ++i) cin >> a[i];
    for (int i = 0; i < n; ++i) cin >> b[i];

    vector<int> ta = a, tb = b;
    i64 invA = merge_sort(ta, 0, n - 1);
    i64 invB = merge_sort(tb, 0, n - 1);

    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    for (int i = 0; i < n; ++i) {
        if (a[i] != b[i]) {
            cout << "NO" << endl;
            return;
        }
    }

    cout << ((invA % 2) == (invB % 2) ? "YES" : "NO") << endl;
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
