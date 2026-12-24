# L · Lucid Traveler：免费拆块，再用连通性比较恢复环序

本版 C++17 已编译通过。

## 题意

恢复一个有 $n$ 个点的无向简单连通边仙人掌，即每条边至多属于一个简单环。

记询问为 $Q(x,y;S)$：删除点集 $S$ 及其关联边后，询问未被删除的不同顶点 $x,y$ 是否连通。返回连通为 1，否则为 0。

一次询问的费用为 $\max(|S|-1,0)$。每组必须同时满足：

- 询问次数不超过 $3n^2$；
- 总费用不超过 $n\lfloor\log_2 n\rfloor+2n$。

其中 $2\le n\le128$。交互器可以自适应，最终输出必须对所有仍与已有回答一致的仙人掌都正确。

下面的算法只使用删除一个点或两个点的询问，分别费用为 0 和 1。

## 题解

**核心推导**

**仙人掌的块—点树**

把每条桥视为一个大小为 2 的块，每个简单环视为一个环块。

构造一棵二分树：一侧是原图顶点，另一侧是块；若顶点属于某个块，就在两者之间连边。这就是本题使用的块—点树。

设块数为 $b$。树有 $n+b$ 个节点，因此

$$
\sum_B |B|=n+b-1,
\qquad
\sum_B(|B|-1)=n-1.
$$

每个块至少有两个顶点，所以 $b\le n-1$。

再令 $c_v$ 表示 $G-v$ 的连通分量数。删除顶点 $v$ 后，其关联的每个块分别对应一个连通分量，故 $c_v$ 等于顶点 $v$ 在块—点树中的度数。于是

$$
\sum_v c_v=n+b-1\le2n-2.
$$

这两个恒等式分别用于限制付费询问和免费询问的数量。

**免费求出每个 G-v 的连通分量**

固定被删除的顶点 $v$，维护当前已经发现的各个连通分量的代表点。

依次处理所有 $u\ne v$：

- 对每个已有代表点 $r$，询问 $Q(u,r;\{v\})$。
- 若得到 1，就把 $u$ 放入该代表点所在的分量。
- 若所有回答都是 0，就新建一个分量，并以 $u$ 为代表点。

所有询问只删除一个点，费用均为 0。记录分量编号为 $\operatorname{comp}_v(u)$。

这里不能对每个 $v$ 无脑询问所有点对；代表点分类配合 $\sum_v c_v\le2n-2$，才能保证总询问数为二次量级。

**从单点删除信息恢复所有块**

对于不同顶点 $x,y$，定义

$$
R(x,y)\iff
\forall v\notin\{x,y\},\quad
\operatorname{comp}_v(x)=\operatorname{comp}_v(y).
$$

也就是：不存在第三个顶点能把 $x,y$ 分开。另定义 $R(x,x)$ 为真。

在仙人掌中：

> $R(x,y)$ 成立，当且仅当 $x,y$ 属于同一个块。

原因如下：

- 若二者是一条桥的两个端点，它们直接相邻，删除其他点不能分开它们。
- 若二者在同一个环上，两条环上路径内部不相交，删除一个其他点仍至少保留一条路径。
- 若二者没有共同块，则块—点树中连接二者的路径包含一个不同于二者的原图顶点；删除它就能分开二者。

现在枚举满足 $R(x,y)$ 的点对。它们所在的唯一块恰好是

$$
B=\{x,y\}\cup
\{z\notin\{x,y\}:R(x,z)\land R(y,z)\}.
$$

为什么不会混入其他块的点？设 $z$ 不在这个块中，它通往该块的所有路径都要经过同一个附着顶点。这个附着顶点必然能把 $z$ 与 $x,y$ 中至少一个分开。

实现时，每找到一个块，就标记块内所有点对已经处理，避免重复生成同一个块。

大小为 2 的块就是桥，可以直接加入答案。接下来只需恢复每个环块的环序。

**删除一个环点，把问题变成路径排序**

考虑一个大小为 $k\ge3$ 的环块 $B$，任取 $a\in B$。

