# A · 传送

本版 C++17 已编译通过，与原版核对了 2 组样例输出。

## 题意

给定一张有 $n$ 个结点、$m$ 条边的无向连通图，每条边的长度都是正整数。

VegiCat 和 VegiDog 分别从结点 $s_1$ 和 $s_2$ 出发。在任意时刻，他们都可以独立决定沿一条边移动，或者停在结点或边的内部。他们的移动速度均为 $0.5$，即不停顿地走完一条边需要该边长度的两倍时间。

他们可以在**任意时刻使用任意多次**传送能力：位于某条边内部的人会立刻传送到这条边上离自己最近的端点；若恰好位于中点，可以任选一个端点。传送不消耗时间，而且**每次发动都会同时作用于两个人**。位于结点的人保持原位。如果两个人都恰好在各自所在边的中点，他们可以独立选择传送到哪个端点。

对于每个有序结点对 $(i,j)$（$1\le i,j\le n$），求让 VegiCat 到达结点 $i$、VegiDog 到达结点 $j$ 所需的最短时间。

**时间限制：**4 秒。**空间限制：**1024 MB。

第一行包含两个整数 $n,m$（$2\le n\le400$，$1\le m\le n(n-1)/2$），分别表示结点数和边数。

接下来 $m$ 行，每行包含三个整数 $u,v,w$（$1\le u,v\le n$，$u\ne v$，$1\le w\le10^6$），表示一条连接 $u,v$、长度为 $w$ 的无向边。保证没有重边。

最后一行包含两个整数 $s_1,s_2$（$1\le s_1,s_2\le n$），表示两人的起点。

输出 $n$ 行，每行 $n$ 个非负整数。第 $i$ 行第 $j$ 个整数表示让 VegiCat 到达 $i$、VegiDog 到达 $j$ 所需的最短时间。可以证明答案总是非负整数。

## 题解

**一次传送的代价**

每次传送后两个人都在顶点上。设普通边长最短路为 $d(a,k)$，一个人从顶点 $a$ 出发，在下一次传送后到达 $i$ 的最小耗时为

$$
c(a,i)=\min_{ki\in E}\{2d(a,k)+w_{ki}\},\qquad c(a,a)=0.
$$

先走到 $k$，再走到边 $ki$ 的中点，立即传送到 $i$ 即可。到中点消耗的时间正好是边长。任何一次到达 $i$ 的传送都必须从某条邻边的靠近 $i$ 的半边发生，或此前已走到 $i$；因此这个下界可以达到。较早到达中点的人可以等待，使两个人的传送时刻同步。

于是在二元顶点状态 $(a,b)$ 上，到 $(i,j)$ 的一条边权为 $\max(c(a,i),c(b,j))$。最后一次步行到目标后补一次无影响的传送，也属于这个模型。连续两次传送之间没有其他传送，分段最优；反过来每条状态边都能实现，所以此图最短路就是答案。

**把四次方条边变成三次方次展开**

将每一行 $c(b,*)$ 从小到大排序。考虑边权由第一人的 $c(a,i)=w$ 决定的转移：固定目标 $i$ 后，第二人的所有合法目标正好是 $c(b,j)\le w$ 的一个前缀，整段候选距离都是 $D(a,b)+w$。再对称处理由第二人决定边权的情况，相等时重复覆盖无妨。

对每个“第一人目标 $i$、第二人起点 $b$”维护已展开前缀长度。所有候选按**到达时刻**从小到大出队。当前候选允许前缀长为 $k$ 时，只展开以前没展开过的部分：已经展开过的位置，必有一个到达时刻不大于当前时刻的候选覆盖它。因此删去重复展开不会丢失更短路。

每个前缀最多增长 $n$ 次，两个方向共 $2n^3$ 个元素。某个二元状态第一次被覆盖时，其距离已经最短，直接确定即可。

**先用上下界确定一部分状态**

