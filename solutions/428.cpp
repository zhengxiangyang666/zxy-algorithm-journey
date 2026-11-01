#include<bits/stdc++.h>
using namespace std;
pair<int, int> a[200005];
int b[200005], ans[200005];
int main() {
	int t; scanf("%d", &t);
	while (t--) {
		int n, x;
		scanf("%d %d", &n, &x);
		for (int i = 1; i <= n; i++)scanf("%d", &a[i].first), a[i].second = i;
		for (int i = 1; i <= n; i++)scanf("%d", b + i);
		sort(a + 1, a + n + 1), sort(b + 1, b + n + 1);
		int id1 = n - x + 1, id2 = 1;
		bool ok = true;
		for (int i = 1; i <= x; i++) {//枚举a的前x大与b的前x小
			if (a[id1].first <= b[id2]) { ok = false; break; }
			//a的第id1个数配对b的第id2个数
			ans[a[id1].second] = b[id2], id1++, id2++;
		}
		id1 = 1;//a重新从1开始
		for (int i = 1; i <= n - x; i++) {//枚举a的前n-x小与b的前n-x大
			if (a[id1].first > b[id2]) { ok = false; break; }
			ans[a[id1].second] = b[id2], id1++, id2++;
		}
		if (ok) {
			puts("yes");
			for (int i = 1; i <= n; i++)printf("%d ", ans[i]);
			puts("");
		}
		else puts("no");
	}
	return 0;
}

