
void dfs(int u) {
    dfn[u] = ++cntd;
    all[cntb]++;               
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {   
            from[v] = u;
            dfs(v);
        } else if (dfn[u] < dfn[v]) { 
            cycle[cntb]++;      
            for (int i = v; i != u; i = from[i]) {
                cycle[cntb]++;  
            }
        }
    

void dfs(int u) {
    dfn[u] = ++cntd;
    ins[u] = 1;                          // 加：入栈标记
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {
            from[v] = u;
            dfs(v);
        } else if (ins[v]) {             // 改：回边 = v 还在栈上
            int len = 0;
            for (int i = u; ; i = from[i]) {   // 从 u 沿树边往上走到 v
                onc[i] = 1;              // i 在某个环上
                ++len;
                if (i == v) break;
            }
            // len 就是这个环的长度
        }
    }
    ins[u] = 0;                          // 加：出栈
}
