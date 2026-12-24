# J · 联合搬迁

本版验证：C++17 编译通过，通过原题的 2 组样例和 5000 组独立枚举团队划分对拍；另检查了 30 万员工、单团队、全为单人团队及混合团队的规模。这里只记录本地验证，尚无当前源码的在线 AC 记录。

## 题意

数轴上有 $n$ 名员工，分为 $k$ 个非空团队。选择两个集合点，并将每个团队整体分配到其中一个集合点，最小化所有员工到对应集合点的距离之和。允许一个集合点不分配任何团队。

输入多组数据。每组先给出 $n,k$，再逐个给出团队人数及其成员的住址；$1\le k\le n\le3\times10^5$，住址是 $[1,10^7]$ 中的整数，可以重复。所有测试的 $n$ 之和不超过 $3\times10^5$。

输出每组数据的最小距离总和。

## 题解

**固定集合点后，各个团队独立选择**

设第 $i$ 个团队的住址多重集为 $S_i$，令

$$F_i(x)=\sum_{p\in S_i}|p-x|.$$

固定两个集合点 $x\le y$ 后，该团队的最优代价为 $\min(F_i(x),F_i(y))$。因此，我们要求

$$\min_{x\le y}C(x,y),\qquad C(x,y)=\sum_i\min(F_i(x),F_i(y)).$$

固定团队分配后，每一组的最优集合点可以取成员住址的中位数。因此，只需考虑输入中出现过的不同坐标，排序后记为 $v_0<\cdots<v_{D-1}$。

每个团队内部排序并预处理前缀和，可以在 $O(\log |S_i|)$ 内计算一次 $F_i(x)$。但若对每一对集合点分别枚举团队，仍然太慢。

**利用最优右集合点的单调性**

对于 $a_1\le a_2\le b_1\le b_2$，有

$$C(v_{a_1},v_{b_1})+C(v_{a_2},v_{b_2})
\le C(v_{a_1},v_{b_2})+C(v_{a_2},v_{b_1}).$$

只需对每个团队分别证明。$F_i$ 在中位数左侧不增、右侧不减：若中位数在 $v_{a_2}$ 左边，则 $F_i(v_{a_2})\le F_i(v_{b_1})\le F_i(v_{b_2})$；若在 $v_{b_1}$ 右边，则 $F_i(v_{a_1})\ge F_i(v_{a_2})\ge F_i(v_{b_1})$；若在中间，则两对外侧值分别满足 $F_i(v_{a_1})\ge F_i(v_{a_2})$ 和 $F_i(v_{b_1})\le F_i(v_{b_2})$。在这三种情况下展开两个最小值，均得到上述不等式。

于是，左集合点从左向右移动时，取最左位置打破平局的最优右集合点不会左移。可以按左集合点分治：扫描中间行的候选右集合点，找到最优列，再缩小左右子问题的候选列区间。

**同一层的查询放在一起计算**

单独计算每个代价仍要扫描全部团队。将分治树同一层的所有候选对按顺序排列，得到

$$(x_0,y_0),(x_1,y_1),\ldots,(x_{Q-1},y_{Q-1}).$$

这里使用实际坐标，且 $x_j\le y_j$。由于相邻分治节点的候选列区间只会共享端点，两列坐标都单调不减，而且每层只有 $Q=O(D)$ 个查询。

对一个团队，随着两个集合点同时右移，它只需从“去右边”切换到“去左边”一次。设该团队的下中位数为 $\mu$：

- 当 $y_j<\mu$ 时，去右边不会更差，统一选择右边。
- 当 $y_j\ge\mu$ 且 $x_j<\mu$ 时，$F_i(x_j)$ 不增，而 $F_i(y_j)$ 不减，比较结果最多改变一次。
- 当 $x_j\ge\mu$ 时，去左边不会更差。

因此可以二分首次切换的位置 $t_i$。这里第一种情况即使两点重合也选择右边，是为了让平局规则保持单调。

**用三个差分数组批量修正代价**

先假设所有团队都去右集合点，查询 $j$ 的总代价为

$$H(y_j)=\sum_{\text{所有员工 }p}|p-y_j|.$$

将全体住址排序后，用人数和坐标前缀和即可求出所有 $H(v_b)$。

团队 $i$ 只需在查询后缀 $j\ge t_i$ 上增加 $F_i(x_j)-F_i(y_j)$。进一步拆到每名住址为 $p$ 的员工，其贡献为

$$|x_j-p|-|y_j-p|=
\begin{cases}
y_j-x_j,&y_j<p,\\
2p-x_j-y_j,&x_j<p\le y_j,\\
x_j-y_j,&p\le x_j.
\end{cases}$$

由于 $x_j,y_j$ 都单调，每名员工只会依次经过这三个区间。在与 $j\ge t_i$ 取交后，分别对 $x_j$ 的系数、$y_j$ 的系数、常数项做区间差分即可。每名员工只有常数次修改。

所有住址已离散化，可以用双指针一次求出每个住址在 $x_j,y_j$ 中的分界位置。最后扫描三个差分数组，就能恢复本层全部候选对的真实代价。

**正确性**

最优集合点可以取输入坐标，固定集合点后的团队独立选择与原问题完全等价。四边形不等式保证分治缩小候选列时不会遗漏最优位置。

