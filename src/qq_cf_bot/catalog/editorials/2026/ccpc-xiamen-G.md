# G · 坎坎

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 301 组样例或独立检查器校验。

## 题意

给定一棵黑白染色的树。颜色序列为 `B^k W^k B^k`、其中 `k >= 1` 的简单路径称为三节棍。

需要输出若干条两两没有公共顶点的三节棍，使删除它们的全部顶点后，剩下的森林中不存在三节棍。

这是构造一个**极大**的不相交路径集合，不要求数量最大。

所有测试的顶点数之和不超过 `3 × 10^5`。

## 题解

**核心观察与推导**

**按最高点贪心，避免维护动态删点后的整棵树**

任意选一个根，按子孙先于祖先的顺序处理。

处理 `u` 前，已经保证每个儿子子树中剩余的森林都没有三节棍。因此，新出现的三节棍一定经过 `u`，并且路径两端点的 LCA 是 `u`。

- 如果能找到这样的路径，就将它加入答案。因为它经过 `u`，删除后，`u` 的所有儿子方向都与父亲断开。其余连通块都是原来儿子子树剩余森林的子图，不可能产生新的三节棍。
- 如果找不到，就保留 `u`，向父亲提供包含 `u` 的剩余连通块的信息。

因此，我们不用真的逐点删除选中路径。只需在选中经过 `u` 的路径后，把 `u` 标记为“不再向上连接”。

接下来只需解决：如何判断是否存在最高点为 `u` 的三节棍，并维护向上的状态。

**黑色顶点：最长黑链与最小缺口**

对一个仍可向上连接的黑色顶点 `u`，维护两类信息。

#### 最长黑链

`H[u]` 表示从 `u` 出发向下、全部为黑色的路径的最大顶点数，并记录其末端。

较短黑链没有必要分别保存，因为最长黑链可以截成任意更短的长度。

#### 未完成的三节棍

考虑从 `u` 向下的路径，其颜色为：

`B^p W^k B^k`，其中 `1 <= p < k`。

它还缺少 `k-p` 个黑色顶点，才能在开头补成完整三节棍。称 `k-p` 为**缺口**。

只维护最小缺口 `D[u]`，以及该路径最后一个黑点的编号。原因是：父亲提供的始终是额外黑色顶点，缺口越小越容易补齐。

处理一个黑色顶点 `u` 时，每个儿子分支可以提供：

- 一条纯黑链，长度为 `h`；
- 一条已经包含 `u` 的未完成路径，缺口为 `d`。

其中：

- 黑儿子的未完成路径向上增加 `u` 后，缺口减一；
- 白儿子若能提供 `W^k B^k`，接上 `u` 后，缺口为 `k-1`。

若 `d=0`，已经找到一根以 `u` 为端点的三节棍。

否则，只要另一个儿子分支的纯黑链长度至少为 `d`，就可以补齐。

逐个处理儿子，维护之前分支中的最长黑链和最小缺口即可。一定要**先与之前的分支匹配，再更新状态**，避免把同一个儿子分支误当成两条分支。

**白色顶点：把一种下行路径表示成二维点**

现在考虑白色顶点 `u`，记其深度为 `h`，根的深度为零。

一条可能向上使用的下行路径形如：

`W^a B^b`。

这里黑色部分可以取一条最长黑链，以后需要时再截短。

设白色部分的最后一个顶点深度为 `d`，黑链最大长度为 `b`。则：

- 白色顶点数 `a = d-h+1`；
- 定义 `c = b-d`。

我们用二维点 `(d,c)` 表示这一方案，同时记录最长黑链的末端。因为 `b=d+c`，所以信息没有丢失。

这两个坐标都有一个重要优点：沿着连续的白色祖先向上移动时，`d` 和 `c` 都不需要修改。

#### 丢弃已经不可能使用的状态

任何经过 `u` 并继续向上的三节棍，其白色段长度至少为 `a`。如果 `b<a`，这个方案以后永远不可能使用。

