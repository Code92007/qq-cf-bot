# I · 业力门：线性森林滑动窗口与区间最小值计数

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

给定一张无自环、无重边的无向图，边按照输入顺序编号为 1 到 m。

统计边编号区间 `[l,r]` 的数量，使区间内的所有边经过重新排列和定向后，恰好组成一条简单路径。

边在输入中的顺序不必是路径上的顺序；区间内不能包含多余的分支、环或不连通部分。

## 题解

**核心推导**

**为什么不能直接维护合法区间**

“一条简单路径”的条件不具有对子区间封闭的性质。

例如依次输入三条边：`(1,2)、(3,4)、(2,3)`。区间 `[1,3]` 构成一条路径，但它的子区间 `[1,2]` 不连通。

所以不能认为固定右端点时，合法左端点一定构成一个连续区间，也不能直接用普通双指针累加窗口长度。

我们先放宽要求，只维护：

- 没有环；
- 每个顶点的度数不超过 2。

满足这两个条件的图称为**线性森林**，它的每个非空连通分量都是一条简单路径。

删除线性森林中的任意一些边后，仍然是线性森林。因此，这个放宽后的条件适合双指针。

**双指针找出所有可能合法的左端点**

固定右端点 r，维护最小的 L，使 `[L,r]` 是线性森林。

由于线性森林对子集封闭：

- 所有 `l ≥ L` 的 `[l,r]` 都是线性森林；
- 所有 `l < L` 的 `[l,r]` 都不是线性森林，更不可能是一条简单路径。

因此，后续只需在 `[L,r]` 中统计真正连通的区间。

假设当前已维护 `[L,r-1]`，准备加入边 `(u,v)`。加入后仍是线性森林，当且仅当：

1. u 当前的度数小于 2；
2. v 当前的度数小于 2；
3. u、v 当前不连通。

前两条防止产生分支，第三条防止产生环。

只要任意一条不满足，就删除当前最左边的边，并令 L 加一。直到能够加入新边为止。

每条边最多加入一次、删除一次，所以双指针总移动次数是 O(m)。难点只剩下动态连通性。

**用 LCT 维护可删边的森林**

普通并查集不能直接处理窗口左端删边，因此这里使用 LCT。

需要的接口只有：

| 操作 | 含义 |
| --- | --- |
| `connected(u,v)` | 判断 u、v 是否在同一棵树中 |
| `link(u,v)` | 连接两棵不同的树 |
| `cut(u,v)` | 删除森林中已有的边 `(u,v)` |

三个操作的均摊复杂度都是 O(log n)。

本题不需要查询路径权值，因此 LCT **只建立顶点结点，不需要建立边结点**，也不需要维护路径上的最值或总和。

实现使用标准的辅助 Splay 和翻转标记：

- `access(x)` 暴露表示树根到 x 的路径，并将 x 伸展到辅助树根；
- `makeRoot(x)` 暴露该路径后整体翻转，使 x 成为表示树根；
- `findRoot(x)` 在暴露路径后沿最左侧找到表示树根；
- 判断连通性时，先令 u 为表示树根，再检查 v 的表示树根是否为 u；
- 连边时，令 u 为根，再把它连接到另一棵树的 v；
- 删边时，令 u 为根并暴露到 v 的路径。因为 `(u,v)` 是一条已有边，这条暴露路径只有两个顶点，断开对应辅助树连接即可。

窗口始终是一片森林，所以这些操作的前提始终成立。

**在线性森林中，用顶点数减边数判断连通**

令 `V(l,r)` 表示区间 `[l,r]` 的边所涉及的不同顶点数量。

注意：这里只统计至少与一条所选边关联的顶点，不统计图中其余孤立顶点。

森林满足：

$$连通分量数 = 顶点数 - 边数。$$

定义：

$$F_r(l)=V(l,r)-(r-l+1)。$$

对于 `L ≤ l ≤ r`，区间 `[l,r]` 已经保证是线性森林，所以 `F_r(l)` 就是其连通分量数。

因此：

$$[l,r] 合法，当且仅当 F_r(l)=1。$$

问题转化为：每次处理右端点 r，求左端点范围 `[L,r]` 中，`F_r(l)=1` 的位置数量。

**不同顶点数的变化可以转化为区间加**

用线段树的第 l 个叶子维护当前的 `F_r(l)`。