每层计算先计入所有团队去右边的代价，再且仅在该团队应选左边的查询后缀上加入差值。员工贡献的三段表达式是绝对值的直接展开，差分累加得到的每个查询代价因此恰好为 $C(x_j,y_j)$。分治最终处理每个左集合点的最优右集合点，所取最小值就是全局最优答案。

**复杂度**

每层二分切换位置需要

$$O\left(\log D\sum_i\log(|S_i|+1)\right)=O(n\log D),$$

其余批量处理为 $O(n+D)$。分治共有 $O(\log D)$ 层，总时间 $O(n\log^2 n)$，空间 $O(n)$。距离总和与差分常数项均使用 `ll`。

## 代码

独立源码：`solutions/icpc_chengdu_2026/J.cpp`。

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=3e5+10,M=6e5+10;
const ll INF=0x3f3f3f3f3f3f3f3fll;
struct node{
    int l,r,x,y,mid,st,ed;
};
int n,k,d,tot,a[N],cnt[N],px[N],py[N];
ll sum[N],all[N],dx[M],dy[M],dc[M];
vector<int> g[N],pos[N],qx,qy;
vector<ll> pre[N];
vector<node> cur,nxt;
ll cost(int id,int x){
    int p=upper_bound(g[id].begin(),g[id].end(),x)-g[id].begin();
    int m=g[id].size();
    return (ll)x*p-pre[id][p]+pre[id][m]-pre[id][p]-(ll)x*(m-p);
}
void add(int l,int r,ll x,ll y,ll c){
    if(l>=r)return;
    dx[l]+=x;dx[r]-=x;
    dy[l]+=y;dy[r]-=y;
    dc[l]+=c;dc[r]-=c;
}
ll solve(){
    cur.clear();
    cur.push_back({0,d-1,0,d-1,0,0,0});
    ll ans=INF;
    while(!cur.empty()){
        qx.clear();qy.clear();
        for(auto &u:cur){
            u.mid=(u.l+u.r)/2;
            u.st=qx.size();
            for(int j=max(u.mid,u.x);j<=u.y;++j){
                qx.push_back(u.mid);
                qy.push_back(j);
            }
            u.ed=qx.size();
        }
        int q=qx.size(),x=0,y=0;
        for(int i=0;i<d;++i){
            while(x<q && qx[x]<i){
                ++x;
            }
            while(y<q && qy[y]<i){
                ++y;
            }
            px[i]=x;py[i]=y;
        }
        memset(dx,0,sizeof(ll)*(q+1));
        memset(dy,0,sizeof(ll)*(q+1));
        memset(dc,0,sizeof(ll)*(q+1));
        for(int i=0;i<k;++i){
            int l=0,r=q,mu=g[i][(g[i].size()-1)/2];
            while(l<r){
                int mid=(l+r)/2;
                bool ok=a[qy[mid]]>=mu;
                if(ok)ok=cost(i,a[qx[mid]])<=cost(i,a[qy[mid]]);
                if(ok)r=mid;
                else l=mid+1;
            }
            if(l==q)continue;
            for(int &p:pos[i]){
                int x=px[p],y=py[p];
                add(l,y,-1,1,0);
                add(max(l,y),x,-1,-1,2ll*a[p]);
                add(max(l,x),q,1,-1,0);
            }
        }
        ll xw=0,yw=0,cw=0;
        for(int i=0;i<q;++i){
            xw+=dx[i];yw+=dy[i];cw+=dc[i];
            dc[i]=all[qy[i]]+xw*a[qx[i]]+yw*a[qy[i]]+cw;
        }
        nxt.clear();
        for(auto &u:cur){
            int best=u.st;
            for(int i=u.st+1;i<u.ed;++i){
                if(dc[i]<dc[best])best=i;
            }
            ans=min(ans,dc[best]);
            int p=qy[best];
            if(u.l<u.mid)nxt.push_back({u.l,u.mid-1,u.x,p,0,0,0});
            if(u.mid<u.r)nxt.push_back({u.mid+1,u.r,p,u.y,0,0,0});
        }
        cur.swap(nxt);
    }
    return ans;
}
int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d%d",&n,&k);
        tot=0;
        for(int i=0;i<k;++i){
            int m;
            scanf("%d",&m);
            g[i].resize(m);
            pos[i].resize(m);
            pre[i].assign(m+1,0);
            for(int &x:g[i]){
                scanf("%d",&x);
                a[tot++]=x;
            }
            sort(g[i].begin(),g[i].end());
            for(int j=0;j<m;++j){
                pre[i][j+1]=pre[i][j]+g[i][j];
            }
        }
        sort(a,a+n);
        d=unique(a,a+n)-a;
        memset(cnt,0,sizeof(int)*d);
        for(int i=0;i<k;++i){
            for(int j=0;j<(int)g[i].size();++j){
                int p=lower_bound(a,a+d,g[i][j])-a;
                pos[i][j]=p;
                ++cnt[p];
            }
        }
        ll s=0;
        int c=0;
        for(int i=0;i<d;++i){
            sum[i]=s;
            s+=(ll)a[i]*cnt[i];
        }
        for(int i=0;i<d;++i){
            all[i]=(ll)a[i]*c-sum[i]+s-sum[i]-(ll)a[i]*(n-c);
            c+=cnt[i];
        }
        printf("%lld\n",solve());
        for(int i=0;i<k;++i){
            g[i].clear();pos[i].clear();pre[i].clear();
        }
    }
    return 0;
}
```
