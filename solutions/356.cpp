const int N = 3e5;
int n;
long long a[N], g[N], l[N];
 
void solve() {
  cin >> n;
  for (int i = 1; i <= n; ++i) cin >> a[i];
  for (int i = 1; i <= n; ++i) {
    long long u = g[i - 1] + a[i];
    long long v = l[i - 1] + a[i];
    g[i] = max(abs(u), abs(v));
    l[i] = min(u, v);
  }
  cout << g[n] << '\n';
}

