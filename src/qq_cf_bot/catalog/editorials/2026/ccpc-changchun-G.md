# G · 异或王国

本版 C++17 已编译通过，通过 300 组样例或独立检查器校验。

## 题意

给定两个等长的二进制串和一组允许翻转的区间。对每个区间分别判断禁用它以后，能否用其他区间翻转将第一个串变为第二个串。

## 题解

**两次转换：从字符串到图**

先令 c[i]=A[i] xor B[i]，c[i]=1 表示这个位置最终需要反转奇数次。由于同一个区间反转两次会抵消，每个区间实际上只需要考虑用或不用。

使用原题 1 下标，并补 `c[0]=c[n+1]=0`。定义 n+1 个差分位：

`d[i]=c[i] xor c[i+1]，i=0..n`。

反转 `[l,r]` 时，区间内部相邻两个 c 同时反转，异或值不变。只有边界 d[l−1] 与 d[r] 各反转一次。于是把差分下标 `0..n` 当成图的顶点，把区间 `[l,r]` 当成无向边 `(l−1,r)`。选一条边，等价于翻转两个端点。

**不删边时，什么条件足够**

必要条件：每个连通分量中 d 的异或和为 0，即 1 的个数是偶数。因为一次操作只翻转同一分量里的两个点，无法改变这个奇偶性。

充分性也能直接构造：把分量内的 1 两两配对。对于每对点，沿它们之间的一条路径把所有边操作一次。路径中间的点被翻转两次而抵消，只有两端各翻转一次。所以可以把这一对 1 清零，反复做就能清掉全部 1。

若原图已经有某个分量奇偶性不满足，禁用任何边都无法增加能力，所有答案直接为 0。

**禁用一条边之后**

现在假设原图每个分量都满足条件。

- 删非桥：连通分量没变化，因此仍然可行。
- 删桥：它所在的分量分成两半。原来的异或和为 0，两半的异或和必然相等；检查其中一半为 0 就够了。

用 DFS 求桥时，同时维护 `sub[v]`，表示 v 的 DFS 子树中 d 的异或和。若 DFS 树边 `(u,v)` 满足 `low[v] > tin[u]`，它就是桥；删掉它后，v 的整个子树恰好是一边。因此该边的答案是 `sub[v]==0`。

**一个很小的例子**

n=2，A=`00`，B=`11`，所以 c=`11`，d=`101`。有两个区间 `[1,1]`、`[2,2]`，图是 `0—1—2`。两条边都是桥，删掉任何一条都会让一个 d=1 的端点独立出来，所以输出 `00`。

若再加入 `[1,2]`，图多了边 `(0,2)`，形成三角形。三条边都不是桥，删除任何一条图仍连通，输出 `111`。

**实现步骤与复杂度**

1. 建立 n+1 个顶点，给每条输入边保留原编号。
2. 对每个未访问顶点跑 DFS，维护 tin、low、子树异或。
3. 初始把每条边答案设为 1；发现桥时，记录其子树异或是否为 0。
4. 检查每棵 DFS 树根的子树异或；存在非零则把所有答案改成 0。

时间 O(n+m)，空间 O(n+m)。多组数据按总规模计。

**容易错的地方**

- 图有 n+1 个顶点，不是 n；漏掉边界会破坏奇偶性。
- 必须遍历所有连通分量，包括孤立点。
- 桥判断是严格大于 `low[v] > tin[u]`。
- DFS 跳过的是父边编号，按边编号写也便于处理重边形式的扩展题。
- n 可达 2×10^5，链状图上的递归 DFS 有栈溢出风险，建议显式栈与回溯阶段。
- A=B 时不做任何操作就成功，所以每一位答案都应为 1，这是很好的自测。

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
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m;
        scanf("%d%d",&n,&m);
        string a,b;
        read(a),read(b);
        vector<int>parity(n+1),dfn(n+1),lo(n+1),fa(n+1,-1),
            pe(n+1,-1),ptr(n+1);
        int last=0;
        for(int i=0;i<n;++i) {
            int x=(a[i]-'0')^(b[i]-'0');
            parity[i]=last^x;
            last=x;
        }
        parity[n]=last;
        vector<vector<pair<int,int>>>g(n+1);
        for(int i=0,l,r;i<m;++i) {
            scanf("%d%d",&l,&r);
            --l;
            g[l].push_back({r,i});
            g[r].push_back({l,i});
        }
        string ans(m,'1');
        int timer=0;
        bool possible=true;
        for(int root=0;root<=n;++root) {
            if(!dfn[root]) {
                vector<int>stack{root};
                dfn[root]=lo[root]=++timer;
                while(!stack.empty()) {
                    int u=stack.back();
                    if(ptr[u]<(int)g[u].size()) {
                        auto [v,e]=g[u][ptr[u]++];
                        if(e==pe[u]) {
                            continue;
                        }
                        if(!dfn[v]) {
                            fa[v]=u;
                            pe[v]=e;
                            dfn[v]=lo[v]=++timer;
                            stack.push_back(v);
                        }
                        else {
                            lo[u]=min(lo[u],dfn[v]);
                        }
                    }
                    else {
                        stack.pop_back();
                        if(fa[u]>=0) {
                            int p=fa[u];
                            if(lo[u]>dfn[p] && parity[u]) {
                                ans[pe[u]]='0';
                            }
                            lo[p]=min(lo[p],lo[u]);
                            parity[p]^=parity[u];
                        }
                    }
                }
                if(parity[root]) {
                    possible=false;
                }
            }
        }
        if(!possible) {
            ans.assign(m,'0');
        }
        printf("%s\n",(ans).c_str());
    }
}
```
