#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> b(n);
    for (int &x : b) cin >> x;
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    if (b[0] != 0) {
        cout << 1 << '\n';
        return 0;
    }
    int m = b.size();
    bool cont = true;
    for (int i = 0; i < m; i++) {
        if (b[i] != i) { cont = false; break; }
    }
    if (cont) cout << n + 1 << '\n';
    else {
        int mex = m; // 实际上第一个缺失的位置就是m，因为前面连续
        cout << mex + 1 << '\n'; // 因为前面连续到m-1，缺失m，所以mex=m
    }
    return 0;
}
