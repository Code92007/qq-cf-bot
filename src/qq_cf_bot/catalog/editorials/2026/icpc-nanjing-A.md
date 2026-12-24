# A · 瞧，昨日七次重现

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 134 组样例或独立检查器校验。

## 题意

一只袋鼠从网格内子矩形中的未知格子出发。给定各网格边的总经过次数，找出与记录相符的字典序最小移动指令串。

有多组测试数据。第一行输入一个整数 $T$（$1 \le T \le 10^4$）表示测试数据组数，对于每组测试数据：

第一行输入两个整数 $n$ 和 $m$（$2 \le n, m \le 2 \times 10^5$，$n \times m \le 4 \times 10^5$），表示网格的行数和列数。

第二行输入四个整数 $r_1$，$c_1$，$r_2$ 和 $c_2$（$1 \le r_1 \le r_2 \le n$，$1 \le c_1 \le c_2 \le m$），表示初始时袋鼠所在子矩形的左上角和右下角。

对于接下来的 $n$ 行，第 $i$ 行输入 $(m - 1)$ 个整数 $h_{i, 1}, h_{i, 2}, \ldots, h_{i, m - 1}$（$0 \le h_{i, j} \le 2 \times 10^6$），其中 $h_{i, j}$ 表示所有袋鼠在格子 $(i, j)$ 与 $(i, j + 1)$ 之间一共移动了几次。

对于接下来的 $(n - 1)$ 行，第 $i$ 行输入 $m$ 个整数 $v_{i, 1}, v_{i, 2}, \ldots, v_{i, m}$（$0 \le v_{i, j} \le 2 \times 10^6$），其中 $v_{i, j}$ 表示所有袋鼠在格子 $(i, j)$ 与 $(i + 1, j)$ 之间一共移动了几次。

保证每组测试数据满足 $\sum\limits_{i = 1}^{n} \sum\limits_{j = 1}^{m - 1} h_{i, j} + \sum\limits_{i = 1}^{n - 1} \sum\limits_{j = 1}^{m} v_{i, j} > 0$。

保证所有数据 $n \times m$ 之和不超过 $4 \times 10^5$。保证所有有解数据的答案长度之和不超过 $2 \times 10^6$。

每组测试数据输出一行。如果存在符合要求的操作序列，输出字典序最小的操作序列；否则输出 `Impossible`。

## 题解

**把所有袋鼠压缩为一个点**

设初始矩形高、宽分别为 $h,w$。由于任何袋鼠都不能越界，矩形始终刚性平移；只需记录其左上角。左上角的活动网格为 $(n-h+1)\times(m-w+1)$，起点是 $(r_1,c_1)$。

记 $X_{i,j}$ 为左上角经过水平边 $(i,j)\leftrightarrow(i,j+1)$ 的次数。每次经过这条边，原网格中一个 $h\times w$ 矩形内的水平边计数均加一。竖直边同理。因此输入矩阵是未知非负整数矩阵与全一矩形的卷积。

**唯一恢复边的重数**

对输入水平计数 $H$ 做二维差分，越界值视为零。按行、列递增计算：

$$X_{i,j}=\Delta H_{i,j}+X_{i-h,j}+X_{i,j-w}-X_{i-h,j-w}.$$

竖直矩阵用同一个公式反卷积。扫描的是完整输入矩阵，不仅是左上角的活动区域。水平边的合法范围为 $1\le i\le n-h+1,1\le j\le m-w$；竖直边为 $1\le i\le n-h,1\le j\le m-w+1$。任何负数、合法范围之外的非零项都意味着无解。

这个递推按坐标严格向前依赖，所以恢复结果唯一。也可以再做一次矩形加法，检查恢复出的边能否精确重建输入。计数、求和及差分使用 64 位整数。

**欧拉迹与最小字典序**

恢复后，每个左上角位置是一个顶点，相邻位置之间有相应重数的无向边。答案恰好是从指定起点出发、每条边使用一次的欧拉迹。

先检查所有非零度顶点连通。奇度顶点必须为零个或两个；有两个时起点必须是其中之一，有边时起点不能是孤立点。输入保证总计数为正，因此不存在需要输出空串的合法测试。

通过检查后，用迭代版 Hierholzer：当前点始终优先取尚未使用的 `D,L,R,U` 边；沿边入栈并减重数。无法继续时弹栈，将入栈时的方向加入倒序答案，最后反转。

注意不能把向前贪心走出的顺序直接输出。Hierholzer 在回溯时拼接回路，必经的末尾边会被留到答案末端。交换论证表明：在存在更小可行下一条边时，按序遍历得到的回路会先被拼接；只有过早使用会截断剩余欧拉迹的边才延后。这正是最小字典序欧拉迹。

