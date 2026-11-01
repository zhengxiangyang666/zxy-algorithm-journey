#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 mergeSort(vector<int>& arr, int l, int r) {
    if (l >= r) return 0;
    int mid = (l + r) >> 1;
    i64 ans = mergeSort(arr, l, mid) + mergeSort(arr, mid + 1, r);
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
    for (int idx = 0; idx < (int)tmp.size(); ++idx) arr[l + idx] = tmp[idx];
    return ans;
}

void solve() {
    int n;
    cin >> n;
    vector<pair<int, int>> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i].first >> a[i].second;
    sort(a.begin(), a.end());
    vector<int> b(n);
    for (int i = 0; i < n; ++i) b[i] = a[i].second;
    cout << mergeSort(b, 0, n - 1) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
