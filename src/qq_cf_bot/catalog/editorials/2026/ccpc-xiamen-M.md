# M · 玫瑰窗

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 301 组样例或独立检查器校验。

## 题意

给定至多 $20\times 20$ 的网格，`#` 是障碍，其余格子可能是红标记 `r`、蓝标记 `b` 或空格 `.`。

需要将全部可用格子划分成若干个区域，使每个区域：

- 四连通；
- 恰好包含一个红标记和一个蓝标记。

判断无解、唯一解或多解，并在有解时输出一种划分；多解时输出两种真正不同的划分。仅改变区域编号不算不同。

所有测试数据的网格面积总和不超过 $400$。

## 题解

**核心观察与推导**

**建图，并先检查连通分量**

将每个可用格子视为顶点，四方向相邻的两个可用格子之间连一条无向边，得到图 $G$。

记可用格子数为 $N$，无向边数为 $E$。网格图满足 $E=O(N)$。

一个区域不可能跨越图的连通分量。因此，每个连通分量都必须满足：

- 红标记数等于蓝标记数；
- 红标记数至少为 1。

否则立即无解。第二条也不能省略：一个完全没有标记的独立连通块无法归入任何合法区域。

不过，这些条件并不充分。例如一行 `rrbb` 的红蓝数量相等，但最左侧红点想连接到任意蓝点，都必须经过另一个红点，因此仍然无解。

**合法划分的骨架是点不相交的红蓝路径**

假设已经有一种合法划分。在每个区域内，取一条从该区域红点到蓝点的简单路径。

这些路径满足：

- 每条路径连接一个红点和一个蓝点；
- 路径之间不共享顶点；
- 全部红点、蓝点都被使用；
- 路径内部没有其他标记。

反过来，假设找到了这样的路径。先把每条路径当成一个区域骨架，再将所有路径上的顶点一起放入 BFS 队列：

- 每次从已分配顶点扩展到未分配顶点；
- 新顶点加入前驱所在的区域。

每个原连通分量至少有一条路径，所以所有顶点最终都能被分配。每次加入的顶点都与原区域相邻，连通性不会被破坏；而所有标记已经在路径上，剩余顶点都是空格，也不会增加标记数量。

因此，**寻找合法划分可以转化为寻找覆盖全部标记的点不相交红蓝路径。**

**用点拆分最大流寻找路径**

对每个顶点 $v$ 建立入点 $v_{in}$ 和出点 $v_{out}$，添加容量为 1 的边：

$$v_{in}\to v_{out}.$$

这限制了每个格子至多被一条路径使用。

另外：

- 源点 $S$ 向每个红点的入点连容量为 1 的边；
- 每个蓝点的出点向汇点 $T$ 连容量为 1 的边；
- 对相邻顶点 $u,v$，添加对应的移动边，容量也为 1。

我们可以直接禁止进入红点、离开蓝点的移动边。因为一条合法红蓝路径不会把其他标记作为内部顶点，这样做不会损失任何合法方案。

设红点总数为 $k$。若最大流小于 $k$，无解；否则由整数流提取出 $k$ 条点不相交的红蓝路径，再通过多源 BFS 得到一种完整划分 $P$。

注意：**不能把不同的流、不同的红蓝路径直接当成不同的划分。** 同一个区域内部可能有很多条红蓝路径，但整个区域集合完全相同。

下面需要直接针对“区域划分是否不同”进行判断。

**不同划分一定会消除当前划分的某条边界**

固定已经找到的一种合法划分 $P$。

考虑另一种合法划分 $Q$。若 $Q$ 中没有任何区域跨越 $P$ 的边界，那么由区域的连通性，$Q$ 的每个区域都完全包含于 $P$ 的某个区域中，也就是说 $Q$ 是 $P$ 的细化。

然而，$P$ 的每个区域只有一个红点，而 $Q$ 的每个区域也必须有一个红点。因此，$P$ 的一个区域不可能被细分成两个或更多个合法区域。

所以此时只能有 $P=Q$。

取逆否命题，得到关键结论：

