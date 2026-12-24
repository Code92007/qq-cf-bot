# F · 烽火轮转：相邻旋转的影响传播与区间翻转

本版 C++17 已编译通过，与原版核对了 2 组样例输出。

## 题意

位置 $1,2,\ldots,n$ 构成一条路径，位置 $i$ 上的编号为 $a_i$。

起始编号为 $k$ 时，按编号

$$k,k+1,\ldots,n,1,2,\ldots,k-1$$

依次尝试启动。若某位置的左右相邻位置都没有启动，则启动该位置。

每个询问给出 $k,l,r$，要求这一轮贪心结束后，位置区间 $[l,r]$ 内的启动数量。所有询问互相独立。

直接为每个不同的 $k$ 重新模拟会达到 $O(n^2)$，无法通过最大数据。

第一行包含两个整数 $n,q$（$1\le n,q\le 5\times 10^5$），分别表示位置数量和询问数量。

第二行包含 $n$ 个整数 $a_1,a_2,\ldots,a_n$，保证 $a$ 是 $1,2,\ldots,n$ 的一个排列。

接下来 $q$ 行，每行包含三个整数 $k,l,r$（$1\le k\le n$，$1\le l\le r\le n$），表示一次询问。

输出 $q$ 行，每行一个整数，表示询问的答案。

## 题解

**核心推导**

**相邻两个起始编号只移动一座塔**

定义起始编号为 $k$ 时，位置 $i$ 的处理时间为

$$t_k(i)=(a_i-k+n)\bmod n.$$

处理时间越小，越早被尝试。

令 $p=\operatorname{pos}[k]$，即编号 $k$ 所在的位置。由起始编号 $k$ 变为 $k+1$ 时：

- $p$ 从最早处理变成最后处理；
- 其他位置的相对处理顺序完全不变。

因此，可以把这次变化拆成两步：

1. 暂时删除 $p$，让其他位置按原来的相对顺序完成贪心；
2. 最后尝试启动 $p$。

设当前正确结果为 $b_i\in\{0,1\}$。由于 $p$ 最早处理，一定有 $b_p=1$，且它存在的相邻位置都为 $0$。

下面研究暂时删除 $p$ 会造成什么变化。

**变化只能沿处理时间递增的链传播**

对任意位置 $i$，它是否启动，只取决于那些比它更早处理的相邻位置。

因此，若 $i\ne p$ 的结果发生变化，那么一定存在一个更早处理、且结果也发生变化的相邻位置。沿着这种依赖关系追溯，最终必须到达 $p$。

路径上任意两点之间只有一条路线，所以影响只能沿着从 $p$ 出发、处理时间严格递增的链传播。

定义两侧最长的这种链：

$$t_k(p)<t_k(p-1)<\cdots<t_k(L_0),$$

$$t_k(p)<t_k(p+1)<\cdots<t_k(R_0).$$

若 $L_0>1$，则链外有

$$t_k(L_0-1)<t_k(L_0);$$

若 $R_0<n$，则链外有

$$t_k(R_0+1)<t_k(R_0).$$

这些反向边阻止了影响继续向外传播。因此，区间 $[L_0,R_0]$ 外的状态全部不变。

**链内部全部翻转，端点需要检查链外状态**

先看右侧。

对于 $p<i<R_0$，其左邻居比它更早处理，右邻居比它更晚处理，所以它的结果只由左邻居决定：

$$b_i=1-b_{i-1}.$$

暂时删除 $p$ 相当于把 $b_p$ 从 $1$ 改成 $0$，于是这条链上的内部位置会依次全部翻转。

对于端点 $R_0$：

- 若 $R_0=n$，没有外侧邻居，端点也翻转；
- 若 $R_0<n$，外侧位置 $R_0+1$ 比端点更早处理，而且其状态不变：
  - 外侧位置已启动，则端点始终被阻挡，不翻转；
  - 外侧位置未启动，则端点仍只受内侧邻居影响，需要翻转。

左侧完全对称。

因此，令

$$L=L_0+[L_0>1\ \text{且}\ b_{L_0-1}=1],$$