等价地，只有满足

`c >= 1-h`

的方案需要保留。

**白色顶点的跨分支匹配**

假设两个不同儿子分支提供 `(d1,c1)` 和 `(d2,c2)`。

经过 `u` 的白色段顶点数为

`k = d1+d2-2h+1`。

只要两边黑链都至少有 `k` 个顶点，就可以截成三节棍，即：

`k <= d1+c1`，且 `k <= d2+c2`。

整理得到：

`d2 <= c1+2h-1`，且 `c2 >= d1-2h+1`。

因此，对于新方案 `(d1,c1)`，要在之前的分支中查找一个点，满足：

- 第一维不超过某个上界；
- 第二维不低于某个下界。

这是一个二维偏序查询。

**支配关系让二维查询只需一个 map**

若两个方案满足

`dA <= dB`，且 `cA >= cB`，

那么 A 支配 B。

直观上，A 离当前白色祖先更近，并且“黑链长度减去白链长度”的余量更大。对于以后任何一次匹配，只要 B 能成功，A 也能成功。因此可以永久删除 B。

删除所有被支配状态后，按 `d` 递增排列时，`c` 也必然严格递增。

使用 `map<d, 状态>` 维护这个轮廓：

- 查询 `d <= X` 且 `c >= Y`：找到 `d <= X` 的最后一个点，它的 `c` 就是该前缀的最大值。
- 插入 `(d,c)`：若前驱的 `c >= c`，新点被支配；否则删除后面所有 `c` 不超过新点的状态。
- 删除失效状态：因为 `c` 严格递增，所有 `c < 1-h` 的状态构成表头的一段。

给黑色父亲提供 `W^k B^k` 时，剩余状态全部满足黑链足够长，所以直接取最小的 `d`，就得到了最小的 `k`，也就是最小缺口。

**合并时必须保留“不同儿子分支”限制**

白色儿子的整张状态表是一组；黑色儿子提供的一条最长黑链是单个状态，边界深度就是当前白点的深度。

合并一个白儿子的状态表时，必须：

1. 先用它的所有有效状态查询已经合并的表；
2. 若没有找到三节棍，再插入它的所有状态。

不能一边查询一边插入，否则可能错误地匹配同一儿子分支中的两个状态。

初始选一个儿子的状态表作为主表，其余表启发式合并进去。

**为什么启发式合并要使用历史权重**

状态表会删除失效点和被支配点。如果直接用当前 `map.size()` 论证“每移动一次所在集合大小翻倍”，这个论证不够严谨。

实现中为每张表额外维护一个**历史权重**：已经并入这张表的原始候选状态数量。删除状态不减少权重，合并时权重相加。

始终选择历史权重最大的儿子表作为主表。一个仍然存活的状态，每次从非主表移动到主表时，所在表的历史权重至少翻倍，因此最多移动 `O(log n)` 次。

原始候选状态只会在“白点接一个可用黑儿子”时产生，总数为 `O(n)`。

**如何恢复端点**

预处理树上倍增祖先。

一个白色方案记录了边界深度 `d` 和最长黑链末端 `e`。若要取其中前 `k` 个黑点，需要找到深度为 `d+k` 的祖先，即从 `e` 向上跳 `depth[e]-(d+k)` 步。

黑色顶点补缺口时，也可以从记录的最长黑链末端向上跳，截取恰好所需的长度。

每次构造只需常数次倍增查询，不必遍历和显式删除整条路径。

**样例与易错反例**

- `BWBWBWB` 可以选 `5–7` 和 `1–3`；剩余的白点无法形成三节棍。
- `WBW` 没有三节棍，答案为零。
- `BBWWBB` 的整条链合法，说明只处理长度三的 `BWB` 不够。
- 第四组样例可以选 `3–8`，对应 `BWB`。
- 白色状态不能只留白链最短的一个。例如白点链 `x–y–z`，`x` 额外挂一条长度一的黑链，`z` 额外挂一条长度三的黑链。从 `x` 看，两种方案分别为 `(白长,黑长)=(1,1)` 与 `(3,3)`；它们各有用途，不能互相替代。