> 只要存在另一种不同的合法划分，就一定存在一条相邻边 $uv$，使得 $u,v$ 在当前划分 $P$ 中属于不同区域，但在另一种划分中属于同一区域。

因此只需枚举当前划分的跨区域相邻边，检查能否强制其两端同区。

**如何强制两个相邻格子同区？缩点**

对枚举到的边 $uv$，将 $u,v$ 缩成一个超级点。

因为 $u,v$ 原本相邻，将它们视为一个不可拆开的整体，正好表达了“两者必须属于同一区域”。

缩点后有三类情况。

#### 情况一：两个标记颜色相同

若超级点包含两个红标记或两个蓝标记，则任何包含它的区域都不合法，直接判定本次尝试失败。

#### 情况二：超级点至多包含一个标记

将其视为普通顶点即可：

- 没有标记时，是空点；
- 有一个红标记时，是红点；
- 有一个蓝标记时，是蓝点。

继续使用点拆分最大流。

#### 情况三：超级点同时包含一个红标记和一个蓝标记

这意味着它已经构成了一个完整区域的骨架。

此时不能把它作为普通红点、蓝点参与路径匹配。正确做法是：

1. 将该超级点作为一个单独的区域种子；
2. 在最大流网络中删除这个点，其他红蓝路径不能经过它；
3. 对剩下的红蓝标记运行最大流；
4. 最大流成功后，将该超级点和全部红蓝路径一起作为多源 BFS 的初始区域。

这个完整区域仍然可以在 BFS 阶段吸收空格，但不会再包含其他标记。

缩点不会改变原图的连通分量。每个原连通分量要么仍有红蓝路径，要么含有上述完整区域种子，因此成功匹配后仍能覆盖全部格子。

**完整算法**

1. 检查原图每个连通分量的红蓝数量是否相等且非零。
2. 不缩点，运行一次最大流并扩展，得到初始划分 $P$。失败则输出 `Invalid`。
3. 枚举原图的每条边 $uv$：
   - 若 $P(u)=P(v)$，跳过；
   - 否则缩合 $u,v$，重新求解。
4. 若某次求解成功，得到划分 $Q$，输出 `Multiple`、$P$ 和 $Q$。
5. 若所有尝试均失败，输出 `Unique` 和 $P$。

成功的第二种划分一定与第一种不同：被测试边的两端在 $P$ 中不同区，在 $Q$ 中同区，与区域编号无关。

**样例与易混淆情形**

- 样例一 `rr / bb` 中，只能按列划分，答案唯一。
- 样例二 `rb / br` 中，按行、按列都合法，因此有多解。
- 单独一个 `.` 无法形成包含红蓝标记的区域，答案为 `Invalid`。
- 一行 `rrbb` 即使红蓝数量相同，也不存在所需的不相交路径。
- 一个连通分量中若只有一对红蓝标记，则该连通分量必须整体成为一个区域，因此划分唯一；内部路径是否唯一并不重要。

样例七组的分类依次为 `Unique`、`Multiple`、`Unique`、`Unique`、`Unique`、`Invalid`、`Invalid`。

**正确性证明**

**引理一：路径骨架的充要性**

在每个连通分量红蓝数量相等且非零的前提下，原图存在合法划分，当且仅当存在覆盖全部标记的点不相交红蓝路径。

**证明：**

若存在合法划分，则在每个区域内取一条红点到蓝点的简单路径。区域互不重叠，因此这些路径点不相交，并覆盖全部标记。

反之，以这些路径为区域种子。全部标记都已被使用，每个连通分量至少有一个种子。通过多源 BFS 逐个吸收未分配顶点，每个新顶点均与所属区域相邻，且只能是空格。因此最终得到覆盖全部可用格子的合法划分。证毕。

**引理二：最大流判定路径骨架存在性**

设待匹配红点数为 $k$。构造的网络存在流量为 $k$ 的整数流，当且仅当存在所需的 $k$ 条点不相交红蓝路径。

**证明：**

给定路径集合，沿每条路径及其拆点边发送一单位流，即得到流量为 $k$ 的可行流。