所有叶子初始为 0。尚未轮到的左端点不会被任何更新覆盖，所以处理到 r 时，第 r 个叶子仍为 0，可以视为其空区间的初始状态，不需要额外的激活操作。

设当前新边为 `(u,v)`，并令 `last[x]` 表示处理这条边之前，顶点 x 最近出现在哪条边上；从未出现则为 0。

从右端点 `r-1` 扩展到 r，有两类变化。

**变化一：边数增加 1。**

对所有 `1 ≤ l ≤ r`，边数项都需要减去 1，所以执行：

- 对 `[1,r]` 加 -1。

**变化二：新边的两个端点可能成为新顶点。**

考虑其中一个端点 x。

- 若 `l ≤ last[x]`，那么此前区间已经包含 x，不同顶点数不变；
- 若 `last[x] < l ≤ r`，那么此前区间不包含 x，不同顶点数增加 1。

因此执行：

- 对 `[last[u]+1,r]` 加 1；
- 对 `[last[v]+1,r]` 加 1。

最后再令 `last[u]=last[v]=r`。

这样，每条新边只引起三次区间加。

**为什么维护最小值和出现次数就够了**

在查询范围 `[L,r]` 中，所有区间都是非空森林，所以：

$$F_r(l) ≥ 1。$$

另一方面，单条边区间 `[r,r]` 一定合法，所以：

$$F_r(r)=1。$$

因此，查询范围内的最小值一定恰好是 1。

只需在线段树中维护：

- `mn`：区间最小值；
- `cnt`：达到最小值的位置数量；
- `lazy`：区间加标记。

合并两个子区间时，取较小的最小值；若两个最小值相等，则将出现次数相加。区间整体加数时，只改变最小值和懒标记，不改变出现次数。

对 `[L,r]` 查询所得的 `cnt`，就是以 r 为右端点的合法区间数量。

不能直接读取整棵线段树的根：`l < L` 的区间未必是森林，数值可能小于 1；尚未启用的 `l > r` 的叶子仍为 0。必须查询准确的范围 `[L,r]`。

**整体流程**

依次处理 `r=1,2,...,m`：

1. 设新边为 `(u,v)`。
2. 若端点度数过大，或 u、v 已经连通，就不断从 LCT 中删除第 L 条边、减少端点度数，并令 L 加一。
3. 将新边加入 LCT，增加两个端点的度数。
4. 在线段树上执行上述三次区间加，并更新两个端点的 `last`。
5. 查询 `[L,r]` 的最小值出现次数，累加到答案。

其中，窗口删边只影响 LCT 和度数，**不撤销线段树更新，也不修改 last**。线段树仍然维护整个已处理前缀对应的所有左端点统计，窗口只是限制查询范围。

**正确性证明**

**引理一：每轮结束时，线性森林区间的左端点恰好为 `[L,r]`**

假设上一轮维护了正确的最小左端点。

此前所有被排除的左端点，对应区间已经包含环或度数超过 2 的顶点。增加一条边不能消除这些问题，因此它们在本轮仍不能形成线性森林。

循环中，当前 `[L,r-1]` 是线性森林。加入 `(u,v)` 后不再是线性森林，当且仅当某个端点度数达到 3，或者 u、v 原本连通而产生环。因此循环准确地排除每一个不满足条件的左端点。

循环结束后，加入新边得到的 `[L,r]` 是线性森林。它的所有后缀仍是线性森林，所以所有 `l ≥ L` 都满足条件；所有更小的左端点均已被排除。

故结论成立。

**引理二：线段树第 l 个叶子的值等于 `F_r(l)`**

对右端点归纳。

处理新边时，所有已有候选区间的边数增加 1，对 `[1,r]` 加 -1 正确更新了边数项。

对于新端点 x，区间此前不含 x 当且仅当 `l > last[x]`，所以对 `[last[x]+1,r]` 加 1，恰好更新不同顶点数项。

新叶子 r 此前没有被更新，初值为 0。本轮它收到两次加 1 和一次减 1，最终为 1，等于单条边区间的不同顶点数 2 减去边数 1。

因此，本轮所有 `1 ≤ l ≤ r` 的叶子均正确表示 `F_r(l)`。

**引理三：查询 `[L,r]` 得到的最小值出现次数，等于以 r 为右端点的合法区间数量**

根据引理一，合法区间的左端点必须位于 `[L,r]`，且这个范围内的图都是线性森林。

根据森林的顶点数、边数与连通分量数关系，以及引理二，`F_r(l)` 等于区间图的连通分量数。

