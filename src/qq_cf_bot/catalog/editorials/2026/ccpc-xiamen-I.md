# I · 火警

本版 C++17 已编译通过，与原版核对了 4 组样例输出，通过 4 组样例或独立检查器校验。

## 题意

对一个字符串 \(w\)，称字符串 \(t\) 合格，当且仅当：

- \(t\) 在 \(w\) 中恰好出现两次，出现次数按不同起点计算；
- 这两次出现不重叠。

如果恰好只有一个不同的非空字符串 \(t\) 合格，则 \(w\) 是火警串。

给定长度不超过 \(2\times 10^5\) 的小写字母串 \(s\)，统计其多少个非空子串是火警串。不同位置的子串分别计数。

特别注意：“出现恰好两次”不是“能够选出两次不重叠的出现”。例如 `aaaa` 中 `aa` 出现了三次，不能作为合格的 \(t\)。

## 题解

**核心观察与推导**

**固定右端点，只需要最近三个出现位置**

从左到右扫描右端点 \(r\)，考虑所有窗口 \(s[l..r]\)。

固定一个长度为 \(d\) 的字符串 \(t\)，设它在前缀 \(s[1..r]\) 中最近三个出现的结束位置为

\[
a>b>c.
\]

不足三次的部分用 \(0\) 补齐。如果 \(b=0\)，它还没有出现两次，不可能合格。

否则，它在窗口 \(s[l..r]\) 中恰好出现两次，当且仅当第二次出现被包含、第三次出现被排除：

\[
b-d+1\ge l,\qquad c-d+1<l.
\]

即

\[
c-d+2\le l\le b-d+1.
\]

当 \(c=0\) 时，这个式子对所有合法的 \(l\ge 1\) 仍然正确。

最近两次出现不重叠，当且仅当

\[
d\le a-b.
\]

因此，一个字符串对哪些左端点有贡献，可以完全由其长度和最近三个结束位置决定。

**用后缀自动机把字符串压成长度区间**

在整个 \(s\) 上建立 SAM。

非根状态 \(v\) 对应的不同字符串，长度恰好为

\[
\operatorname{len}(\operatorname{link}(v))+1,
\ldots,
\operatorname{len}(v),
\]

每个长度对应一个字符串，且它们的出现结束位置集合相同。因此，同一状态内所有字符串拥有相同的最近三个结束位置。

进一步，如果若干状态在后缀链接树上组成一段连续的父子路径，并且最近三个结束位置相同，那么它们对应的长度区间首尾相接，可以合为一个组。

下面考虑这样一个组：

- 对应长度区间为 \([A,B]\)；
- 最近三个结束位置为 \((a,b,c)\)。

先用不重叠条件截断长度上界：

\[
H=\min(B,a-b).
\]

若 \(b=0\) 或 \(H<A\)，整组没有贡献。

否则，这个组对左端点 \(l\) 的真实贡献为

\[
f(l)=\#\{d\in[A,H]:c-d+2\le l\le b-d+1\}.
\]

直接维护这个函数，会遇到斜坡形的区间修改。下一步是本题的关键。

**只关心是否恰好为一，每组贡献可以截断到二**

设所有组的真实贡献为 \(f_1(l),f_2(l),\ldots\)。我们需要判断

\[
\sum_i f_i(l)=1.
\]

由于所有贡献都是非负整数，显然有

\[
\sum_i f_i(l)=1
\iff
\sum_i\min(2,f_i(l))=1.
\]

于是只需维护每组的截断贡献

\[
g(l)=\min(2,f(l)).
\]

对于每个长度 \(d\in[A,H]\)，它贡献的左端点区间是

\[
[c-d+2,b-d+1].
\]

这些区间长度都为 \(b-c\)，并且随着 \(d\) 增大，每次向左平移一格。

因此：

- 至少被覆盖一次的位置，恰好是
  \[
  I_1=[c-H+2,b-A+1].
  \]
- 当长度数量至少为二、单个区间长度也至少为二，即
  \[
  H>A,\qquad b-c\ge 2
  \]
  时，至少被覆盖两次的位置恰好是
  \[
  I_2=[c-H+3,b-A].
  \]
