# J · 宝可梦生态调查

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 300 组样例或独立检查器校验。

## 题意

在一座美丽的岛屿上，有 $n$ 个地点，地点之间由小路相连，构成一棵树结构。任意两个地点之间都恰好存在一条简单路径，它包含的小路数量称为这两个地点之间的距离。

小智正在寻找一只行踪神秘的宝可梦。一路上，他收集到了 $m$ 条目击信息。第 $i$ 条信息声称，这只宝可梦曾在地点 $x_i$ 附近出现，它可能的活动范围是所有与 $x_i$ 距离不超过 $r_i$ 的地点。

不过，并不是每条信息都值得相信。小智决定从这 $m$ 条信息中选择恰好 $k$ 条，并将这些信息所描述范围的交集作为搜索区域。

请您帮助小智选出 $k$ 条信息，使搜索区域中包含的地点数量尽可能多，并输出这个最大的地点数量。

有多组测试数据。第一行输入一个整数 $T$（$1 \le T \le 10^5$），表示测试数据组数。对于每组测试数据：

第一行输入三个整数 $n$、$m$ 和 $k$（$1 \le n, m \le 10^5$，$1 \le k \le m$），分别表示地点数量、目击信息数量以及需要选择的信息数量。地点编号为 $1$ 到 $n$。

对于接下来的 $(n - 1)$ 行，第 $i$ 行输入两个整数 $u_i$ 和 $v_i$（$1 \le u_i, v_i \le n$），表示地点 $u_i$ 和地点 $v_i$ 之间有一条小路。保证这些小路构成一棵树。

对于接下来的 $m$ 行，第 $i$ 行输入两个整数 $x_i$ 和 $r_i$（$1 \le x_i \le n$，$0 \le r_i \le n$），表示第 $i$ 条目击信息认为宝可梦可能出现在与地点 $x_i$ 距离不超过 $r_i$ 的地点中。

保证所有测试数据中 $n$ 的总和与 $m$ 的总和均不超过 $10^5$。

每组测试数据输出一行，包含一个整数，表示选择恰好 $k$ 条目击信息后，它们所描述范围的交集最多能够包含的地点数量。

## 题解

**树上的球交仍是球**

将边视为连续线段。两个球的中心距离为 $d$，半径为 $r_1,r_2$。若一个球包含另一个，交集就是小球；若 $d>r_1+r_2$，交集为空；其余情况下，新中心在两中心路径上，距第一中心 $(d+r_1-r_2)/2$，新半径为

$$R=(r_1+r_2-d)/2.$$

对任意树上点，把它向两中心路径投影，沿路径的坐标与离开路径的距离即可直接验证这个公式。有限树的端点不会破坏等式：只需与原树取交。

原题中心是顶点、半径是整数，反复求交后的中心只可能在原顶点或某条边的中点。将每条边插入一个虚点，原半径乘二，就能在 $2n-1$ 个顶点中枚举所有可能中心。新半径为整数，且其奇偶性与中心所在二分部相容，因此继续求交不会产生四分之一边的中心。

**固定中心后取第 k 大余量**

在细分树中，给定中心 $v$，第 $i$ 条目击球能容纳以 $v$ 为中心、半径 $R$ 的球的充分条件为

$$2r_i-\operatorname{dist}(v,x_i)\ge R.$$

取这些余量的第 $k$ 大作为 $R(v)$。若其为负，跳过；否则数出距 $v$ 不超过 $R(v)$ 的原始顶点数量。

这里需要说明最优性，不能只凭“容纳条件”断言。任意 $k$ 个球的非空交集，按前述交球公式可表示为一个球；其中心始终在所选中心构成的树内，半径等于这些中心到该点余量的最小值。因此它出现在某个枚举中心的可行方案中。反过来，由余量选出的任意半径球都包含于至少 $k$ 条信息的球，故所计顶点数不会超过真实最优答案。两侧合起来得到等价。

**点分治计算余量的秩**