**正确性证明**

**引理一：白色状态的删除规则不会丢失必要方案**

对于当前白色顶点深度 `h`，若 `c<1-h`，则黑链长度小于到当前点的白链长度。在任何白色祖先处，白链只会更长，因此该方案不可能参与经过当前点或其祖先的三节棍，可以删除。

若 A 满足 `dA<=dB` 且 `cA>=cB`，考虑任意白色祖先和任意另一分支方案。跨分支匹配的两个条件分别要求本方案的 `d` 足够小、`c` 足够大。因此 B 能匹配时，A 也能匹配。

对于黑色父亲，较小的 `d` 对应较短白链和较小缺口；若 B 的黑链够长，A 也够长。因此删除被支配方案同样安全。

**引理二：白色顶点能找到所有最高点为自身的三节棍**

这类路径的两个端点都是黑点，所以必然来自两个不同儿子分支。两条下行路径分别为白链接黑链，三节棍存在的充要条件正是推导出的两个不等式。

每个儿子分支在插入前，先与之前所有分支的有效轮廓匹配；由引理一，轮廓保留了全部必要匹配能力。于是存在合法路径时一定能找到。

反过来，算法只匹配不同分支，且验证两侧黑链长度都不小于白色段长度，所以构造出的路径一定合法。

**引理三：黑色顶点维护的状态充分，且能找到所有最高点为自身的三节棍**

若三节棍最高点为黑点 `u`，则 `u` 位于某一端的黑色段中。路径的一个方向是纯黑链，另一个方向是黑链、白链、黑链组成的未完成路径；纯黑链一侧也可能为空，即 `u` 本身就是端点。

对固定分支，只需保留最长纯黑链和最小缺口：前者可以截短，后者比更大的缺口更容易补齐。算法在不同分支之间检查“黑链长度至少为缺口”，并单独覆盖缺口为零的情况，因此恰好能够判断并构造所有这类路径。

向父亲传递时，纯黑链可以继续延长，未完成路径的缺口可以继续减少，所维护状态仍然充分。

**引理四：处理完任意顶点后，其子树剩余森林中不存在三节棍**

对子树大小归纳。

处理 `u` 时，归纳假设保证每个儿子子树的剩余森林都没有三节棍。

若算法没有选择新路径，由引理二、三，不存在最高点为 `u` 的三节棍；任何其他路径完全位于某个儿子子树中，所以整个子树都不存在三节棍。

若算法选择了一条经过 `u` 的路径，删除后 `u` 消失，剩余每个连通块都包含于某个儿子子树原有的剩余森林。删除顶点不会创造新路径，所以仍然不存在三节棍。

**定理**

算法只使用当前仍能向上连接的状态构造路径，因此新路径不会与已经选中的路径相交；由引理二、三，每条输出路径都是三节棍。

根处理结束后，由引理四，整棵树剩余森林中不存在三节棍。故输出满足全部要求。

**复杂度与实现细节**

设一组测试有 `n` 个顶点。

- 倍增预处理：时间、空间均为 `O(n log n)`。
- 每个原始白色候选最多移动 `O(log n)` 次，每次查询、插入为 `O(log n)`，所有删除操作可以摊还到插入操作。
- 总时间复杂度为 **`O(n log² n)`**，不使用随机化。
- 状态表总空间为 `O(n)`，加上倍增表，总空间为 **`O(n log n)`**。

实现注意：