- 其他情况下，没有被覆盖至少两次的位置。

所以，一个组的截断贡献只需要至多两次区间加一：

\[
g(l)=[l\in I_1]+[l\in I_2].
\]

所有区间都与合法左端点范围 \([1,n]\) 取交。

维护

\[
G(l)=\sum_{\text{组}}g(l).
\]

则 \(s[l..r]\) 是火警串，当且仅当 \(G(l)=1\)。

注意：分组方式可以改变。无论怎样分组，“总和是否为一”都不变；但截断后的具体数值可能改变，所以拆组、合组时必须先删除旧组贡献，再加入新组贡献。

**扫描右端点时，修改后缀链接树的一条根路径**

预先记录每个前缀 \(s[1..r]\) 对应的 SAM 状态 \(p_r\)。

扫描到位置 \(r\) 时，所有以 \(r\) 结尾的非空子串都新增一次出现。在 SAM 上，这恰好对应后缀链接树中从 \(p_r\) 到根的路径，根不参与。

路径上的每个状态，其最近三个结束位置执行

\[
(a,b,c)\longrightarrow(r,a,b).
\]

对后缀链接树做重链剖分，这条路径便被拆成 \(O(\log n)\) 条重链的前缀。

在每条重链上，把连续且三元组 \((a,b,c)\) 相同的状态维护成一组。重链上的相邻状态是后缀链接树的父子，故组内所有状态对应的长度区间连续，可以使用上面的两次区间加来维护贡献。

**重链前缀修改可以用分组链表完成**

每次只修改一条重链的前缀，因此不需要支持任意位置查找的平衡树。

对每条重链维护一个分组单链表。一次前缀修改时：

1. 从链表头开始，访问被修改前缀经过的所有旧组；
2. 删除这些旧组的线段树贡献；
3. 如果最后一个旧组只有一部分被修改，保留未修改的后半部分，并恢复其贡献；
4. 对修改部分执行 \((a,b,c)\to(r,a,b)\)；
5. 合并修改后相邻且三元组相同的组，加入新组贡献。

实现中使用数组模拟链表，并用空闲编号栈复用组节点。

**为什么访问组的总次数有严格上界**

不能仅凭“相同的段会合并”，就断言分组操作足够快。这里给出确定性的势能分析。

对于同一重链上相邻的两个状态，根据其三元组最先不同的分量，定义边界势能：

- 第一个分量不同：势能为 \(3\)；
- 第一个相同、第二个不同：势能为 \(2\)；
- 前两个相同、第三个不同：势能为 \(1\)；
- 三个分量全相同：势能为 \(0\)。

一个边界的两侧都被本次前缀修改覆盖时，三元组同时左移历史、写入相同的新时间 \(r\)。原来最先不同的分量会向后移动一位，所以每个已有分组边界的势能恰好减少 \(1\)。

一次前缀修改，只有修改前缀末端的一条边可能因为只修改一侧而增加势能，增加量最多为 \(3\)。初始时所有三元组都是 \((0,0,0)\)，总势能为零。

设总共有 \(Q\) 次重链前缀修改，则被完整覆盖的已有分组边界总数不超过 \(3Q\)。一次操作访问的组数至多为“内部边界数加一”，所以总共只访问 \(O(Q)\) 个组。

重链剖分保证

\[
Q=O(n\log n),
\]

于是分组处理总量也是 \(O(n\log n)\)，并非依赖随机数据的均摊假设。

**线段树统计有多少个位置等于一**

在线段树上维护数组 \(G(1),\ldots,G(n)\)，支持区间加。

每个节点保存：

- 区间最小值 \(m\)；
- 等于 \(m\) 的位置数；
- 等于 \(m+1\) 的位置数；
- 区间加懒标记。

区间整体加只会平移最小值，不会改变这两个计数。合并子节点时，根据子节点最小值与父节点最小值的差，便能计算两个计数。

扫描完右端点 \(r\) 的全部修改后，所有 \(l>r\) 的位置贡献均为零，不会被误计为火警串。因此直接读取整棵线段树中等于 \(1\) 的位置数，加入答案即可。