允许一个人独立使用传送时，走过一条边至少花费该边长度，所以普通边权最短路给出下界 `L(i,j)=max(d(s1,i),d(s2,j))`。一次同步传送给出上界 `U(i,j)=max(c(s1,i),c(s2,j))`。如果二者相等，该状态的最短时间就已经确定。

先标记所有上下界相等的状态，再把它们作为已知精确距离的起点开启迭代器。每个距离都对应真实的从原起点出发的路径，因此这与原最短路问题等价。前缀扫描可以直接跳过这些目标；若所有状态都已确定，则直接输出。这个优化对直接边已构成度量的稠密图尤其关键。

**堆中也不能存三次方个候选**

每个确定的状态对两个方向各开一个迭代器，按对应 $c$ 行的升序产生候选。堆中只保存每个迭代器的下一个有效候选；出队后再推进。候选距离单调，且在加入堆前可以跳过已被完整覆盖的前缀。

状态被首次确定时立即开启它的两个迭代器，无需另存状态事件。这样最多同时存在 $2n^2$ 个迭代器候选。Radix Heap 对非负整数键按位分桶，适合这些单调插入的键。

**实现中的性能要点**

原实现通过小规模对拍，但在 QOJ 正式评测中超时。修订版将每一行排好序的代价单独缓存，并按“另一个人的起点、当前目标”连续存储前缀状态；更关键的是，在安排候选事件之前，继续越过前缀中答案已经确定的目标状态。确定状态的答案不会再改变，跳过它们不会损失任何更短路；这样不必再为仅覆盖已确定目标的候选入堆。每个前缀指针仍只会向前，扫描总量保持三次方。

**正确性与复杂度**

单次传送建模证明状态图等价。全局时刻顺序保证前缀删除只删除已有不劣候选的边；迭代器按边权递增产生候选，保证堆仍能取得所有剩余候选中最早的一个。因此首次覆盖距离正确，所有输出都是状态图最短路。

Floyd 和预处理为 $O(n^3)$。迭代器扫描与前缀展开为 $O(n^3)$，Radix Heap 给出 $O(n^3\log U)$ 的整数键上界，空间 $O(n^2)$；$U$ 是键的上界。这里无需开四维数组。边权上限下所有答案不超过 $798000000$，暂存候选也在 32 位无符号整数范围内。

## 代码