所以区间合法当且仅当 `F_r(l)=1`。范围内所有值至少为 1，而单边区间保证至少有一个值为 1，因此最小值恰好为 1，其出现次数就是所求数量。

**定理：算法输出所有合法区间的数量**

算法按照右端点分别统计合法区间。由引理三，每一轮的统计恰好正确。

每个区间只有一个右端点，因此不会重复或遗漏。将所有轮次的结果相加，即得到全部合法区间的数量。

**复杂度**

每条边进入窗口一次、离开窗口至多一次；连通性判断的总次数也是 O(m)。因此 LCT 操作的总均摊时间为 O(m log n)。

每条边进行三次线段树区间加和一次区间查询，耗时 O(m log m)。

加上初始化，总时间复杂度为：

$$O(n+m+m\log n+m\log m)，$$

也可以写为 O(n+m log(n+m))，其中 LCT 部分为均摊复杂度。

空间复杂度为 O(n+m)。所有测试数据的 n、m 之和分别不超过 10^5，可以满足数据范围。

**边界与易错点**

- **必须使用 64 位答案。** 区间总数的上界是 `m(m+1)/2`，可能超过 32 位有符号整数。
- **不要把图中的全部 n 个顶点代入顶点数减边数。** 这里只统计所选边涉及的顶点。
- **不能仅限制度数。** 环上的所有顶点度数也都是 2，必须同时维护无环性。
- **不能将窗口长度直接加入答案。** 线性森林可能包含多条不连通的路径。
- **last 是整个已处理前缀中的最近出现位置。** 窗口左端删边时不能清空或回退它。
- **线段树必须查询 `[L,r]`。** 失效的左端点和未来叶子都不能参与最小值统计。
- **LCT 的 link 只在两端不连通时调用，cut 只删除窗口中确实存在的边。** 不需要额外的边结点。
- 当窗口被删空时，因为没有自环，新边一定能被加入，所以双指针循环必然终止。
- `m=1` 时，唯一的单边区间合法，算法自然得到答案 1。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

class LinkCutTree {
    struct Node {
        int ch[2]={0,0};
        int fa=0;
        bool rev=false;
    };

    vector<Node>tr;
    vector<int>stk;

    bool iar(int x) const {
        int f=tr[x].fa;
        return tr[f].ch[0]!=x && tr[f].ch[1]!=x;
    }

    void ar(int x) {
        if(x==0) {
            return;
        }
        swap(tr[x].ch[0],tr[x].ch[1]);
        tr[x].rev=!tr[x].rev;
    }

    void pd(int x) {
        if(!tr[x].rev) {
            return;
        }
        ar(tr[x].ch[0]);
        ar(tr[x].ch[1]);
        tr[x].rev=false;
    }

    void rotate(int x) {
        int y=tr[x].fa;
        int z=tr[y].fa;
        int d=(tr[y].ch[1]==x);
        int b=tr[x].ch[d^1];

        if(!iar(y)) {
            tr[z].ch[tr[z].ch[1]==y]=x;
        }
        tr[x].fa=z;

        tr[x].ch[d^1]=y;
        tr[y].fa=x;

        tr[y].ch[d]=b;
        if(b!=0) {
            tr[b].fa=y;
        }
    }

    void splay(int x) {
        int top=0;
        int y=x;
        stk[++top]=y;
        while(!iar(y)) {
            y=tr[y].fa;
            stk[++top]=y;
        }
        while(top>0) {
            pd(stk[top--]);
        }

        while(!iar(x)) {
            int p=tr[x].fa;
            int g=tr[p].fa;
            if(!iar(p)) {
                bool same=((tr[p].ch[1]==x)==(tr[g].ch[1]==p));
                if(same) {
                    rotate(p);
                }
                else {
                    rotate(x);
                }
            }
            rotate(x);
        }
    }

    void access(int x) {
        int last=0;
        for(int y=x;y!=0;y=tr[y].fa) {
            splay(y);
            tr[y].ch[1]=last;
            if(last!=0) {
                tr[last].fa=y;
            }
            last=y;
        }
        splay(x);
    }

    void mr(int x) {
        access(x);
        ar(x);
    }

    int fr(int x) {
        access(x);
        while(true) {
            pd(x);
            if(tr[x].ch[0]==0) {
                break;
            }
            x=tr[x].ch[0];
        }
        splay(x);
        return x;
    }