反过来，容量均为整数，最大流可以取整数值。流量为 $k$ 时，全部源点到红点、蓝点到汇点的边都被饱和。拆点边容量为 1，保证每个原顶点至多属于一条源汇路径。禁止进入红点和离开蓝点，保证路径内部没有标记。因此分解出的源汇路径对应所需的红蓝路径。可能存在的额外流环可以直接忽略。证毕。

**引理三：缩点求解与强制同区等价**

对相邻顶点 $u,v$，缩点后的扩展模型存在合法划分，当且仅当原图存在使 $u,v$ 同区的合法划分。

**证明：**

若原图存在这样的划分，将同一区域内相邻的 $u,v$ 缩合，不会破坏区域连通性，也不改变区域内标记数量，得到缩点后的合法划分。

反之，将超级点展开为相邻的 $u,v$，二者仍属于同一区域。所有与超级点相连的邻接关系都对应原图中与 $u$ 或 $v$ 的邻接关系，所以展开后的区域仍连通，标记数量也保持不变。

两个同色标记必须被拒绝；包含一红一蓝的超级点必须作为已有完整区域的种子，其他标记则通过不经过该点的红蓝路径匹配。由引理一、二及相同的 BFS 扩展过程，该扩展模型被准确求解。证毕。

**引理四：不同划分存在由边界变内部的边**

设 $P,Q$ 是不同的合法划分，则存在原图边 $uv$，其两端在 $P$ 中不同区，在 $Q$ 中同区。

**证明：**

反设不存在这样的边。由于 $Q$ 的每个区域连通，其中任意路径都不可能跨越 $P$ 的区域边界，因此 $Q$ 的每个区域均包含于某个 $P$ 的区域。

而 $P$ 的每个区域只有一个红点，不可能容纳两个均含一个红点的 $Q$ 的区域。所以每个 $P$ 的区域恰好对应一个相同的 $Q$ 的区域，得到 $P=Q$，矛盾。证毕。

**定理：算法输出的分类与构造均正确**

若初始求解失败，由引理一、二可知不存在合法划分，输出 `Invalid` 正确。

若某条跨区域边缩点后求解成功，由引理三得到第二种合法划分，且该边在两种划分中的同区关系不同，因此输出 `Multiple` 及两种划分正确。

若所有跨区域边均尝试失败，而存在另一种合法划分，则由引理四，至少有一条被枚举的边在该划分中同区；根据引理三，该次求解应成功，矛盾。因此初始划分唯一，输出 `Unique` 正确。证毕。

**复杂度与实现细节**

记可用格子数为 $N$，相邻无向边数为 $E$。

每次最大流网络有 $O(N)$ 个顶点、$O(N+E)$ 条边。拆点后，每个有效的非源汇顶点要么只有一条容量为 1 的入边，要么只有一条容量为 1 的出边，因此这是标准的单位网络，Dinic 的时间复杂度为 $O((N+E)\sqrt N)$。

总共至多进行 $E+1$ 次求解，故总时间复杂度为

$$O\bigl(nm+(E+1)(N+E)\sqrt N\bigr).$$

网格上 $E=O(N)$，可以写成 $O(nm+N^{5/2})$。空间复杂度为 $O(nm+N+E)$。

最大网格只有 400 个格子、760 条相邻边；所有测试数据的面积总和也只有 400。算法完全确定，不使用随机化。

实现时注意：

- 缩点后，超级点包含两个同色标记时应立即失败。
- 一红一蓝的超级点应作为完整区域种子，而不是继续参加流匹配。
- 提取路径时，只需跟随最终正流量的原始移动边；与红点路径无关的流环不参与区域骨架。
- BFS 必须从全部路径顶点以及完整区域种子同时开始。
- 输出编号连续为 $1$ 到 $k$，障碍输出 0。
- 多解不能只改变编号；本算法通过一条边的同区关系变化保证两种划分确实不同。
- 容量均为 1，流量、编号、顶点下标均不超过数百，使用 `int` 足够。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int M=2e6+10;
char buf[M];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

struct Dinic {
    struct Edge {
        int to,rev,cap;
    };
    vector<vector<Edge>>g;
    vector<int>level,ptr;