在点分治的每个重心 $c$，对其分治连通块内的每条目击信息保存

$$w_i=2r_i-\operatorname{dist}(c,x_i),$$

形成排序总表，并给每个去掉重心后的分支建立对应排序表。同一地点可能有多条信息，全部保留。

查询中心 $v$、半径 $R$ 时，枚举 $v$ 的重心祖先 $c$：在总表中数 $w_i\ge R+\operatorname{dist}(v,c)$ 的项，再减去包含 $v$ 的那一分支表中的项。每条信息只在第一次把 $v,x_i$ 分开的重心处保留，那里距离确实经过重心，因此贡献精确。

一次“有多少个余量至少为 $R$”查询为 $O(\log^2 n)$。还可以避免对每个中心二分半径。

**沿树边传递第 k 大余量**

对细分树上的相邻中心 $u,v$，每条信息的余量都恰好变化 $+1$ 或 $-1$。因此第 $k$ 大余量最多变化一，即 $|R(u)-R(v)|\le1$。

所有信息的原始中心都在细分树的同一二分部，且半径都已乘二。固定 $v$ 后，所有 $2r_i-\operatorname{dist}(v,x_i)$ 具有相同奇偶性；相邻中心的奇偶性相反。所以 $R(v)$ 不可能等于 $R(u)$，只能是 $R(u)+1$ 或 $R(u)-1$。

任选根，直接列出所有信息在根的余量，用第 $k$ 大选择得到根的 $R$。随后遍历树，对每条父子边只查询一次：若子节点至少有 $k$ 个余量不小于 $R(父)+1$，就取这个值；否则取 $R(父)-1$。

负半径也必须继续传递，不能把它截成零；它虽然不贡献答案，却决定相邻节点的正确半径。

**数原顶点及复杂度**

再为同一套重心分解维护原始顶点到重心的排序距离总表、分支表，用相同的加减方式查询半径内原顶点数。虚点只作为候选中心，不能计入答案。

