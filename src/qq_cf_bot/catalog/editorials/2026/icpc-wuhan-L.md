# L · 拼图：完全图路径分解与最后一次消歧

本版 C++17 已编译通过。

## 题意

隐藏排列为 a。每次输出一个排列 b，交互器返回长度 n−1 的二进制串，指出每条有向边 b[i] → b[i+1] 是否属于隐藏排列。

必须在至多 n−1 次询问内输出完整排列。最终报告不计入询问次数。

下面给出确定性方案：

- n = 2：一次询问直接解决；
- n 为奇数：用 n−1 次询问，检查除某个顶点的出边外的所有有向边；
- n 为偶数且至少为 4：先询问 n−2 次，最后用一次精心设计的询问消除全部歧义。

全文推导使用从 0 开始的顶点编号，程序输出时加 1。

## 题解

**核心推导**

**一、偶数阶完全图的哈密顿路径分解**

考虑 2m 个顶点，编号为 0 到 2m−1。

构造基础路径

$$P_0=(0,2m-1,1,2m-2,\ldots,m-1,m).$$

对 s = 0,1,…,m−1，把所有编号加 s 后对 2m 取模，得到路径 P_s。

这些 m 条路径恰好把完全图的所有无向边划分一次。

**为什么成立？**

P_s 的相邻顶点之和模 2m，交替为 2s−1 和 2s：

- 它含有 m 条端点和为 2s−1 的边；
- 它含有 m−1 条端点和为 2s 的边。

对模 2m 的奇数和，恰有 m 条无向非自环边；对偶数和，恰有 m−1 条。因而 P_s 包含的正好是这两类边。

而 s 从 0 取到 m−1 时，2s−1 与 2s 恰好遍历所有余数，所以每条无向边恰好出现一次。

此外，P_s 的两个端点为 s 和 s+m。这 m 对端点恰好覆盖全部 2m 个顶点，后面处理奇数 n 时会用到这一点。

**二、维护交互信息**

对每个有向点对维护状态：

- 未询问；
- 已询问且回答为 0；
- 已询问且回答为 1。

所有回答为 1 的边组成集合 F。同时维护每个顶点已经确认的后继和前驱。

因为 F 是真实答案的子集，所以每个顶点最多有一个已确认后继和一个已确认前驱。

**三、奇数 n：固定最后一个顶点**

设 n = 2m+1，取特殊顶点 z = 2m。

在其余 2m 个顶点上构造上述路径分解。对每个 P_s，依次询问：

- P_s 后接 z；
- P_s 的逆序后接 z。

总询问数为 2m = n−1。

这些询问检查了：

1. 非 z 顶点之间的每条有向边，恰好一次；
2. 每条 x → z，其中 x ≠ z，恰好一次。

第二点来自各条 P_s 的端点恰好覆盖所有非 z 顶点。

因此，**唯一没检查的是 z 的所有出边**。

如果 z 是答案末尾，真实答案的全部 n−1 条边都已确认，F 就是完整答案。

否则，真实答案只有 z 的后继边未被发现，F 恰好分成两条链。其中一条以 z 结尾，把它放在前面，再接上另一条链即可。

**四、偶数 n：先留下一条双向路径**

以下设 n = 2m，且 n ≥ 4。

在 n 个顶点上构造路径分解，留下 P = P_0。对 P_1 到 P_{m−1}，分别询问正序与逆序。

此时恰好用了

$$2(m-1)=n-2$$

次询问。

除 P 上无向边的两个方向外，所有有向边都已检查。

因此，真实答案的每条边必然来自：

- 已确认边 F；
- P 上尚未检查的双向边。

记由这些边组成的图为 G。我们还剩最后一次询问。

**五、为什么必须关注哈密顿环**

考虑最后一次询问之后的候选图 D：

- 删除所有回答为 0 的边；
- 如果顶点已经有已确认后继，就删除它的其他出边；
- 如果顶点已经有已确认前驱，就删除它的其他入边。

如果能保证 D 的入度、出度都不超过 1，那么 D 仍包含真实答案路径，所以它只可能是：

1. 真实答案路径本身；
2. 真实答案路径加上“末尾 → 开头”，形成一个哈密顿环。

第二种情况仍有歧义：不知道应该删掉环上的哪条未确认边。

所以最后一次询问既要把候选入度、出度降到 1，也要排除候选哈密顿环。

**六、包含 F 的候选哈密顿环至多一个**

这里的候选环必须包含 F 的所有边，其余边只能取自 P 的两个方向。

先忽略方向。设

$$P=(p_1,p_2,\ldots,p_n),$$