删除 $a$ 后，$B\setminus\{a\}$ 构成一条路径 $P$。环外各部分只能通过单个环上顶点附着，不能提供连接不同环上顶点的绕路。因此，只要询问端点都在这个块内，删除 $a$ 后的连通性就等同于路径 $P$ 上的连通性。

我们首先找出 $P$ 的一个端点，再对剩余顶点排序。

**用 k-3 次询问找到路径端点**

在 $B\setminus\{a\}$ 中选两个不同顶点：固定参考点 $q$，并令候选端点为 $r$。

扫描其余每个顶点 $x$，询问

$$
Q(q,x;\{a,r\}).
$$

若回答为 0，就令 $r=x$。

在路径上，回答为 0 当且仅当当前 $r$ 严格位于 $q$ 与 $x$ 之间。因此，每次更新都会沿着相对于 $q$ 的同一个方向，把候选点移得更远；位于另一方向的点不会触发更新。

扫描完成后，$r$ 是初始候选方向上最远的顶点，也就是路径的一个端点。

路径共有 $k-1$ 个顶点，排除初始的 $q,r$，恰好需要 $k-3$ 次询问。

**用连通性作为比较器，归并排序**

现在 $r$ 是路径端点。对任意不同的

$$
u,v\in B\setminus\{a,r\},
$$

询问

$$
Q(r,u;\{a,v\}).
$$

- 返回 1：从 $r$ 出发先遇到 $u$，再遇到 $v$。
- 返回 0：从 $r$ 出发先遇到 $v$，再遇到 $u$。

即

$$
Q(r,u;\{a,v\})=1
\iff
\operatorname{dist}_P(r,u)<\operatorname{dist}_P(r,v).
$$

因此可以用这个比较器，对其余 $k-2$ 个顶点进行归并排序。

若排出的路径顺序为

$$
r,v_1,v_2,\ldots,v_{k-2},
$$

则环边就是

$$
a-r-v_1-v_2-\cdots-v_{k-2}-a.
$$

必须使用具有明确最坏比较次数上界的排序。代码手写平衡归并排序，而不依赖 `std::sort` 的具体比较次数。

**询问与费用的严格预算**

令 $L=\lfloor\log_2 n\rfloor$。

**免费询问的数量**

固定删除 $v$。第一个剩余顶点直接成为代表点，不需要询问；其余 $n-2$ 个顶点，每个至多与最终的 $c_v$ 个代表点比较。

所以免费询问总数 $F$ 满足

$$
F\le(n-2)\sum_v c_v
\le2(n-1)(n-2).
$$

**付费询问与总费用**

对一个大小为 $k$ 的环块，令 $p=k-2\ge1$。

- 找端点需要 $p-1$ 次询问。
- 平衡归并排序 $p$ 个元素至多进行 $p\lceil\log_2 p\rceil$ 次比较。

每次询问删除两个点，费用恰好为 1。由于 $\lceil\log_2 p\rceil\le L+1$，该块的付费询问数满足

$$
q_B\le(p-1)+p\lceil\log_2 p\rceil
\le p(L+2)-1
\le(k-1)(L+2).
$$

只对环块求和，并利用所有块的大小恒等式，得到总付费询问数 $P$：

$$
P\le(L+2)\sum_{B\text{ 为环块}}(|B|-1)
\le(n-1)(L+2)
\le nL+2n.
$$

这也正是总费用的上界，满足题目限制。

**总询问次数**

对所有 $n\ge2$，都有 $L\le n-1$。因此

$$
\begin{aligned}
F+P
&\le2(n-1)(n-2)+(n-1)(L+2)\\
&\le2(n-1)(n-2)+(n-1)(n+1)\\
&=3(n-1)^2<3n^2.
\end{aligned}
$$

免费询问也全部计入了次数限制，两项预算同时成立。

**正确性证明**

**引理一：代表点分类得到真实的删点连通分量**

固定删除 $v$。处理顶点 $u$ 时，如果它与某个代表点连通，就属于该代表点所在的分量；如果它与所有代表点都不连通，就属于一个尚未发现的分量。归纳可知，最终分量编号恰好描述 $G-v$ 的所有连通分量。