事实上，位置 \(n\) 始终为零，所以根节点最小值始终为零，此时所需数量就是根节点的“最小值加一”的计数。

**正确性证明**

下面证明算法输出的恰为所有火警子串的数量。

**引理一：** 对长度为 \(d\)、最近三个结束位置为 \((a,b,c)\) 的字符串，它在窗口 \(s[l..r]\) 中合格，当且仅当

\[
b>0,\quad d\le a-b,\quad c-d+2\le l\le b-d+1.
\]

**证明：** 窗口中的出现是前缀所有出现的一个后缀。恰好两次等价于包含第二新的出现、排除第三新的出现，即 \(b-d+1\ge l\) 且 \(c-d+1<l\)。最近两次出现不重叠又等价于 \(d\le a-b\)。缺失第三次时 \(c=0\)，上述排除条件对合法左端点自动成立。故结论成立。∎

**引理二：** 对一个长度区间组，算法的至多两次区间加，恰好表示该组真实合格字符串数量截断到 \(2\) 后的贡献。

**证明：** 由引理一，允许的长度是 \([A,H]\)，每个长度对应一个等长、相邻平移一格的左端点区间。它们的并为 \(I_1\)。当区间数量和单个区间长度都至少为二时，覆盖次数至少为二的位置为 \(I_2\)；否则不存在二重覆盖。因此两个指示函数之和恰为 \(\min(2,f(l))\)。∎

**引理三：** 扫描完位置 \(r\) 后，每个状态记录的三元组，恰为其对应字符串在 \(s[1..r]\) 中最近三个出现的结束位置。

**证明：** 初始没有出现，三元组全零，结论成立。扫描到 \(r\) 时，恰好是 \(s[1..r]\) 的所有非空后缀新增一次出现；它们对应的状态恰好是 \(p_r\) 到根的后缀链接路径。算法对这些状态且仅对这些状态执行 \((a,b,c)\to(r,a,b)\)，所以由归纳法结论成立。∎

**引理四：** 对固定右端点 \(r\)，线段树中 \(G(l)=1\) 当且仅当 \(s[l..r]\) 是火警串。

**证明：** SAM 的所有非根状态将不同非空字符串划分为不重不漏的长度区间；重链分组进一步只是合并其中若干连续区间，不改变这一划分的完整性。由引理二、三，线段树保存的是各组真实合格字符串数量截断到 \(2\) 后的总和。所有真实贡献非负，因此截断后的总和等于 \(1\)，当且仅当真实总和等于 \(1\)。这正是火警串的定义。∎

**定理：** 算法输出正确。

**证明：** 对每个右端点 \(r\)，由引理四，算法加入答案的数量恰为以 \(r\) 为右端点的火警子串数。每个非空子串有唯一右端点，因此所有火警子串均被统计且只统计一次。∎

**复杂度与实现细节**

设 SAM 状态数为 \(M=O(n)\)。

- 建立 SAM、后缀链接树的重链信息：\(O(n)\)。代码按状态最长长度计数排序，自底向上计算子树大小，不使用深度可能为线性的递归。
- 重链前缀修改数：\(O(n\log n)\)。
- 由势能分析，访问和生成的组总数：\(O(n\log n)\)。
- 每组只带来常数次线段树区间加，每次 \(O(\log n)\)。

总时间复杂度为 **\(O(n\log^2 n)\)**，空间复杂度为 **\(O(n)\)**。算法完全确定，不使用哈希或随机化。

实现时注意：

1. 最近三个位置是**结束位置**，判断不重叠使用 \(d\le a-b\)。
2. 后缀链接树的根表示空串，不能加入分组。
3. 长度区间必须先截断为 \([A,\min(B,a-b)]\)。
4. 第二区间只有在 \(H>A\) 且 \(b-c\ge2\) 时存在，不能无条件加入。
5. 分组拆分、合并时，要删除旧贡献并加入新贡献。
6. 组链表节点数量始终不超过非根状态数，可以使用数组和空闲编号栈复用内存。
7. 建完 SAM 后不再需要字符转移，参考实现会释放转移表，以降低内存占用。
8. 答案最多为 \(n(n+1)/2\)，约 \(2\times10^{10}\)，必须使用 `long long`。