    explicit Dinic(int n):g(n),level(n),ptr(n) {
    }

    int add(int u,int v,int cap) {
        int idx=(int)g[u].size();
        int ridx=(int)g[v].size();
        g[u].push_back({v,ridx,cap});
        g[v].push_back({u,idx,0});
        return idx;
    }

    bool bfs(int s,int t) {
        fill(level.begin(),level.end(),-1);
        queue<int>q;
        level[s]=0;
        q.push(s);
        while(!q.empty()) {
            int u=q.front();
            q.pop();
            for(const auto&e:g[u]) {
                if(e.cap>0 && level[e.to]==-1) {
                    level[e.to]=level[u]+1;
                    q.push(e.to);
                }
            }
        }
        return level[t]!=-1;
    }

    int dfs(int u,int t,int pushed) {
        if(u==t || pushed==0) {
            return pushed;
        }
        for(int&i=ptr[u];i<(int)g[u].size();++i) {
            Edge&e=g[u][i];
            if(e.cap<=0 || level[e.to]!=level[u]+1) {
                continue;
            }
            int got=dfs(e.to,t,min(pushed,e.cap));
            if(got==0) {
                continue;
            }
            e.cap-=got;
            g[e.to][e.rev].cap+=got;
            return got;
        }
        return 0;
    }

    int maxflow(int s,int t,int limit) {
        int flow=0;
        while(flow<limit && bfs(s,t)) {
            fill(ptr.begin(),ptr.end(),0);
            while(flow<limit) {
                int got=dfs(s,t,limit-flow);
                if(got==0) {
                    break;
                }
                flow+=got;
            }
        }
        return flow;
    }
};

struct Solver {
    int n,m,N;
    vector<string>grid;
    vector<vector<int>>id;
    vector<char>kind;
    vector<pair<int,int>>edges;
    vector<vector<int>>oa;

    explicit Solver(vector<string>board):grid(move(board)) {
        n=(int)grid.size();
        m=(int)grid[0].size();
        id.assign(n,vector<int>(m,-1));
        for(int i=0;i<n;++i) {
            for(int j=0;j<m;++j) {
                if(grid[i][j]!='#') {
                    id[i][j]=(int)kind.size();
                    kind.push_back(grid[i][j]);
                }
            }
        }
        N=(int)kind.size();
        oa.assign(N,{});
        for(int i=0;i<n;++i) {
            for(int j=0;j<m;++j) {
                if(id[i][j]<0) {
                    continue;
                }
                int u=id[i][j];
                if(i+1<n && id[i+1][j]>=0) {
                    int v=id[i+1][j];
                    edges.push_back({u,v});
                    oa[u].push_back(v);
                    oa[v].push_back(u);
                }
                if(j+1<m && id[i][j+1]>=0) {
                    int v=id[i][j+1];
                    edges.push_back({u,v});
                    oa[u].push_back(v);
                    oa[v].push_back(u);
                }
            }
        }
    }

    bool bc() const {
        vector<int>seen(N,0);
        for(int start=0;start<N;++start) {
            if(seen[start]) {
                continue;
            }
            queue<int>q;
            q.push(start);
            seen[start]=1;
            int red=0,blue=0;
            while(!q.empty()) {
                int u=q.front();
                q.pop();
                red+=(kind[u]=='r');
                blue+=(kind[u]=='b');
                for(int v:oa[u]) {
                    if(!seen[v]) {
                        seen[v]=1;
                        q.push(v);
                    }
                }
            }
            if(red==0 || red!=blue) {
                return false;
            }
        }
        return true;
    }