**引理二：算法恢复的块集合准确无误**

由引理一，关系 $R$ 准确描述两个顶点能否被第三个顶点分开。根据块—点树，同一块中的两点不能被第三点分开，不同块且没有共同块的两点必然能被某个中间顶点分开。

所以 $R(x,y)$ 等价于二者有共同块。对于满足关系的点对，二者及其在关系 $R$ 中的公共邻点，恰好构成它们所在的唯一块。标记块内点对只会避免重复，不会漏掉其他块。因此所有桥块和环块都被准确恢复。

**引理三：环块的端点寻找过程正确**

删除固定顶点 $a$ 后，环块变成路径，环外部分无法绕过路径上的被删顶点。

固定参考点 $q$。候选 $r$ 始终位于初始候选相对于 $q$ 的同一方向，且是已处理顶点中该方向最远的点：新点更远时，删除 $r$ 会分开 $q,x$，于是更新；其他情况不更新。扫描所有顶点后，候选为该方向的路径端点。

**引理四：算法正确恢复每个环块的全部边**

由引理三，$r$ 是路径端点。因此删除路径顶点 $v$ 后，$r$ 与 $u$ 连通，当且仅当 $u$ 位于 $v$ 之前。比较器准确对应从 $r$ 出发的路径顺序，归并排序得到完整路径。再把路径两端与 $a$ 相连，恰好恢复原环的全部边。

**定理：最终报告对所有仍一致的仙人掌均正确**

任取一个与本轮全部询问回答一致的仙人掌 $G^*$。将所有回答视为来自这个固定的 $G^*$，引理一至四保证算法输出恰好为 $G^*$ 的边集。

这个论证适用于每一个仍一致的 $G^*$，而算法根据相同回答只会输出同一个结果。因此最终报告对所有仍一致的图均正确，满足自适应交互器的要求。

**复杂度**

- 本地计算时间：$O(n^3)$，主要用于从所有删点分量计算关系 $R$。
- 空间：$O(n^2)$，用于分量编号、关系矩阵和已处理标记。
- 询问次数：严格小于 $3n^2$。
- 总费用：不超过 $(n-1)(\lfloor\log_2 n\rfloor+2)$，从而不超过题目给定上限。

**交互实现**

1. 读取测试组数，每组读取 $n$。
2. 每次输出 `? x y k s1 ... sk` 后立即刷新，再读取 0 或 1。
3. 如果读取失败或收到非 0/1 的响应，立即结束程序。
4. 最后输出 `! m` 和全部边，并刷新。
5. 报告后直接读取下一组的 $n$，不读取额外确认。

代码只通过合法询问获取图的信息，不读取隐藏边集。

**边界与易错点**

- **n=2**：每次删点只剩一个顶点，分类无需询问；唯一的块直接给出唯一边。
- **三角形**：删除一个点后只剩两个路径顶点，找端点与排序都无需询问，直接恢复三条边。
- 实际出现删除两个点的询问时，所在环至少有四个点，因此一定满足 $|S|\le n-2$。
- 环块外部的顶点不必删除；块—点树保证它们不能提供跨越环上不同顶点的绕路。
- 环可以共用割点，但不同块不会共用一条边，因此逐块输出不会产生重复边。
- 比较器中的两个待比较顶点必须不同，且都不等于已选的路径端点和被固定删除的环点。
- 费用为零不代表不计询问次数；免费分类部分也必须单独证明次数上界。
- 使用关闭同步、解除绑定的输入输出时，必须显式刷新每一次询问。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;

int ask(int x,int y,initializer_list<int>removed) {
    printf("? %d %d %d",x+1,y+1,(int)(removed.size()));
    for(int v:removed) {
        printf(" %d",v+1);
    }
    (printf("\n"),fflush(stdout));

    int ans;
    if(!((scanf("%d",&ans)==1))) {
        exit(0);
    }
    if(ans!=0 && ans!=1) {
        exit(0);
    }
    return ans;
}