  public:
    explicit LinkCutTree(int n):tr(n+1),stk(n+1) {
    }

    bool connected(int x,int y) {
        if(x==y) {
            return true;
        }
        mr(x);
        return fr(y)==x;
    }

    // The two vertices must belong to different represented trees.
    void link(int x,int y) {
        mr(x);
        tr[x].fa=y;
    }

    // (x, y) is an existing edge of the represented forest.
    void cut(int x,int y) {
        mr(x);
        access(y);
        if(tr[y].ch[0]==x && tr[x].ch[1]==0) {
            tr[y].ch[0]=0;
            tr[x].fa=0;
        }
    }
};

struct Info {
    int mn;
    int cnt;
};

class SegmentTree {
    int n;
    vector<int>mn,cnt,lazy;

    static Info mi(const Info&a,const Info&b) {
        if(a.mn<b.mn) {
            return a;
        }
        if(a.mn>b.mn) {
            return b;
        }
        return {a.mn,a.cnt+b.cnt};
    }

    void build(int p,int l,int r) {
        mn[p]=0;
        lazy[p]=0;
        cnt[p]=r-l+1;
        if(l==r) {
            return;
        }
        int mid=(l+r)>>1;
        build(p<<1,l,mid);
        build(p<<1|1,mid+1,r);
    }

    void apply(int p,int delta) {
        mn[p]+=delta;
        lazy[p]+=delta;
    }

    void pd(int p) {
        if(lazy[p]==0) {
            return;
        }
        apply(p<<1,lazy[p]);
        apply(p<<1|1,lazy[p]);
        lazy[p]=0;
    }

    void pull(int p) {
        mn[p]=min(mn[p<<1],mn[p<<1|1]);
        cnt[p]=0;
        if(mn[p<<1]==mn[p]) {
            cnt[p]+=cnt[p<<1];
        }
        if(mn[p<<1|1]==mn[p]) {
            cnt[p]+=cnt[p<<1|1];
        }
    }

    void add(int p,int l,int r,int ql,int qr,int delta) {
        if(ql<=l && r<=qr) {
            apply(p,delta);
            return;
        }
        pd(p);
        int mid=(l+r)>>1;
        if(ql<=mid) {
            add(p<<1,l,mid,ql,qr,delta);
        }
        if(qr>mid) {
            add(p<<1|1,mid+1,r,ql,qr,delta);
        }
        pull(p);
    }

    Info query(int p,int l,int r,int ql,int qr) {
        if(ql<=l && r<=qr) {
            return {mn[p],cnt[p]};
        }
        pd(p);
        int mid=(l+r)>>1;
        if(qr<=mid) {
            return query(p<<1,l,mid,ql,qr);
        }
        if(ql>mid) {
            return query(p<<1|1,mid+1,r,ql,qr);
        }
        return mi(query(p<<1,l,mid,ql,qr),
                  query(p<<1|1,mid+1,r,ql,qr));
    }

  public:
    explicit SegmentTree(int n)
        :n(n),mn(4*n+4),cnt(4*n+4),lazy(4*n+4) {
        build(1,1,n);
    }

    void add(int l,int r,int delta) {
        if(l<=r) {
            add(1,1,n,l,r,delta);
        }
    }

    Info query(int l,int r) {
        return query(1,1,n,l,r);
    }
};

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m;
        scanf("%d%d",&n,&m);

        vector<int>u(m+1),v(m+1);
        for(int i=1;i<=m;++i) {
            scanf("%d%d",&u[i],&v[i]);
        }

        LinkCutTree lct(n);
        SegmentTree seg(m);
        vector<int>deg(n+1,0);
        vector<int>last(n+1,0);

        int l1=1;
        ll ans=0;

        for(int r=1;r<=m;++r) {
            int x=u[r];
            int y=v[r];

            while(deg[x]>=2 || deg[y]>=2 || lct.connected(x,y)) {
                int a=u[l1];
                int b=v[l1];
                lct.cut(a,b);
                --deg[a];
                --deg[b];
                ++l1;
            }

            lct.link(x,y);
            ++deg[x];
            ++deg[y];

            seg.add(1,r,-1);
            seg.add(last[x]+1,r,1);
            seg.add(last[y]+1,r,1);
            last[x]=last[y]=r;

            Info res=seg.query(l1,r);
            // On this range the minimum is always exactly one.
            ans+=res.cnt;
        }

        printf("%lld\n",ans);
    }
    return 0;
}
```