    // a = b = -1 means no contraction. Otherwise a and b are adjacent.
    bool solve(int a,int b,vector<int>&ans) const {
        if(a>=0 && kind[a]==kind[b] && kind[a]!='.') {
            return false;
        }

        vector<int>mp(N,-1);
        int C=0;
        for(int i=0;i<N;++i) {
            if(i!=b) {
                mp[i]=C++;
            }
        }
        if(b>=0) {
            mp[b]=mp[a];
        }

        vector<int>red(C,0),blue(C,0);
        for(int i=0;i<N;++i) {
            red[mp[i]]+=(kind[i]=='r');
            blue[mp[i]]+=(kind[i]=='b');
        }

        vector<int>closed(C,0);
        for(int i=0;i<C;++i) {
            if(red[i]>1 || blue[i]>1) {
                return false;
            }
            closed[i]=(red[i]==1 && blue[i]==1);
        }

        vector<vector<int>>adj(C);
        for(auto [u,v]:edges) {
            u=mp[u];
            v=mp[v];
            if(u==v) {
                continue;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int S=2*C,T=S+1;
        Dinic dinic(T+1);
        int need=0;
        for(int i=0;i<C;++i) {
            if(closed[i]) {
                continue;
            }
            dinic.add(2*i,2*i+1,1);
            if(red[i]) {
                dinic.add(S,2*i,1);
                ++need;
            }
            if(blue[i]) {
                dinic.add(2*i+1,T,1);
            }
        }

        struct ArcRef {
            int u,v,index;
        };
        vector<ArcRef>arcs;
        arcs.reserve(2*edges.size());

        auto am=[&](int u,int v) {
            if(closed[u] || closed[v]) {
                return;
            }
            if(blue[u] || red[v]) {
                return;
            }
            int index=dinic.add(2*u+1,2*v,1);
            arcs.push_back({u,v,index});
        };

        for(auto [u,v]:edges) {
            u=mp[u];
            v=mp[v];
            if(u==v) {
                continue;
            }
            am(u,v);
            am(v,u);
        }

        if(dinic.maxflow(S,T,need)!=need) {
            return false;
        }

        vector<int>nxt(C,-1);
        for(const auto&arc:arcs) {
            if(dinic.g[2*arc.u+1][arc.index].cap==0) {
                nxt[arc.u]=arc.v;
            }
        }

        vector<int>label(C,0);
        int regions=0;
        for(int i=0;i<C;++i) {
            if(closed[i]) {
                label[i]=++regions;
            }
        }

        // Extract only paths starting at red vertices; ignore flow cycles.
        for(int i=0;i<C;++i) {
            if(red[i]!=1 || blue[i]!=0) {
                continue;
            }
            int region=++regions;
            int u=i;
            while(true) {
                if(u<0 || label[u]!=0) {
                    return false;
                }
                label[u]=region;
                if(blue[u]) {
                    break;
                }
                u=nxt[u];
            }
        }

        queue<int>q;
        for(int i=0;i<C;++i) {
            if(label[i]!=0) {
                q.push(i);
            }
        }
        while(!q.empty()) {
            int u=q.front();
            q.pop();
            for(int v:adj[u]) {
                if(label[v]==0) {
                    label[v]=label[u];
                    q.push(v);
                }
            }
        }
        for(int i=0;i<C;++i) {
            if(label[i]==0) {
                return false;
            }
        }

        ans.resize(N);
        for(int i=0;i<N;++i) {
            ans[i]=label[mp[i]];
        }
        return true;
    }

    void pp(const vector<int>&ans) const {
        for(int i=0;i<n;++i) {
            for(int j=0;j<m;++j) {
                if(j) {
                    printf(" ");
                }
                printf("%d",(id[i][j]<0?0:ans[id[i][j]]));
            }
            printf("\n");
        }
    }
};

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m;
        scanf("%d%d",&n,&m);
        vector<string>grid(n);
        for(auto&row:grid) {
            read(row);
        }
        Solver solver(move(grid));

        vector<int>first,second;
        if(!solver.bc() || !solver.solve(-1,-1,first)) {
            printf("Invalid\n");
            continue;
        }

        bool multiple=false;
        for(auto [u,v]:solver.edges) {
            if(first[u]==first[v]) {
                continue;
            }
            if(solver.solve(u,v,second)) {
                multiple=true;
                break;
            }
        }

        if(multiple) {
            printf("Multiple\n");
            solver.pp(first);
            solver.pp(second);
        }
        else {
            printf("Unique\n");
            solver.pp(first);
        }
    }
    return 0;
}
```