int main() {

    int T;
    if(!((scanf("%d",&T)==1))) {
        return 0;
    }

    while(T--) {
        int n;
        if(!((scanf("%d",&n)==1))) {
            return 0;
        }

        // component[deleted][u]: component ID of u in G-deleted.
        vector<vector<int>>bel(n,vector<int>(n,-1));
        for(int deleted=0;deleted<n;++deleted) {
            vector<int>rep;
            for(int u=0;u<n;++u) {
                if(u==deleted) {
                    continue;
                }

                int id=-1;
                for(int j=0;j<(int)rep.size();++j) {
                    if(ask(u,rep[j],{deleted})==1) {
                        id=j;
                        break;
                    }
                }
                if(id==-1) {
                    id=(int)rep.size();
                    rep.push_back(u);
                }
                bel[deleted][u]=id;
            }
        }

        // same[x][y] is true iff x and y belong to a common block.
        vector<vector<unsigned char>>same(n,vector<unsigned char>(n,1));
        for(int x=0;x<n;++x) {
            for(int y=x+1;y<n;++y) {
                bool ok=true;
                for(int deleted=0;deleted<n;++deleted) {
                    if(deleted==x || deleted==y) {
                        continue;
                    }
                    if(bel[deleted][x]!=bel[deleted][y]) {
                        ok=false;
                        break;
                    }
                }
                same[x][y]=same[y][x]=ok;
            }
        }

        vector<vector<unsigned char>>covered(n,vector<unsigned char>(n,0));
        vector<vector<int>>blocks;
        for(int x=0;x<n;++x) {
            for(int y=x+1;y<n;++y) {
                if(!same[x][y] || covered[x][y]) {
                    continue;
                }

                vector<int>block;
                for(int z=0;z<n;++z) {
                    if(z==x || z==y || (same[x][z] && same[y][z])) {
                        block.push_back(z);
                    }
                }
                for(int i=0;i<(int)block.size();++i) {
                    for(int j=i+1;j<(int)block.size();++j) {
                        int u=block[i],v=block[j];
                        covered[u][v]=covered[v][u]=1;
                    }
                }
                blocks.push_back(move(block));
            }
        }

        vector<pair<int,int>>edges;
        auto ae=[&](int u,int v) {
            if(u>v) {
                swap(u,v);
            }
            edges.emplace_back(u,v);
        };

        for(const vector<int>&block:blocks) {
            int k=(int)block.size();
            if(k==2) {
                ae(block[0],block[1]);
                continue;
            }

            const int anchor=block[0];
            const int reference=block[1];
            int endpoint=block[2];

            // Find an endpoint of the path obtained by deleting anchor.
            for(int i=3;i<k;++i) {
                int x=block[i];
                if(ask(reference,x,{anchor,endpoint})==0) {
                    endpoint=x;
                }
            }

            vector<int>order;
            for(int v:block) {
                if(v!=anchor && v!=endpoint) {
                    order.push_back(v);
                }
            }
            vector<int>temporary(order.size());

            // Sort by distance from endpoint along the remaining path.
            auto ms=[&](auto && self,int l,int r) -> void {
                if(r-l<=1) {
                    return;
                }
                int middle=(l+r)/2;
                self(self,l,middle);
                self(self,middle,r);

                int i=l,j=middle,pos=l;
                while(i<middle && j<r) {
                    if(ask(endpoint,order[i],{anchor,order[j]})==1) {
                        temporary[pos++]=order[i++];
                    }
                    else {
                        temporary[pos++]=order[j++];
                    }
                }
                while(i<middle) {
                    temporary[pos++]=order[i++];
                }
                while(j<r) {
                    temporary[pos++]=order[j++];
                }
                for(int t=l;t<r;++t) {
                    order[t]=temporary[t];
                }
            };
            ms(ms,0,(int)order.size());

            ae(anchor,endpoint);
            int pre=endpoint;
            for(int v:order) {
                ae(pre,v);
                pre=v;
            }
            ae(pre,anchor);
        }

        sort(edges.begin(),edges.end());
        printf("! %d\n",(int)(edges.size()));
        for(auto [u,v]:edges) {
            printf("%d %d\n",u+1,v+1);
        }
        fflush(stdout);
        // No acknowledgement is read after the final report.
    }
    return 0;
}
```