令 x_i 表示是否选择无向边 p_i—p_{i+1}，并约定 x_0 = x_n = 0。

设 d_F(v) 是顶点 v 在 F 中的无向度数，即已确认入边数与出边数之和。

哈密顿环要求每个顶点的无向度数为 2，因此

$$x_{i-1}+x_i=2-d_F(p_i).$$

从左到右可唯一确定所有 x_i：

$$x_i=2-d_F(p_i)-x_{i-1}.$$

若某个需要选择的 x_i 不是 0 或 1，或者末尾方程不成立，就不存在候选环。

若方程成立，加入这些无向边后还要检查：

1. 是否连通，而不是若干个小环；
2. 能否沿某个方向绕行，使 F 的所有有向边方向一致。

如果都成立，得到候选有向哈密顿环 H。

这个 H 至多一个：无向边由方程唯一确定，而环上至少有一条 F 中的边，其方向确定整个环的方向。若 F 为空，只有路径 P，本来就不可能构成哈密顿环。

**七、最后一次询问怎么选**

#### 情况 A：不存在候选环 H

直接询问 P 的正序。

这样 P 的所有正向边都已检查，只剩反向边可能未知。反向边自身每个顶点最多一条入边、一条出边。

加入新的已确认边并执行前面的冲突过滤后，D 的入度、出度都不超过 1。

又因为最初的 G 中就不存在包含 F 的候选哈密顿环，D 不可能是哈密顿环。因此 D 恰好就是答案路径。

#### 情况 B：存在唯一候选环 H

让最后一次询问包含 **H 中所有不属于 F 的边**。

这一定能实现：H 至少有一条边属于 F，删除 F 后，剩余边形成若干条互不相交的有向路径。把这些路径作为整体任意拼接，再加入孤立顶点，就是一个合法询问排列。

接下来分析每个顶点的出边：

- 若已经有 F 中的出边，后继已固定；
- 否则，H 中该顶点的出边来自 P，并且已被本次询问检查。
  - 若回答为 1，后继固定；
  - 若回答为 0，P 上至多只剩另一个出边候选。

因此过滤后的出度至多为 1。对入边完全对称，入度也至多为 1。

此外，H 的每条边现在都已检查：原先属于 F 的边早已确认，其余边在最后一次询问中检查。真实答案不可能包含一个完整的有向环，所以 H 必有一条边回答为 0。

故唯一可能的候选环 H 已被排除，D 只能是答案路径。

注意：拼接这些路径时额外产生的相邻边也会得到回答。它们只会提供更多信息，不影响证明。

**八、恢复排列**

偶数分支完成最后一次询问后，枚举全部有向点对，保留满足以下条件的边：

1. 没有被回答为 0；
2. 不与已确认后继冲突；
3. 不与已确认前驱冲突。

由上面的推导，这些边恰好组成真实答案路径。从唯一没有前驱的顶点开始，不断沿后继走，即可输出排列。

**正确性证明**

**引理 1：路径分解覆盖每条无向边恰好一次**

每条 P_s 恰好包含端点和模 2m 为 2s−1 或 2s 的所有无向边，不同 s 对应的余数类别互不相交并覆盖全部余数。因此分解成立。

**引理 2：奇数分支恢复的排列正确**

根据引理 1，奇数分支检查了全部非 z 顶点之间的有向边；根据端点覆盖性质，还检查了每条指向 z 的边。

所以真实答案中至多只有 z 的出边未被确认。若没有缺失边，已确认链就是答案；若有缺失边，已确认边形成两条链，缺失边必从以 z 结尾的链指向另一条链的开头。按此顺序拼接即为真实答案。

**引理 3：偶数分支初始候选图中，包含全部 F 的有向哈密顿环至多一个**

任何这样的环，除 F 外的无向边只能来自 P。每条 P 边是否选择，由从左到右的度数方程唯一确定。

若这些无向边形成连通环，F 中任意一条边又唯一确定环的方向。因此这样的有向环至多一个。

**引理 4：偶数分支最后一次询问后，过滤图的入度、出度均不超过 1**

若不存在候选环，询问 P 正序后，未知边仅可能来自反向 P，其入度、出度均不超过 1；已确认边会通过冲突过滤排除其他选择。

若存在候选环，对每个尚未固定后继的顶点，本次询问检查了其在 H 中的出边。回答为 1 时后继固定，回答为 0 时至多剩下 P 上另一个候选。入边同理。

因此结论在两种情况下均成立。

**引理 5：偶数分支最后的过滤图不是哈密顿环**