```cpp
#include<bits/stdc++.h>
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O3")
#endif
using namespace std;
using u32=uint32_t;
struct RadixHeap {
    array<vector<pair<u32,u32>>,33>bucket;
    u32 last=0;
    size_t count=0;
    static int index(u32 x) {
        return x?32-__builtin_clz(x):0;
    }
    void push(u32 key,u32 val) {
        assert(key>=last);
        bucket[index(key^last)].emplace_back(key,val);
        ++count;
    }
    pair<u32,u32>pop() {
        if(bucket[0].empty()) {
            int i=1;
            while(bucket[i].empty()) {
                ++i;
            }
            last=numeric_limits<u32>::max();
            for(auto entry:bucket[i]) {
                last=min(last,entry.first);
            }
            for(auto entry:bucket[i]) {
                bucket[index(entry.first^last)].push_back(entry);
            }
            bucket[i].clear();
        }
        auto ans=bucket[0].back();
        bucket[0].pop_back();
        --count;
        return ans;
    }
};
int main() {

    int n,m;
    scanf("%d%d",&n,&m);
    const int INF=1000000000;
    vector<vector<int>>edge(n,vector<int>(n,INF)),dis=edge;
    for(int i=0;i<n;++i) {
        dis[i][i]=0;
    }
    for(int t=0;t<m;++t) {
        int u,v,w;
        scanf("%d%d%d",&u,&v,&w);
        --u;
        --v;
        edge[u][v]=edge[v][u]=dis[u][v]=dis[v][u]=w;
    }
    int s1,s2;
    scanf("%d%d",&s1,&s2);
    --s1;
    --s2;
    for(int k=0;k<n;++k) {
        for(int i=0;i<n;++i) {
            int base=dis[i][k];
            int*row=dis[i].data(),*via=dis[k].data();
            for(int j=0;j<n;++j) {
                row[j]=min(row[j],base+via[j]);
            }
        }
    }
    vector<vector<int>>cost(n,vector<int>(n,INF)),order(n,vector<int>(n));
    for(int a=0;a<n;++a) {
        cost[a][a]=0;
        for(int k=0;k<n;++k) {
            int base=2*dis[a][k];
            int*row=cost[a].data(),*weights=edge[k].data();
            for(int i=0;i<n;++i) {
                row[i]=min(row[i],base+weights[i]);
            }
        }
        iota(order[a].begin(),order[a].end(),0);
        sort(order[a].begin(),order[a].end(),
             [&](int i,int j) { return cost[a][i]<cost[a][j];});
    }
    int states=n*n;
    const u32 UNREACHED=numeric_limits<u32>::max();
    vector<u32>ans(states,UNREACHED);
    vector<array<int,2>>done(states),cursor(states);
    vector<vector<int>>sc(n,vector<int>(n));
    for(int i=0;i<n;++i) {
        for(int j=0;j<n;++j) {
            sc[i][j]=cost[i][order[i][j]];
        }
    }
    RadixHeap heap;
    vector<int>rr(n,n),rc(n,n);
    int dis1=0;
    // Each person needs at least its ordinary shortest-path distance.
    // A single synchronized teleport gives a matching upper bound in many
    // states.
    for(int i=0;i<n;++i) {
        for(int j=0;j<n;++j) {
            int lower=max(dis[s1][i],dis[s2][j]);
            int upper=max(cost[s1][i],cost[s2][j]);
            if(lower==upper) {
                ans[i*n+j]=lower;
                ++dis1;
                --rr[i];
                --rc[j];
            }
        }
    }
    auto schedule=[&](int state,int axis) {
        int a=state/n,b=state%n;
        int origin=axis==0?a:b,other=axis==0?b:a;
        int&p=cursor[state][axis];
        while(p<n) {
            int tar=order[origin][p],val1=sc[origin][p];
            if((axis==0?rr[tar]:rc[tar])==0) {
                ++p;
                continue;
            }
            int&covered=done[other*n+tar][axis];
            while(covered<n) {
                int des=order[other][covered];
                int next=axis==0?tar*n+des:des*n+tar;
                if(ans[next]==UNREACHED) {
                    break;
                }
                ++covered;
            }
            if(covered<n && sc[other][covered]<=val1) {
                heap.push(ans[state]+u32(val1),states+2*state+axis);
                return;
            }
            ++p;
        }
    };
    if(dis1<states) {
        for(int state=0;state<states;++state) {
            if(ans[state]!=UNREACHED) {
                schedule(state,0);
                schedule(state,1);
            }
        }
    }
    while(heap.count && dis1<states) {
        auto [time,id]=heap.pop();
        int encoded=int(id)-states,state=encoded/2,axis=encoded%2;
        int a=state/n,b=state%n;
        int origin=axis==0?a:b,other=axis==0?b:a;
        int tar=order[origin][cursor[state][axis]],
            val1=sc[origin][cursor[state][axis]];
        int&covered=done[other*n+tar][axis];
        while(covered<n && sc[other][covered]<=val1) {
            int des=order[other][covered++];
            int next=axis==0?tar*n+des:des*n+tar;
            if(ans[next]==UNREACHED) {
                ans[next]=time;
                ++dis1;
                --rr[next/n];
                --rc[next%n];
                schedule(next,0);
                schedule(next,1);
            }
        }
        ++cursor[state][axis];
        schedule(state,axis);
    }
    for(int i=0;i<n;++i) {
        for(int j=0;j<n;++j) {
            printf("%u%c",ans[i*n+j],(j+1==n?'\n':' '));
        }
    }
}
```
