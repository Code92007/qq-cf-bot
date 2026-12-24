# I · 不可见的边（Invisible Edges）

本版 C++17 已编译通过。

## 题意

这是一道多次运行题。时间限制：1 秒。

VegiCat 和 VegiDog 在一片有 $n$ 个顶点、$m$ 条边的森林上进行游戏，顶点编号为 $1$ 到 $n$。森林是没有环的无向图，不一定连通。

在第一阶段，VegiCat 为每个顶点 $u$ 分配一个整数 $a_u$（$1\le a_u\le 2n$）。这些值可以重复。

VegiCat 完成赋值后，所有顶点会被重新编号。设 $p_1,p_2,\ldots,p_n$ 是 $1,2,\ldots,n$ 的一个排列，其中从 $1$ 到 $n$ 的每个整数恰好出现一次。对于每个 $u$，原来编号为 $u$ 的顶点现在的编号为 $p_u$。每条边 $(u,v)$ 变为 $(p_u,p_v)$。每个顶点保留其被分配的值。设重新编号后顶点 $i$ 上的值为 $b_i$，则 $b_{p_u}=a_u$。

在第二阶段，VegiDog 只会获得 $n$ 和 $b_1,b_2,\ldots,b_n$，不会获得原始森林或排列 $p$。他必须使用新的顶点编号还原所有边。

请为双方设计策略，使其对每一片合法的森林以及每一个排列 $p$ 都有效。

**时间限制：**1 秒。

你的程序将运行两次：第一次扮演 VegiCat，第二次扮演 VegiDog。两次运行中，测试用例的出现顺序相同。

### 第一次运行

第一行包含字符串 `cat`，表示你扮演 VegiCat。

第二行包含一个整数 $T$（$1\le T\le 10^4$），表示测试用例的数量。接下来是各个测试用例的描述。

每个测试用例的第一行包含两个整数 $n$ 和 $m$（$1\le n\le 2\cdot 10^5$，$0\le m<n$），表示顶点数和边数。

接下来的 $m$ 行，每行包含两个整数 $u$ 和 $v$（$1\le u,v\le n$，$u\ne v$），表示顶点 $u$ 与 $v$ 之间的一条无向边。

保证图中没有环或重边。

保证所有测试用例的 $n$ 之和不超过 $2\cdot 10^5$。

### 第二次运行

第一行包含字符串 `dog`，表示你扮演 VegiDog。

第二行包含一个整数 $T$（$1\le T\le 10^4$），表示测试用例的数量。接下来是各个测试用例的描述。

每个测试用例的第一行包含一个整数 $n$（$1\le n\le 2\cdot 10^5$），表示顶点数。

第二行包含 $n$ 个整数 $b_1,b_2,\ldots,b_n$（$1\le b_i\le 2n$），表示按新顶点编号顺序排列的赋值。

保证所有测试用例的 $n$ 之和不超过 $2\cdot 10^5$。

### 第一次运行

对于每个测试用例，在一行中输出 $n$ 个整数 $a_1,a_2,\ldots,a_n$（$1\le a_i\le 2n$）。整数 $a_i$ 表示分配给顶点 $i$ 的值。

### 第二次运行

对于每个测试用例，第一行输出一个整数 $m$，表示边数。接下来的 $m$ 行，每行必须包含两个整数 $u$ 和 $v$（$1\le u,v\le n$，$u\ne v$），表示一条使用新顶点编号的边。

每条边恰好输出一次，顺序任意。每条边的两个端点可以以任意顺序输出。若 $m=0$，则只输出 `0`。

## 题解

**用一次进入时刻编码一个点**

对森林的每一棵树做 DFS。进入一个点时让计时器加一，退出一个点时也加一，总共得到 $2n$ 个时刻。给点 $u$ 的标签就是进入它的时刻，范围恰好满足 $[1,2n]$，而且标签互不相同。

把进入看成左括号、退出看成右括号，完整事件序列就是森林的括号表示。解码者虽然只拿到了重编号后的点标签，却可以知道哪些时刻是进入：它们恰好出现在输入标签中；其余时刻都是退出。

建立数组 `at[t]`，表示标签为 $t$ 的点在新编号下的编号。按 $t=1,\ldots,2n$ 扫描：

- 如果是进入事件，栈顶就是该点的父亲；栈非空时输出这条边，再把当前点入栈。
- 如果是退出事件，弹出栈顶。

栈为空时出现的进入事件就是一棵新树的根，因此孤立点、多棵树也能自然处理。

**正确性与复杂度**

按事件顺序归纳，解码栈始终等于编码 DFS 的递归栈，只是栈中存的是重编号后的点。每个非根点进入时，恰好恢复它与父亲的边；根不连边。因此恢复的边集合与重编号后的森林完全一致。

两次运行均为 $O(n+m)$ 时间、$O(n+m)$ 空间。编码使用显式栈，避免长链递归爆栈。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

int main() {
    string role;
    int T;
    read(role),scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        if(role=="cat") {
            int m;
            scanf("%d",&m);
            vector<vector<int>>g(n);
            while(m--) {
                int u,v;
                scanf("%d%d",&u,&v);
                --u;
                --v;
                g[u].push_back(v);
                g[v].push_back(u);
            }
            vector<int>label(n),ptr(n);
            int timer=0;
            for(int root=0;root<n;++root) {
                if(!label[root]) {
                    vector<int>st{root};
                    label[root]=++timer;
                    while(!st.empty()) {
                        int u=st.back();
                        if(ptr[u]==(int)g[u].size()) {
                            ++timer;
                            st.pop_back();
                            continue;
                        }
                        int v=g[u][ptr[u]++];
                        if(label[v]) {
                            continue;
                        }
                        label[v]=++timer;
                        st.push_back(v);
                    }
                }
            }
            for(int i=0;i<n;++i) {
                printf("%d%c",label[i],(i+1==n?'\n':' '));
            }
        }
        else {
            vector<int>at(2*n+1,-1),st;
            for(int i=0;i<n;++i) {
                int b;
                scanf("%d",&b);
                at[b]=i;
            }
            vector<pair<int,int>>edges;
            for(int pos=1;pos<=2*n;++pos) {
                int u=at[pos];
                if(u<0) {
                    st.pop_back();
                }
                else {
                    if(!st.empty()) {
                        edges.push_back({st.back(),u});
                    }
                    st.push_back(u);
                }
            }
            printf("%d\n",(int)(edges.size()));
            for(auto [u,v]:edges) {
                printf("%d %d\n",u+1,v+1);
            }
        }
    }
}
```