若原先不存在候选环，过滤后的子图自然也不可能出现候选环。

若原先存在唯一候选环 H，根据引理 3，任何最终候选哈密顿环只能是 H。但 H 的全部边均已检查，且至少一条边为 0，否则真实答案会包含整个有向环。因此 H 已被排除。

**定理：算法在至多 n−1 次询问内输出正确排列**

n = 2 时，一次询问直接确定两种排列中的哪一种正确。

奇数分支使用 n−1 次询问，由引理 2 正确。

偶数分支先用 n−2 次询问，再用最后一次询问。过滤图始终包含真实答案路径。由引理 4，它最多只能比真实答案多一条首尾连接边；由引理 5，这条边不存在。因此过滤图恰好为真实答案路径，恢复结果正确。

**复杂度**

- 询问次数：n = 2 时为 1，其余情况均为 n−1。
- 每次询问输出 n 个编号、读取 n−1 个二进制字符，总交互量为 O(n²)。
- 本地计算时间为 O(n²)。
- 保存点对状态所需空间为 O(n²)。

所有测试的 n² 之和不超过 10^6，满足数据范围。

**边界与易错点**

1. **n = 2 单独处理**：两个反向边会形成长度为 2 的有向环，其无向化不是普通简单环，不应直接套用偶数分支的无向度数证明。
2. **相邻关系有方向**：询问 P 不能代替询问其逆序。
3. **候选环必须包含全部已确认边**：仅仅找到某个环没有意义。
4. **度数方程通过还不够**：还必须检查连通性和所有已确认边的方向，排除多个小环或方向不一致的情况。
5. **构造最后一次询问时按整条链拼接**：不能打乱要求同时检查的 H 中未确认边。
6. **恢复时必须执行前驱、后继冲突过滤**：未被询问的边不一定仍可使用。
7. **每次输出后立即刷新**，包括最终答案；最终报告后直接读取下一组 n，不额外读取不存在的判定信息。
8. 代码只读取题目规定的交互回复，不读取隐藏排列；遇到输入结束或非法回复时立即结束。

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

vector<int>mp(int k,int shift) {
    vector<int>p;
    p.reserve(k);
    for(int i=0;i<k/2;++i) {
        p.push_back((i+shift)%k);
        p.push_back((k-1-i+shift)%k);
    }
    return p;
}

struct Solver {
    int n;
    vector<vector<int>>state;
    vector<int>nxt,pre;

    explicit Solver(int n)
        :n(n),state(n,vector<int>(n,-1)),nxt(n,-1),pre(n,-1) {
        for(int i=0;i<n;++i) {
            state[i][i]=0;
        }
    }

    bool ask(const vector<int>&q) {
        printf("%c",'?');
        for(int v:q) {
            printf(" %d",v+1);
        }
        (printf("\n"),fflush(stdout));

        string s;
        if(!((read(s)))) {
            return false;
        }
        if(s=="-1" || (int)s.size()!=n-1) {
            return false;
        }
        for(int i=0;i+1<n;++i) {
            if(s[i]!='0' && s[i]!='1') {
                return false;
            }
            int u=q[i],v=q[i+1];
            state[u][v]=s[i]-'0';
            if(s[i]=='1') {
                nxt[u]=v;
                pre[v]=u;
            }
        }
        return true;
    }

    void ans(const vector<int>&a) const {
        printf("%c",'!');
        for(int v:a) {
            printf(" %d",v+1);
        }
        (printf("\n"),fflush(stdout));
    }

    // Return the successor array of the unique compatible Hamiltonian cycle,
    // or an empty vector if no such cycle exists.
    vector<int>fc(const vector<int>&p) const {
        vector<vector<int>>adj(n);
        auto ae=[&](int u,int v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        };

        for(int u=0;u<n;++u) {
            if(nxt[u]!=-1) {
                ae(u,nxt[u]);
            }
        }

        int l=0;
        for(int i=0;i<n;++i) {
            int v=p[i];
            int deg=(nxt[v]!=-1)+(pre[v]!=-1);
            int need=2-deg-l;
            if(i==n-1) {
                if(need!=0) {
                    return {};
                }
            }
            else {
                if(need<0 || need>1) {
                    return {};
                }
                if(need==1) {
                    ae(p[i],p[i+1]);
                }
                l=need;
            }
        }

        for(int v=0;v<n;++v) {
            if(adj[v].size()!=2) {
                return {};
            }
        }

        int start=-1;
        for(int v=0;v<n;++v) {
            if(nxt[v]!=-1) {
                start=v;
                break;
            }
        }
        if(start==-1) {
            return {};
        }

        vector<int>order,seen(n,0);
        int cur=start,pre1=-1;
        for(int step=0;step<n;++step) {
            if(seen[cur]) {
                return {};
            }
            seen[cur]=1;
            order.push_back(cur);
            int to;
            if(step==0) {
                to=nxt[cur];
            }
            else {
                to=(adj[cur][0]==pre1?adj[cur][1]:adj[cur][0]);
            }
            pre1=cur;
            cur=to;
        }
        if(cur!=start) {
            return {};
        }

        vector<int>cn(n,-1);
        for(int i=0;i<n;++i) {
            cn[order[i]]=order[(i+1)%n];
        }
        for(int v=0;v<n;++v) {
            if(nxt[v]!=-1 && nxt[v]!=cn[v]) {
                return {};
            }
        }
        return cn;
    }

