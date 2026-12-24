#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 100005;
const double PI = acos(-1.0);
int n;
double L[MAXN], R[MAXN];
int id[MAXN];

bool cmp(int a, int b) { return L[a] < L[b]; }

void solve() {
    cin >> n;
    double lim = PI / 2;
    for (int i = 1; i <= n; i++) {
        int x, y, r;
        cin >> x >> y >> r;
        double t = atan2((double)y, (double)x);
        double a = asin((double)r / sqrt((double)x * x + (double)y * y));
        L[i] = max(0.0, t - a);
        R[i] = min(lim, t + a);
        id[i] = i;
    }
    sort(id + 1, id + n + 1, cmp);
    int f = id[1];
    double cl = L[f], cr = R[f], tot = 0;
    for (int k = 2; k <= n; k++) {
        int i = id[k];
        if (L[i] > cr) {
            tot += cr - cl;
            cl = L[i];
            cr = R[i];
        } else if (R[i] > cr) {
            cr = R[i];
        }
    }
    tot += cr - cl;
    double ans = 1 - tot / lim;
    cout << fixed << setprecision(3) << ans << "\n";
}

int main() { ios::sync_with_stdio(false); cin.tie(0); solve(); return 0; }