建表并排序为 $O((n+m)\log^2 n)$，枚举中心为 $O(n\log^2 n)$，总时间 $O((n+m)\log^2 n)$，空间 $O((n+m)\log n)$。实现缓存每个点到所有重心祖先的距离和分支编号，查询中不再跑 LCA；长链遍历使用显式栈。小规模验证枚举所有 $k$ 条信息组合，直接求顶点集合交，与完整 C++ 实现对拍。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
struct Tables {
    vector<int>slack,dist;
};
struct PathEntry {
    int centroid,dis,branch;
};
struct Solver {
    int n,N,k;
    vector<vector<int>>g,balls;
    vector<char>dead;
    vector<int>fa,size;
    vector<vector<PathEntry>>paths;
    vector<Tables>all,sub;
    Solver(int n_,int k_)
        :n(n_),N(2*n_-1),k(k_),g(N),balls(N),dead(N),fa(N),size(N),
          paths(N),all(N) {
    }
    void build(int entry) {
        vector<int>nodes{entry};
        fa[entry]=-1;
        for(size_t i=0;i<nodes.size();++i) {
            int u=nodes[i];
            for(int v:g[u]) {
                if(!dead[v] && v!=fa[u]) {
                    fa[v]=u;
                    nodes.push_back(v);
                }
            }
        }
        for(int i=(int)nodes.size()-1;i>=0;--i) {
            int u=nodes[i];
            size[u]=1;
            for(int v:g[u]) {
                if(!dead[v] && fa[v]==u) {
                    size[u]+=size[v];
                }
            }
        }
        int sum=nodes.size(),c=entry;
        for(int u:nodes) {
            int largest=sum-size[u];
            for(int v:g[u]) {
                if(!dead[v] && fa[v]==u) {
                    largest=max(largest,size[v]);
                }
            }
            if(largest*2<=sum) {
                c=u;
                break;
            }
        }
        dead[c]=1;
        paths[c].push_back({c,0,-1});
        if(c<n) {
            all[c].dist.push_back(0);
            for(int r:balls[c]) {
                all[c].slack.push_back(r);
            }
        }
        for(int v:g[c]) {
            if(!dead[v]) {
                int branch=sub.size();
                sub.emplace_back();
                vector<tuple<int,int,int>>stack{{v,c,1}};
                while(!stack.empty()) {
                    auto [u,p,d]=stack.back();
                    stack.pop_back();
                    paths[u].push_back({c,d,branch});
                    if(u<n) {
                        all[c].dist.push_back(d);
                        sub[branch].dist.push_back(d);
                        for(int r:balls[u]) {
                            all[c].slack.push_back(r-d);
                            sub[branch].slack.push_back(r-d);
                        }
                    }
                    for(int w:g[u]) {
                        if(w!=p && !dead[w]) {
                            stack.push_back({w,u,d+1});
                        }
                    }
                }
                sort(sub[branch].slack.begin(),sub[branch].slack.end());
                sort(sub[branch].dist.begin(),sub[branch].dist.end());
            }
        }
        sort(all[c].slack.begin(),all[c].slack.end());
        sort(all[c].dist.begin(),all[c].dist.end());
        for(int v:g[c]) {
            if(!dead[v]) {
                build(v);
            }
        }
    }
    int ge(const vector<int>&v,int x) {
        return v.end()-lower_bound(v.begin(),v.end(),x);
    }
    bool covered(int u,int radius) {
        int count=0;
        for(auto p:paths[u]) {
            int need=radius+p.dis;
            count+=ge(all[p.centroid].slack,need);
            if(p.branch>=0) {
                count-=ge(sub[p.branch].slack,need);
            }
            if(count>=k) {
                return true;
            }
        }
        return false;
    }
    int cn(int u,int radius) {
        int count=0;
        for(auto p:paths[u]) {
            int rem=radius-p.dis;
            if(rem<0) {
                continue;
            }
            auto&v=all[p.centroid].dist;
            count+=upper_bound(v.begin(),v.end(),rem)-v.begin();
            if(p.branch>=0) {
                auto&w=sub[p.branch].dist;
                count-=upper_bound(w.begin(),w.end(),rem)-w.begin();
            }
        }
        return count;
    }
    int solve() {
        vector<int>order{0},par(N,-1),dis(N),radii(N);
        par[0]=0;
        for(size_t i=0;i<order.size();++i) {
            int u=order[i];
            for(int v:g[u]) {
                if(v!=par[u]) {
                    par[v]=u;
                    dis[v]=dis[u]+1;
                    order.push_back(v);
                }
            }
        }
        vector<int>slacks;
        for(int u=0;u<n;++u) {
            for(int r:balls[u]) {
                slacks.push_back(r-dis[u]);
            }
        }
        nth_element(slacks.begin(),slacks.begin()+k-1,slacks.end(),
                    greater<int>());
        radii[0]=slacks[k-1];
        build(0);
        int ans=radii[0]>=0?cn(0,radii[0]):0;
        for(size_t i=1;i<order.size();++i) {
            int u=order[i],v1=radii[par[u]]+1;
            radii[u]=covered(u,v1)?v1:v1-2;
            if(radii[u]>=0) {
                ans=max(ans,cn(u,radii[u]));
            }
        }
        return ans;
    }
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m,k;
        scanf("%d%d%d",&n,&m,&k);
        Solver s(n,k);
        for(int i=0,u,v;i<n-1;++i) {
            scanf("%d%d",&u,&v);
            --u;
            --v;
            int mid=n+i;
            s.g[u].push_back(mid);
            s.g[mid].push_back(u);
            s.g[v].push_back(mid);
            s.g[mid].push_back(v);
        }
        for(int i=0,u,r;i<m;++i) {
            scanf("%d%d",&u,&r);
            s.balls[u-1].push_back(2*r);
        }
        printf("%d\n",s.solve());
    }
}
```