$$R=R_0-[R_0<n\ \text{且}\ b_{R_0+1}=1],$$

其中方括号表示条件成立时取 $1$，否则取 $0$。

暂时删除 $p$ 后，恰好将整个区间 $[L,R]$ 取反，并且始终有

$$L\le p\le R.$$

这里的链外状态必须从更新前的当前结果中读取。

**最后重新处理中心位置**

暂时删除后的 $p$ 为关闭状态。现在将它放到最后尝试启动。

分两种情况：

- **$L=R=p$**：两侧都没有状态变化。原来 $p$ 的相邻位置全为 $0$，现在仍全为 $0$，所以 $p$ 最后会重新启动。最终结果与原来完全相同。
- **$L<R$**：至少一侧存在非空的翻转链，因此至少一个与 $p$ 相邻的位置由 $0$ 变成 $1$。$p$ 最后无法启动，最终结果就是对 $[L,R]$ 取反后的结果。

得到关键结论：

> 从起始编号 $k$ 转移到 $k+1$，最终要么什么都不做，要么对一个连续区间进行 01 取反。

例如 $a=[1,3,2]$，起始编号为 $1$ 时结果是 $[1,0,1]$。删除位置 $1$ 后，位置 $2$ 仍被已经启动的位置 $3$ 阻挡，因此最后位置 $1$ 又能启动，整个结果不变。这说明不能无条件翻转中心位置。

**用上升边、下降边寻找单调链**

维护两个有序集合：

$$U=\{0\}\cup\{i\mid 1\le i<n,\ t_k(i)<t_k(i+1)\},$$

$$D=\{n\}\cup\{i\mid 1\le i<n,\ t_k(i)>t_k(i+1)\}.$$

其中 $0$ 和 $n$ 是哨兵。

向右传播要求经过的边都是上升边，因此第一条下降边就是右端点：

$$R_0=\min\{i\in D\mid i\ge p\}.$$

向左传播要求经过的边从左到右都是下降边，因此遇到的第一条上升边确定左端点：

$$L_0=1+\max\{i\in U\mid i<p\}.$$

两次有序集合查询即可求出 $L_0,R_0$，耗时 $O(\log n)$。

转移完成后，还需要把集合更新为起始编号 $k+1$ 的状态。由于只有 $p$ 从全局最早变成全局最晚：

- 若 $p>1$，边 $p-1$ 从下降边变成上升边；
- 若 $p<n$，边 $p$ 从上升边变成下降边；
- 其他边的方向不变。

所以每次转移只需要常数次集合修改。

**线段树与离线询问**

线段树维护当前结果 $b_1,\ldots,b_n$。

每个节点保存区间内的 $1$ 的数量 `sum`，以及是否需要取反的懒标记。长度为 $len$ 的区间取反时：

$$\operatorname{sum}\leftarrow len-\operatorname{sum},$$

并将懒标记异或 $1$。

这样可以在 $O(\log n)$ 内完成：

- 查询一个链外位置是否启动；
- 翻转区间 $[L,R]$；
- 回答询问区间的启动数量。

所有询问可以提前读入，按 $k$ 分桶，保存原始询问编号。整体流程为：

1. 直接按编号 $1,2,\ldots,n$ 模拟，得到起始编号 $1$ 的结果。
2. 建立线段树，并根据 $a_i<a_{i+1}$ 初始化上升边、下降边集合。
3. 依次枚举 $k=1,2,\ldots,n$：
   - 回答所有起始编号为 $k$ 的询问；
   - 若 $k<n$，按上述规则转移到 $k+1$。
4. 按输入顺序输出答案。

虽然题目中的测试互相独立，但我们维护的是每种独立测试的最终结果，并不是让上一轮启动的塔在下一轮继续工作。

**正确性证明**

**引理一：暂时删除最早处理的位置 $p$ 后，变化只可能发生在 $[L_0,R_0]$ 内**

对任何发生变化的非中心位置，它在新旧过程中更早处理的相邻位置中，至少有一个也发生了变化；否则它面对的阻挡条件相同，不可能改变结果。