1. 使用迭代方式产生父亲先于儿子的顺序，再逆序处理，避免长链造成递归爆栈。
2. 黑点被选中路径经过后，将其黑链长度设为零；白点则不再保留状态表。
3. 白儿子的一组状态必须先全部查询，再全部插入。
4. 根深度为零，白链顶点数公式为 `d-h+1`，两侧白链合并时为 `d1+d2-2h+1`，不要混淆边数与顶点数。
5. 历史权重不会因轮廓删点而减少。
6. 深度、长度、权重和查询表达式的绝对值均为 `O(n)`，在本题约束下使用 `int` 足够；无穷大单独判断后再参与运算。
7. 答案数量至多为 `floor(n/3)`。不需要逐点标记删除，是否继续向父亲提供状态已经足够。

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

struct Arm {
    int c;
    int tip;
};

struct Bag {
    int val=0;
    map<int,Arm>states;
};

static void ia(Bag*bag,int d,const Arm&arm) {
    auto&st=bag->states;
    auto it=st.lower_bound(d);
    if(it!=st.end() && it->first==d) {
        if(it->second.c>=arm.c) {
            return;
        }
        it=st.erase(it);
    }
    if(it!=st.begin()) {
        auto p=prev(it);
        if(p->second.c>=arm.c) {
            return;
        }
    }
    while(it!=st.end() && it->second.c<=arm.c) {
        it=st.erase(it);
    }
    st.emplace_hint(it,d,arm);
}

static bool fp(const Bag*bag,int d,const Arm&arm,int h,int&od,Arm&oa) {
    const auto&st=bag->states;
    int ud=arm.c+2*h-1;
    auto it=st.upper_bound(ud);
    if(it==st.begin()) {
        return false;
    }
    --it;
    int lc=d-2*h+1;
    if(it->second.c<lc) {
        return false;
    }
    od=it->first;
    oa=it->second;
    return true;
}

