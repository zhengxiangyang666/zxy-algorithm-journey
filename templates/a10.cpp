  vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<int> tail(n);
    int len = 0;  
    for (int x : a) {
        int lo = 0, hi = len - 1;
        int ans = len;  ）
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (tail[mid] >= x) {
                ans = mid;   
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        if (ans == len) {
            tail[len++] = x;
        } else {
            tail[ans] = x;
        }
    }
    cout << len << endl;