不断追溯这种依赖，必须到达唯一被主动改变的 $p$，且沿途处理时间严格递增。路径上从 $p$ 到任意位置只有一条路线，因此可受影响的位置恰好被两侧最长递增链覆盖。区间外的位置均不变。引理成立。

**引理二：暂时删除 $p$，恰好使 $[L,R]$ 内的状态取反**

中心 $p$ 从 $1$ 变成 $0$。每侧链的内部位置只有内侧邻居比自己更早处理，因此状态是内侧邻居状态的相反数，变化会逐个传递，内部位置全部取反。

对于链端点，若外侧邻居存在且已经启动，则端点在新旧过程中都被阻挡；否则端点仍只由内侧邻居决定，也会取反。按照定义对 $L_0,R_0$ 作至多一步收缩，正好得到全部需要取反的位置 $[L,R]$。引理成立。

**引理三：算法得到的转移结果等于起始编号 $k+1$ 的贪心结果**

起始编号从 $k$ 变为 $k+1$，等价于先删除 $p$，让其余位置完成相同相对顺序的贪心，再最后处理 $p$。

由引理二，删除阶段等价于翻转 $[L,R]$。

若 $L=R=p$，所有邻居保持关闭，$p$ 最后重新启动，最终结果不变。若 $L<R$，至少一个邻居从关闭变为启动，$p$ 最后无法启动，最终结果就是翻转 $[L,R]$。这与算法操作完全一致。引理成立。

**定理：算法正确回答所有询问**

初始状态由直接模拟得到，因此起始编号 $1$ 的状态正确。根据引理三，每次状态转移都正确。两个集合也只修改与 $p$ 相邻的边，准确维护下一轮的处理时间比较关系。

归纳可知，处理起始编号 $k$ 的询问时，线段树保存的正是该轮独立贪心的最终启动状态。区间求和即为题目要求的答案，且答案按原始编号输出。因此算法正确。

**复杂度**

- 初始贪心模拟与线段树建立为 $O(n)$。
- 有序集合初始化至多为 $O(n\log n)$。
- 每次转移包含常数次集合操作、至多两次单点查询和一次区间取反，为 $O(\log n)$。
- 每个询问执行一次区间求和，为 $O(\log n)$。

总时间复杂度为

$$O((n+q)\log(n+1)),$$

空间复杂度为

$$O(n+q).$$

不需要保存全部 $n$ 种状态，也不需要可持久化线段树。

**边界与易错点**

1. **必须处理中心重新启动的情况。** 当 $L=R=p$ 时，最终状态不变，不能翻转单点 $p$。
2. **单调链端点不一定翻转。** 若链外更早处理的相邻位置已经启动，端点始终为 $0$，必须将其排除。
3. **先查询链外状态，再执行翻转。** 查询应当基于起始编号 $k$ 的旧状态。
4. **边方向只在完成当前转移后更新。** 寻找 $L_0,R_0$ 时使用的是当前起始编号 $k$ 的比较关系。
5. **左右边的变化方向不同。** 左边界 $p-1$ 是下降变上升，右边界 $p$ 是上升变下降。
6. **哨兵不能删除。** 上升集合中的 $0$、下降集合中的 $n$ 分别处理左、右边界。
7. **$n=1$ 时无需特殊模拟多轮。** 唯一位置必然启动，代码不会执行任何旋转转移。
8. **答案使用位置区间，而不是编号区间。** 线段树下标始终是从左到右的位置。
9. 启动数量最多为 $n$，使用 `int` 足够。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;

class SegmentTree {
    int n;
    vector<int>sum;
    vector<unsigned char>lazy;

    void build(int node,int l,int r,const vector<unsigned char>&initial) {
        if(l==r) {
            sum[node]=initial[l];
            return;
        }
        int mid=(l+r)>>1;
        build(node<<1,l,mid,initial);
        build(node<<1|1,mid+1,r,initial);
        sum[node]=sum[node<<1]+sum[node<<1|1];
    }

