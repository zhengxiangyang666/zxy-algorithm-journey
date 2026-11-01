#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;
char text[MAXN], pat[MAXN];   // 文本串和模式串（1-indexed）
int nxt[MAXN];                // next数组，下标从1开始
int n, m;                     // n为文本长度，m为模式长度

// 构建模式串的next数组（1-indexed）
void getNext() {
    nxt[1] = 0;
    for (int i = 2, j = 0; i <= m; ++i) {
        while (j > 0 && pat[i] != pat[j + 1]) j = nxt[j];
        if (pat[i] == pat[j + 1]) ++j;
        nxt[i] = j;
    }
}

// 在文本串中查找模式串第一次出现的位置，若不存在返回-1
int kmpSearch() {
    getNext();
    for (int i = 1, j = 0; i <= n; ++i) {
        while (j > 0 && text[i] != pat[j + 1]) j = nxt[j];
        if (text[i] == pat[j + 1]) ++j;
        if (j == m) {
            return i - m + 1;   // 返回起始下标（1-indexed）
        }
    }
    return -1;
}
