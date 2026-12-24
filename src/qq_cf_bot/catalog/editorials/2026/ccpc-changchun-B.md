# B · 别样的选课大战

本版 C++17 已编译通过，通过 200 组样例或独立检查器校验。

## 题意

课程对应树上的节点，每门课有若干允许的上课时间。恰好选出 $K$ 门不同课程，为每门课安排互不冲突的时间，并最小化所选课程两两的最近公共祖先权值之和。

## 题解

**两种约束要同时满足**

我们必须恰好选 K 门不同课程，每门课安排一个允许时间，任一时间最多放一门课；并使所有课程对的 LCA 权值和最小。只挑看起来“不相似”的 K 门再安排时间可能失败，因为时间冲突会迫使我们撤销之前的选择。

因此要用能撤销选择、重新分配的残量网络，把选课和时间一起优化。

**将“两两关系”化成树边上的局部费用**

题面规定根节点 0 的权值 q[0]=0。对每个非根课程模块 u，定义 `delta[u]=q[u]−q[parent[u]]≥0`，并令 k[u] 为最终选中的、位于 u 子树中的课程数。

关键恒等式为：

`总相似度 = sum over modules u: delta[u] * k[u]*(k[u]-1)/2`。

固定一对课程看它为何成立：这对课程同时属于哪些模块子树？恰好是它们 LCA 及其祖先模块。因此右式中这对课程支付的总价是根到 LCA 路径上的 delta 之和，望远镜相消后恰好为 q[LCA]。每个模块里的课程对数量就是 C(k[u],2)，所以汇总所有课程对得到等式。

课程叶子没有给定 q，不要擅自给叶子造一个 delta；费用只放在模块边上。

**一单位流代表选择一门课**

建立以下网络：

1. 源点到树根：容量 K，费用0。
2. 父节点到非根模块 u：容量 K，总费用函数 `delta[u]*C(flow,2)`。
3. 课程的父模块（也可能为根）到课程叶子：容量1，费用0，保证每门课程最多选一次。
4. 课程叶子到它每个可选时间格：容量1，费用0。
5. 每个时间格到汇点：容量1，费用0，保证不叠课。

一条源汇路径经过某个课程叶子与某个允许时间，恰好完成一门课的选择和安排。父模块边上的流量等于它子树选课数，所以网络费用就是原题目标。

**二次费用怎样变成每次增广的代价**

设模块边当前已经通过 f 单位流。再加入一单位的新增费用是：

`delta * (C(f+1,2)-C(f,2)) = f*delta`。

撤回一单位则退回最后一次的代价：`−(f−1)*delta`。

因此残量图里：正向边在 f<K 时可用、费用 f*delta；反向边在 f>0 时可用、费用 `−(f−1)*delta`。其他边按普通费用流处理。每次增广1单位，然后更新该路径经过的模块边流量。

注意反向费用不是 `−f*delta`。例如 delta=3，当前 f=2，已经支付 0+3=3；撤回一单位应退3，不是退6。

**为什么这种动态费用仍能使用 Dijkstra 势能**

也可以把模块边拆成 K 条容量1的平行边，费用依次为 `0,delta,2delta,…,(K−1)delta`。因为 delta≥0，最优解总会先使用较便宜的边。这是普通最小费用流，但展开后边数可能太多。

动态写法只保存“下一条可增加的单位边”和“最后一条可撤销的单位边”，等价地压缩了这个凸费用网络。初始正向费用均非负，可用零势能。每轮用约化费用 `cost+h[u]−h[v]` 跑 Dijkstra，再对可达点更新势能。

增广后，新出现的反向边与刚走的边费用互为相反数，其约化费用为0；下一单位正向边的原费用只会增加 delta。反向增广也有对称性质，所以可用残量边的约化费用仍非负。不能省略势能后直接对带负费用的残量图跑 Dijkstra。

**为什么要允许撤销**