int main() {

    constexpr int LOG=20;
    constexpr int INF=1000000000;

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        string s;
        scanf("%d",&n),read(s);
        s=" "+s;

        vector<vector<int>>graph(n+1);
        for(int i=1;i<n;++i) {
            int u,v;
            scanf("%d%d",&u,&v);
            graph[u].push_back(v);
            graph[v].push_back(u);
        }

        vector<int>fa(n+1),dep(n+1);
        vector<array<int,LOG>>up(n+1);
        vector<int>order;
        order.reserve(n);
        fa[1]=1;
        up[1].fill(1);
        order.push_back(1);
        for(int i=0;i<(int)order.size();++i) {
            int u=order[i];
            for(int v:graph[u]) {
                if(v==fa[u]) {
                    continue;
                }
                fa[v]=u;
                dep[v]=dep[u]+1;
                up[v][0]=u;
                for(int j=1;j<LOG;++j) {
                    up[v][j]=up[up[v][j-1]][j-1];
                }
                order.push_back(v);
            }
        }

        auto jump=[&](int u,int steps) {
            for(int j=0;j<LOG;++j) {
                if((steps>>j)&1) {
                    u=up[u][j];
                }
            }
            return u;
        };

        auto cbt=[&](int d,const Arm&arm,int len) {
            int td=d+len;
            return jump(arm.tip,dep[arm.tip]-td);
        };

        vector<int>height(n+1,0),bt(n+1,0);
        vector<int>need(n+1,INF),he(n+1,0);
        vector<Bag*>bags(n+1,nullptr);
        vector<pair<int,int>>ans;
        ans.reserve(n/3);

        for(int oi=n-1;oi>=0;--oi) {
            int u=order[oi];
            if(s[u]=='B') {
                int bh=0;
                int bht=u;
                int bn=INF;
                int bhe=0;
                bool removed=false;

                for(int v:graph[u]) {
                    if(fa[v]!=u) {
                        continue;
                    }
                    if(removed) {
                        if(s[v]=='W') {
                            delete bags[v];
                            bags[v]=nullptr;
                        }
                        continue;
                    }

                    int bh1=0;
                    int bt1=0;
                    int bn1=INF;
                    int be=0;

                    if(s[v]=='B') {
                        if(height[v]>0) {
                            bh1=height[v];
                            bt1=bt[v];
                            if(need[v]!=INF) {
                                bn1=need[v]-1;
                                be=he[v];
                            }
                        }
                    }
                    else {
                        Bag*child=bags[v];
                        bags[v]=nullptr;
                        if(child!=nullptr && !child->states.empty()) {
                            auto it=child->states.begin();
                            int k=it->first-dep[u];
                            bn1=k-1;
                            be=cbt(it->first,it->second,k);
                        }
                        delete child;
                    }

                    if(bn1!=INF && bn1<=bh) {
                        int start=jump(bht,dep[bht]-dep[u]-bn1);
                        ans.emplace_back(start,be);
                        removed=true;
                        continue;
                    }
                    if(bn!=INF && bn<=bh1) {
                        int start=jump(bt1,dep[bt1]-dep[u]-bn);
                        ans.emplace_back(start,bhe);
                        removed=true;
                        continue;
                    }

                    if(bh1>bh) {
                        bh=bh1;
                        bht=bt1;
                    }
                    if(bn1<bn) {
                        bn=bn1;
                        bhe=be;
                    }
                }

                if(!removed) {
                    height[u]=bh+1;
                    bt[u]=bht;
                    need[u]=bn;
                    he[u]=bhe;
                }
            }
            else {
                Bag*acc=nullptr;
                int heavy=-1;
                for(int v:graph[u]) {
                    if(fa[v]!=u || s[v]!='W' || bags[v]==nullptr) {
                        continue;
                    }
                    if(acc==nullptr || bags[v]->val>acc->val) {
                        acc=bags[v];
                        heavy=v;
                    }
                }
                if(acc==nullptr) {
                    acc=new Bag();
                }
                else {
                    bags[heavy]=nullptr;
                }

                int threshold=1-dep[u];
                while(!acc->states.empty() &&
                      acc->states.begin()->second.c<threshold) {
                    acc->states.erase(acc->states.begin());
                }

                auto ta=[&](int d,const Arm&arm) {
                    int od=0;
                    Arm oa{};
                    if(!fp(acc,d,arm,dep[u],od,oa)) {
                        return false;
                    }
                    int k=d+od-2*dep[u]+1;
                    int a=cbt(d,arm,k);
                    int b=cbt(od,oa,k);
                    ans.emplace_back(a,b);
                    return true;
                };

                bool removed=false;
                for(int v:graph[u]) {
                    if(fa[v]!=u) {
                        continue;
                    }
                    if(s[v]=='W') {
                        Bag*child=bags[v];
                        bags[v]=nullptr;
                        if(child==nullptr) {
                            continue;
                        }
                        if(!removed) {
                            // Query the whole branch before inserting any of
                            // it.
                            for(const auto&entry:child->states) {
                                if(entry.second.c<threshold) {
                                    continue;
                                }
                                if(ta(entry.first,entry.second)) {
                                    removed=true;
                                    break;
                                }
                            }
                            if(!removed) {
                                acc->val+=child->val;
                                for(const auto&entry:child->states) {
                                    if(entry.second.c<threshold) {
                                        continue;
                                    }
                                    ia(acc,entry.first,entry.second);
                                }
                            }
                        }
                        delete child;
                    }
                    else {
                        if(removed || height[v]==0) {
                            continue;
                        }
                        int d=dep[u];
                        Arm arm{height[v]-d,bt[v]};
                        if(ta(d,arm)) {
                            removed=true;
                        }
                        else {
                            ia(acc,d,arm);
                            ++acc->val;
                        }
                    }
                }

                if(removed) {
                    delete acc;
                }
                else {
                    bags[u]=acc;
                }
            }
        }

        printf("%d\n",(int)(ans.size()));
        for(auto [u,v]:ans) {
            printf("%d %d\n",u,v);
        }
        for(Bag*bag:bags) {
            delete bag;
        }
    }
    return 0;
}
```
