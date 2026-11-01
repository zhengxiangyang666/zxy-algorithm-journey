	void tarjan1(int u, boolean root) {
		dfn[u] = low[u] = ++cntd;
		int son = 0;
		for (int e = head[u]; e > 0; e = nxt[e]) {
			int v = to[e];
			if (dfn[v] == 0) {
				son++;
				tarjan1(v, false);
				low[u] = Math.min(low[u], low[v]);
				if (low[v] >= dfn[u]) {
					if (!root || son >= 2) {
						cutVertex[u] = true;
					}
				}
			} else {
				low[u] = Math.min(low[u], dfn[v]);
			}
		}
	}

void tarjan1(int u) {
		dfn[u] = low[u] = ++cntd;
		sta[++top] = u;
		for (int e = head[u]; e > 0; e = nxt[e]) {
			int v = to[e];
			if (dfn[v] == 0) {
				tarjan1(v);
				low[u] = Math.min(low[u], low[v]);
				if (low[v] >= dfn[u]) {
					vbccCnt++;
					vbccSiz[vbccCnt] = 1;
					vbccArr[++idx] = u;
					vbccl[vbccCnt] = idx;
					int pop;
					do {
						pop = sta[top--];
						vbccSiz[vbccCnt]++;
						vbccArr[++idx] = pop;
					} while (pop != v);
					vbccr[vbccCnt] = idx;
				}
			} else {
				low[u] = Math.min(low[u], dfn[v]);
			}
		}
	}