    void af(int node,int l,int r) {
        sum[node]=r-l+1-sum[node];
        lazy[node]^=1;
    }

    void pd(int node,int l,int r) {
        if(!lazy[node] || l==r) {
            return;
        }
        int mid=(l+r)>>1;
        af(node<<1,l,mid);
        af(node<<1|1,mid+1,r);
        lazy[node]=0;
    }

    void flip(int node,int l,int r,int ql,int qr) {
        if(ql<=l && r<=qr) {
            af(node,l,r);
            return;
        }
        pd(node,l,r);
        int mid=(l+r)>>1;
        if(ql<=mid) {
            flip(node<<1,l,mid,ql,qr);
        }
        if(qr>mid) {
            flip(node<<1|1,mid+1,r,ql,qr);
        }
        sum[node]=sum[node<<1]+sum[node<<1|1];
    }

    int query(int node,int l,int r,int ql,int qr) {
        if(ql<=l && r<=qr) {
            return sum[node];
        }
        pd(node,l,r);
        int mid=(l+r)>>1;
        int res=0;
        if(ql<=mid) {
            res+=query(node<<1,l,mid,ql,qr);
        }
        if(qr>mid) {
            res+=query(node<<1|1,mid+1,r,ql,qr);
        }
        return res;
    }

  public:
    SegmentTree(int size,const vector<unsigned char>&initial)
        :n(size),sum(4*size+8,0),lazy(4*size+8,0) {
        build(1,1,n,initial);
    }

    void fr(int l,int r) {
        flip(1,1,n,l,r);
    }

    int rs(int l,int r) {
        return query(1,1,n,l,r);
    }

    int pv(int p1) {
        return query(1,1,n,p1,p1);
    }
};

struct Query {
    int l,r,next;
};

int main() {
        int n,q;
    if(!(scanf("%d",&n)==1)) {
        return 0;
    }
    scanf("%d",&q);

    vector<int>a(n+1),pos(n+1);
    for(int i=1;i<=n;++i) {
        scanf("%d",&a[i]);
        pos[a[i]]=i;
    }

    vector<int>head(n+1,-1);
    vector<Query>q1(q);
    vector<int>ans(q);
    for(int id=0;id<q;++id) {
        int k,l,r;
        scanf("%d",&k);
        scanf("%d",&l);
        scanf("%d",&r);
        q1[id]={l,r,head[k]};
        head[k]=id;
    }

    // Direct simulation for starting label 1.
    vector<unsigned char>initial(n+2,0);
    for(int val=1;val<=n;++val) {
        int p=pos[val];
        if(!initial[p-1] && !initial[p+1]) {
            initial[p]=1;
        }
    }
    SegmentTree tree(n,initial);

    // Edge i joins positions i and i+1.
    set<int>up,down;
    up.insert(0);
    for(int i=1;i<n;++i) {
        if(a[i]<a[i+1]) {
            up.insert(up.end(),i);
        }
        else {
            down.insert(down.end(),i);
        }
    }
    down.insert(down.end(),n);

    for(int k=1;k<=n;++k) {
        for(int id=head[k];id!=-1;id=q1[id].next) {
            ans[id]=tree.rs(q1[id].l,q1[id].r);
        }
        if(k==n) {
            break;
        }

        int p=pos[k];

        int r1=*down.lower_bound(p);
        auto it=up.lower_bound(p);
        --it;
        int l1=*it+1;

        // Both endpoint checks use the current, unmodified state.
        if(l1>1 && tree.pv(l1-1)) {
            ++l1;
        }
        if(r1<n && tree.pv(r1+1)) {
            --r1;
        }

        // A singleton interval means p is reactivated at the end.
        if(l1<r1) {
            tree.fr(l1,r1);
        }

        // p moves from the earliest position to the latest position.
        if(p>1) {
            down.erase(p-1);
            up.insert(p-1);
        }
        if(p<n) {
            up.erase(p);
            down.insert(p);
        }
    }

        for(int id=0;id<q;++id) {
        printf("%d\n",ans[id]);
    }
    return 0;
}
```