    vector<int>qfc(const vector<int>&cn) const {
        vector<int>rn(n,-1),rp(n,-1);
        for(int v=0;v<n;++v) {
            if(nxt[v]==-1) {
                int u=cn[v];
                rn[v]=u;
                rp[u]=v;
            }
        }

        vector<int>q;
        q.reserve(n);
        for(int v=0;v<n;++v) {
            if(rp[v]==-1) {
                for(int u=v;u!=-1;u=rn[u]) {
                    q.push_back(u);
                }
            }
        }
        return q;
    }

    vector<int>re() const {
        vector<int>to(n,-1),from(n,-1);
        for(int u=0;u<n;++u) {
            for(int v=0;v<n;++v) {
                if(state[u][v]==0) {
                    continue;
                }
                if(nxt[u]!=-1 && nxt[u]!=v) {
                    continue;
                }
                if(pre[v]!=-1 && pre[v]!=u) {
                    continue;
                }
                if(to[u]!=-1 || from[v]!=-1) {
                    return {};
                }
                to[u]=v;
                from[v]=u;
            }
        }

        int start=-1;
        for(int v=0;v<n;++v) {
            if(from[v]==-1) {
                if(start!=-1) {
                    return {};
                }
                start=v;
            }
        }
        if(start==-1) {
            return {};
        }

        vector<int>a,seen(n,0);
        for(int v=start;v!=-1;v=to[v]) {
            if(seen[v]) {
                return {};
            }
            seen[v]=1;
            a.push_back(v);
        }
        if((int)a.size()!=n) {
            return {};
        }
        return a;
    }

    bool solve() {
        if(n==2) {
            if(!ask(vector<int>{0,1})) {
                return false;
            }
            if(nxt[0]==1) {
                ans(vector<int>{0,1});
            }
            else {
                ans(vector<int>{1,0});
            }
            return true;
        }

        if(n%2==1) {
            int k=n-1;
            int special=n-1;
            for(int s=0;s<k/2;++s) {
                vector<int>p=mp(k,s);
                vector<int>q=p;
                q.push_back(special);
                if(!ask(q)) {
                    return false;
                }
                reverse(p.begin(),p.end());
                q=p;
                q.push_back(special);
                if(!ask(q)) {
                    return false;
                }
            }

            vector<vector<int>>chains;
            for(int v=0;v<n;++v) {
                if(pre[v]==-1) {
                    vector<int>chain;
                    for(int u=v;u!=-1;u=nxt[u]) {
                        chain.push_back(u);
                    }
                    chains.push_back(move(chain));
                }
            }
            if(chains.size()==2 && chains[1].back()==special) {
                swap(chains[0],chains[1]);
            }
            vector<int>a;
            for(const auto&chain:chains) {
                a.insert(a.end(),chain.begin(),chain.end());
            }
            if((int)a.size()!=n) {
                return false;
            }
            ans(a);
            return true;
        }

        vector<int>reserved=mp(n,0);
        for(int s=1;s<n/2;++s) {
            vector<int>p=mp(n,s);
            if(!ask(p)) {
                return false;
            }
            reverse(p.begin(),p.end());
            if(!ask(p)) {
                return false;
            }
        }

        vector<int>cn=fc(reserved);
        vector<int>lq;
        if(cn.empty()) {
            lq=reserved;
        }
        else {
            lq=qfc(cn);
        }
        if((int)lq.size()!=n) {
            return false;
        }
        if(!ask(lq)) {
            return false;
        }

        vector<int>a=re();
        if((int)a.size()!=n) {
            return false;
        }
        ans(a);
        return true;
    }
};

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
        Solver solver(n);
        if(!solver.solve()) {
            return 0;
        }
    }
    return 0;
}
```