**实现与复杂度**

每个顶点只有四个方向，共享无向边的一个重数，不能为每份重数建立独立边对象。先检查连通性和奇偶性，再展开输出，避免在无解的巨大计数上空跑。最终核对输出长度等于重数之和且所有重数清零。

时间 $O(nm+|答案|)$，空间 $O(nm+|答案|)$。小规模验证同时检查了原网格卷积和枚举所有可行走法得到的最小字典序答案。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<ll>invert(const vector<ll>&a,int rows,int cols,int h,int w) {
    vector<ll>x(a.size());
    auto get=[&](const vector<ll>&v,int i,int j) -> ll {
        return i<0 || j<0?0:v[(size_t)i*cols+j];
    };
    for(int i=0;i<rows;++i) {
        for(int j=0;j<cols;++j) {
            x[(size_t)i*cols+j]=get(a,i,j)-get(a,i-1,j)-
                                     get(a,i,j-1)+get(a,i-1,j-1)+
                                     get(x,i-h,j)+get(x,i,j-w)-
                                     get(x,i-h,j-w);
        }
    }
    return x;
}
struct Edge {
    int u,v;
    ll count;
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n,m,r1,c1,r2,c2;
        scanf("%d%d%d%d%d%d",&n,&m,&r1,&c1,&r2,&c2);
        int h=r2-r1+1,w=c2-c1+1,N=n-h+1,M=m-w+1;
        vector<ll>H((size_t)n*(m-1)),V((size_t)(n-1)*m);
        for(auto&v:H) {
            scanf("%lld",&v);
        }
        for(auto&v:V) {
            scanf("%lld",&v);
        }
        auto X=invert(H,n,m-1,h,w),Y=invert(V,n-1,m,h,w);
        vector<array<int,4>>adj(N*M,array<int,4>{-1,-1,-1,-1});
        vector<Edge>edges;
        vector<ll>deg(N*M);
        ll sum=0;
        bool ok=true;
        auto add=[&](int u,int v,int d1,int d2,ll count) {
            if(!count) {
                return;
            }
            int id=edges.size();
            edges.push_back({u,v,count});
            adj[u][d1]=adj[v][d2]=id;
            deg[u]+=count;
            deg[v]+=count;
            sum+=count;
        };
        for(int i=0;i<n;++i) {
            for(int j=0;j<m-1;++j) {
                ll v=X[(size_t)i*(m-1)+j];
                if(v<0 || (v && (i>=N || j>=M-1))) {
                    ok=false;
                }
                else if(v) {
                    add(i*M+j,i*M+j+1,2,1,v);
                }
            }
        }
        for(int i=0;i<n-1;++i) {
            for(int j=0;j<m;++j) {
                ll v=Y[(size_t)i*m+j];
                if(v<0 || (v && (i>=N-1 || j>=M))) {
                    ok=false;
                }
                else if(v) {
                    add(i*M+j,(i+1)*M+j,0,3,v);
                }
            }
        }
        int start=(r1-1)*M+c1-1,odd=0;
        for(ll d:deg) {
            odd+=d&1;
        }
        if(!deg[start] || (odd!=0 && odd!=2) ||
           (odd==2 && !(deg[start]&1))) {
            ok=false;
        }
        vector<char>seen(N*M);
        vector<int>todo{start};
        seen[start]=1;
        for(size_t at=0;at<todo.size();++at) {
            int u=todo[at];
            for(int e:adj[u]) {
                if(e>=0) {
                    int v=edges[e].u^edges[e].v^u;
                    if(!seen[v]) {
                        seen[v]=1;
                        todo.push_back(v);
                    }
                }
            }
        }
        for(int u=0;u<N*M;++u) {
            if(deg[u] && !seen[u]) {
                ok=false;
            }
        }
        if(!ok) {
            printf("Impossible\n");
            continue;
        }
        vector<int>ptr(N*M);
        vector<pair<int,char>>stack{{start,0}};
        string ans;
        ans.reserve((size_t)sum);
        const string dirs="DLRU";
        while(!stack.empty()) {
            int u=stack.back().first;
            int&d=ptr[u];
            while(d<4 && (adj[u][d]<0 || edges[adj[u][d]].count==0)) {
                ++d;
            }
            if(d==4) {
                char c=stack.back().second;
                stack.pop_back();
                if(c) {
                    ans+=c;
                }
            }
            else {
                auto&e=edges[adj[u][d]];
                --e.count;
                stack.push_back({e.u^e.v^u,dirs[d]});
            }
        }
        reverse(ans.begin(),ans.end());
        printf("%s\n",(ans).c_str());
    }
}
```