样例核对：

- `ababa`：仅三个长度为三的子串合格，答案为 \(3\)。
- `aaaa`：仅三个 `aa` 合格，答案为 \(3\)。
- `beep`：`ee`、`bee`、`eep`、`beep` 合格，答案为 \(4\)。
- `aabbab`：按子串长度一至六，合格数量依次为 \(0,2,4,0,1,1\)，总计 \(8\)。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

class SegmentTree {
    int n;
    vector<int>mn,cnt0,cnt1,lazy;

    void build(int p,int l,int r) {
        cnt0[p]=r-l+1;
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

    void push(int p) {
        if(lazy[p]!=0) {
            apply(p<<1,lazy[p]);
            apply(p<<1|1,lazy[p]);
            lazy[p]=0;
        }
    }

    void pull(int p) {
        int x=p<<1,y=x|1;
        int m=min(mn[x],mn[y]);
        mn[p]=m;
        cnt0[p]=cnt1[p]=0;
        if(mn[x]==m) {
            cnt0[p]+=cnt0[x];
            cnt1[p]+=cnt1[x];
        }
        else if(mn[x]==m+1) {
            cnt1[p]+=cnt0[x];
        }
        if(mn[y]==m) {
            cnt0[p]+=cnt0[y];
            cnt1[p]+=cnt1[y];
        }
        else if(mn[y]==m+1) {
            cnt1[p]+=cnt0[y];
        }
    }

    void ai(int p,int l,int r,int ql,int qr,int delta) {
        if(ql<=l && r<=qr) {
            apply(p,delta);
            return;
        }
        push(p);
        int mid=(l+r)>>1;
        if(ql<=mid) {
            ai(p<<1,l,mid,ql,qr,delta);
        }
        if(qr>mid) {
            ai(p<<1|1,mid+1,r,ql,qr,delta);
        }
        pull(p);
    }

  public:
    explicit SegmentTree(int n_)
        :n(n_),mn(4*n_+8,0),cnt0(4*n_+8,0),cnt1(4*n_+8,0),
          lazy(4*n_+8,0) {
        build(1,1,n);
    }

    void add(int l,int r,int delta) {
        l=max(l,1);
        r=min(r,n);
        if(l<=r) {
            ai(1,1,n,l,r,delta);
        }
    }

    int co() const {
        if(mn[1]==0) {
            return cnt1[1];
        }
        if(mn[1]==1) {
            return cnt0[1];
        }
        return 0;
    }
};

struct SAMState {
    array<int,26>next{};
    int link=0;
    int len=0;
};

struct Block {
    int r1=0;
    int a=0,b=0,c=0;
    int next=0;
};

int main() {

    string s;
    if(!((read(s)))) {
        return 0;
    }
    int n=(int)s.size();
    vector<int>ps(n+1);
    vector<int>fa,len1;
    int sum=1;

    // State 1 is the root; state 0 is the null state.
    {
        vector<SAMState>sam(2*n+5);
        int last=1;
        for(int i=1;i<=n;++i) {
            int ch=s[i-1]-'a';
            int cur=++sum;
            sam[cur].len=sam[last].len+1;
            int p=last;
            while(p && sam[p].next[ch]==0) {
                sam[p].next[ch]=cur;
                p=sam[p].link;
            }
            if(p==0) {
                sam[cur].link=1;
            }
            else {
                int q=sam[p].next[ch];
                if(sam[p].len+1==sam[q].len) {
                    sam[cur].link=q;
                }
                else {
                    int clone=++sum;
                    sam[clone]=sam[q];
                    sam[clone].len=sam[p].len+1;
                    while(p && sam[p].next[ch]==q) {
                        sam[p].next[ch]=clone;
                        p=sam[p].link;
                    }
                    sam[q].link=sam[cur].link=clone;
                }
            }
            last=cur;
            ps[i]=cur;
        }
        fa.resize(sum+1);
        len1.resize(sum+1);
        for(int v=1;v<=sum;++v) {
            fa[v]=sam[v].link;
            len1[v]=sam[v].len;
        }
    } // Release the SAM transition table.

    vector<int>subtree(sum+1,1),heavy(sum+1,0);
    {
        vector<int>count(n+1,0),order(sum);
        for(int v=1;v<=sum;++v) {
            ++count[len1[v]];
        }
        for(int i=1;i<=n;++i) {
            count[i]+=count[i-1];
        }
        for(int v=1;v<=sum;++v) {
            order[--count[len1[v]]]=v;
        }
        // A suffix-link parent has strictly smaller maximum length.
        for(int i=sum-1;i>0;--i) {
            int v=order[i];
            int p=fa[v];
            subtree[p]+=subtree[v];
            if(heavy[p]==0 || subtree[v]>subtree[heavy[p]]) {
                heavy[p]=v;
            }
        }
    }

    vector<int>top(sum+1),pos(sum+1);
    vector<int>lo(sum+1),hi(sum+1);
    vector<int>cs(sum+1),fb(sum+1,0);

    vector<Block>blocks(sum+5);
    vector<int>fi;
    fi.reserve(sum);
    int ub=0;
    auto ab=[&]() -> int {
        if(!fi.empty()) {
            int id=fi.back();
            fi.pop_back();
            return id;
        }
        return ++ub;
    };

    // Only contiguity within each heavy chain is needed.
    int timer=0;
    for(int head=1;head<=sum;++head) {
        if(head!=1 && heavy[fa[head]]==head) {
            continue;
        }
        int begin=timer+1;
        for(int v=head;v!=0;v=heavy[v]) {
            top[v]=head;
            pos[v]=++timer;
            lo[timer]=len1[fa[v]]+1;
            hi[timer]=len1[v];
        }
        if(head==1) {
            ++begin;// Exclude the empty string.
        }
        cs[head]=begin;
        if(begin<=timer) {
            int id=ab();
            blocks[id]={timer,0,0,0,0};
            fb[head]=id;
        }
    }

    SegmentTree seg(n);

    // Add or remove the capped contribution of one block.
    auto cc=[&](int lp,int rp,int a,int b,int c,int delta) {
        if(b==0) {
            return;
        }
        int A=lo[lp];
        int H=min(hi[rp],a-b);
        if(A>H) {
            return;
        }
        int l=c-H+2;
        int r=b-A+1;
        seg.add(l,r,delta);
        if(H>A && b-c>=2) {
            seg.add(l+1,r-1,delta);
        }
    };

    auto up=[&](int head,int ep,int timestamp) {
        int lp=cs[head];
        int oi=fb[head];
        int nh=0,nt=0;

        while(lp<=ep) {
            int id=oi;
            Block old=blocks[id];
            cc(lp,old.r1,old.a,old.b,old.c,-1);
            int pr=min(old.r1,ep);

            if(old.r1<=ep) {
                oi=old.next;
                fi.push_back(id);
            }
            else {
                // The unmodified suffix keeps this old block node.
                oi=id;
                cc(ep+1,old.r1,old.a,old.b,old.c,+1);
            }

            // New history is (timestamp, old.a, old.b).
            if(nt!=0 && blocks[nt].b==old.a && blocks[nt].c==old.b) {
                blocks[nt].r1=pr;
            }
            else {
                int z=ab();
                blocks[z]={pr,timestamp,old.a,old.b,0};
                if(nt!=0) {
                    blocks[nt].next=z;
                }
                else {
                    nh=z;
                }
                nt=z;
            }
            lp=pr+1;
        }

        blocks[nt].next=oi;
        fb[head]=nh;

        // Insert contributions after all equal adjacent new blocks merge.
        lp=cs[head];
        for(int id=nh;id!=oi;id=blocks[id].next) {
            const Block&b=blocks[id];
            cc(lp,b.r1,b.a,b.b,b.c,+1);
            lp=b.r1+1;
        }
    };

    ll ans=0;
    for(int r=1;r<=n;++r) {
        int v=ps[r];
        while(v!=1) {
            int head=top[v];
            up(head,pos[v],r);
            if(head==1) {
                break;
            }
            v=fa[head];
        }
        ans+=seg.co();
    }

    printf("%lld\n",ans);
    return 0;
}
```
