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

