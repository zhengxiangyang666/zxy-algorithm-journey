#include<iostream>
#include<vector>
using namespace std;
int ask(int key, int l, int r) {
	cout << key << ' ' << l << ' ' << r << endl;
	int x;
	cin >> x;
	return x;
}
void solve() {
	int n;
	cin >> n;
	int cnt=ask(2, 1, n);
	int times = cnt - n * (n + 1) / 2;
	int l = 1, r = n;
	int ans = -1;
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (ask(1, 1, mid) - ask(2, 1, mid)) {
			ans = mid;
			r = mid - 1;
		}
		else {
			l = mid + 1;
		}
	}
	cout << '!' << ' ' << ans << ' '<<ans + times-1<< endl;
}
int main() {
	int t;
	cin >> t;
	while (t--) {
		solve();
	}
}
