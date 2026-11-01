#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
线段树实现
struct node {
    ll l, r, xor0, xor1, tag;
} t[400005];

ll T, n, v[100005], m, op, a, b;
char s[100005];

// 向上汇总
void up(ll p) {
    t[p].xor0 = t[p<<1].xor0 ^ t[p<<1|1].xor0;
    t[p].xor1 = t[p<<1].xor1 ^ t[p<<1|1].xor1;
}

// 应用懒标记（区间翻转）到当前节点
void lazy(ll p) {
    swap(t[p].xor0, t[p].xor1);
    t[p].tag ^= 1;
}

// 下传懒标记
void down(ll p, ll ln, ll rn) {
    if (t[p].tag) {
        lazy(p<<1, ln);
        lazy(p<<1|1, rn);
        t[p].tag = 0;
    }
}

// 建树
void build(ll p, ll l, ll r) {
    t[p].l = l;
    t[p].r = r;
    t[p].tag = 0;
    if (l == r) {
        if (s[l] == '0') {
            t[p].xor0 = v[l];
            t[p].xor1 = 0;
        } else {
            t[p].xor0 = 0;
            t[p].xor1 = v[l];
        }
        return;
    }
    ll mid = (l + r) >> 1;
    build(p<<1, l, mid);
    build(p<<1|1, mid+1, r);
    up(p);
}

// 区间翻转
void update(ll p, ll l, ll r) {
    if (l <= t[p].l && t[p].r <= r) {
        lazy(p, t[p].r - t[p].l + 1);
        return;
    }
    ll mid = (t[p].l + t[p].r) >> 1;
    down(p, mid - t[p].l + 1, t[p].r - mid);
    if (l <= mid) update(p<<1, l, r);
    if (r > mid) update(p<<1|1, l, r);
    up(p);
}

// 区间查询：k = 0 查询 xor0，k = 1 查询 xor1
ll query(ll p, ll l, ll r, ll k) {
    if (l <= t[p].l && t[p].r <= r) {
        return (k == 0) ? t[p].xor0 : t[p].xor1;
    }
    ll mid = (t[p].l + t[p].r) >> 1;
    down(p, mid - t[p].l + 1, t[p].r - mid);
    ll ans = 0;
    if (l <= mid) ans = query(p<<1, l, r, k);
    if (r > mid) ans ^= query(p<<1|1, l, r, k);
    return ans;
}

int main() {
    scanf("%lld", &T);
    while (T--) {
        scanf("%lld", &n);
        for (int i = 1; i <= n; ++i) scanf("%lld", &v[i]);
        scanf("%s%lld", s+1, &m);
        build(1, 1, n);
        while (m--) {
            scanf("%lld%lld", &op, &a);
            if (op == 1) {
                scanf("%lld", &b);
                update(1, a, b);
            } else {
                printf("%lld ", query(1, 1, n, a));
            }
        }
        puts("");
    }
    return 0;
}

#include<bits/stdc++.h>
using namespace std;
int t,n,q,op,l,r,x,a[100005];
int ans,sum[100005];
char s[100005];
int main()
{
    scanf("%d",&t);
    while(t--)
    {
        scanf("%d",&n);
        for(int i = 1;i <= n;i++)
            scanf("%d",&a[i]);
        scanf("\n%s",s + 1);       // 读入字符串，跳过换行
        ans = 0;
        for(int i = 1;i <= n; i++) {
            sum[i] = sum[i - 1] ^ a[i];   // 构建前缀异或
            if(s[i] == '1') ans ^= a[i];  // 初始 ans = 所有 s[i]=1 的异或
        }
        scanf("%d",&q);
        while(q--)
        {
            scanf("%d",&op);
            if(op == 2)
            {
                scanf("%d",&x);
                if(x == 1) printf("%d ",ans);
                else printf("%d ",sum[n] ^ ans);  // 利用互补关系
            }
            else   // op == 1
            {
                scanf("%d %d",&l,&r);
                ans ^= sum[r] ^ sum[l-1];        // 区间翻转对 ans 的影响
            }
        }
        puts("");
    }
    return 0;
}