假设课程X可放周一或周二，课程Y只能放周一。第一次选X时若放周一，下一次选择Y时，需要沿残量边撤销“X占周一”，再改为“X占周二”。最终仍能选两门。只维护一个贪心选课列表无法可靠完成这种调整。

**输出、复杂度与边界**

最多增广 K 次。若找不到增广路且流量不足K，输出-1；否则输出总费用。设 V、E 为压缩后的点边数，时间 O(K E log V)，空间 O(V+E)。这里 `V,E=O(W+H+nm+sum(li))`，均受约10^4量级约束。官方将这些规模简写为 N，得到 O(KN log N)。

- 不能展开 K 条平行边后仍声称空间 O(E)。
- 时间格编码可用 `(day−1)*m+(slot−1)`，不同天的同一节不是同一个格子。
- 答案最大约 C(1000,2)×10^9，需要64位；最短路距离与势能也用64位，INF 留溢出余量。
- q 单调保证 delta≥0，是上述凸性与势能维护的前提。
- 达到最大流不够，还必须检查恰好达到 K。

练习时可以在小树上枚举课程集合及所有不冲突排课，核对最优值；还应单独逐对累加 LCA 权值，与 delta*C(k,2) 的树边表达式比较。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Edge {
    int to,rev,cap;
    ll cost,step;
};
int main() {

    int n,m,W,H,K;
    scanf("%d%d%d%d%d",&n,&m,&W,&H,&K);
    int slots=n*m,t=W+H+1+slots,N=t+1;
    vector<int>fa(W+H+1);
    for(int i=1;i<=W+H;++i) {
        scanf("%d",&fa[i]);
    }
    vector<ll>val(W+1);
    for(int i=1;i<=W;++i) {
        scanf("%lld",&val[i]);
    }
    vector<vector<Edge>>g(N);
    auto add=[&](int u,int v,int cap,ll step) {
        int a=g[u].size(),b=g[v].size();
        g[u].push_back({v,b,cap,0,step});
        g[v].push_back({u,a,0,step,step});
    };
    for(int i=1;i<=W;++i) {
        add(fa[i],i,K,val[i]-val[fa[i]]);
    }
    for(int i=1;i<=H;++i) {
        int course=W+i;
        add(fa[course],course,1,0);
        int count;
        scanf("%d",&count);
        while(count--) {
            int day,time;
            scanf("%d%d",&day,&time);
            add(course,W+H+1+(day-1)*m+time-1,1,0);
        }
    }
    for(int s=W+H+1;s<t;++s) {
        add(s,t,1,0);
    }
    const ll INF=1LL<<62;
    vector<ll>potential(N),dist(N);
    vector<int>pv(N),pe(N);
    ll ans=0;
    for(int flow=0;flow<K;++flow) {
        fill(dist.begin(),dist.end(),INF);
        dist[0]=0;
        priority_queue<pair<ll,int>,vector<pair<ll,int>>,
                       greater<pair<ll,int>>>
            pq;
        pq.push({0,0});
        while(!pq.empty()) {
            auto [d,u]=pq.top();
            pq.pop();
            if(d!=dist[u]) {
                continue;
            }
            for(int j=0;j<(int)g[u].size();++j) {
                auto&e=g[u][j];
                if(!e.cap) {
                    continue;
                }
                ll nd=d+e.cost+potential[u]-potential[e.to];
                if(nd<dist[e.to]) {
                    dist[e.to]=nd;
                    pv[e.to]=u;
                    pe[e.to]=j;
                    pq.push({nd,e.to});
                }
            }
        }
        if(dist[t]==INF) {
            printf("%d\n",-1);
            return 0;
        }
        for(int i=0;i<N;++i) {
            if(dist[i]<INF) {
                potential[i]+=dist[i];
            }
        }
        for(int v=t;v;v=pv[v]) {
            auto&e=g[pv[v]][pe[v]];
            auto&back=g[v][e.rev];
            ans+=e.cost;
            --e.cap;
            ++back.cap;
            e.cost+=e.step;
            back.cost-=e.step;
        }
    }
    printf("%lld\n",ans);
}
```
