# K · 狼人二

本版通过 C++17 编译、原题样例、18,842 个独立排名枚举询问和四位全集的 524,288 个询问。两组 20 万个元素、20 万次询问的 60 位压力测试均符合预期，Linux GCC -O2 用时 1.84 秒和 1.29 秒。

## 题意

给定一个互不相同的整数数组，每个整数可写成恰好 $m$ 位的二进制串。指定一个位的排列后，按照该位序从高优先级到低优先级比较两个数，遇到第一个不同位时让 $0$ 在前。若一个元素子集在所有位序下排序后占据相同的下标集合，就称它为锚定集。

输入 $n,m,q$ 和数组 $a_1,\ldots,a_n$，其中 $n,q\le2\times10^5$，$1\le m\le60$，$0\le a_i<2^m$。接下来每个询问给出 $l,r,t$，满足 $1\le l\le t\le r\le n$。

每次只考虑子数组 $a_l,\ldots,a_r$，输出包含 $a_t$ 的最小锚定集的大小。

## 题解

**将锚定集变成不变的颜色序列**

可以建立一个二分图，左侧是元素，右侧是下标。如果某个位序能让元素出现在某下标，就把它们相连。锚定集恰好是若干连通分量的元素集合之并。每个分量给一个颜色，所有位序得到的颜色序列就完全相同。这也说明只要刻画这种不变的颜色序列，就能找出最小锚定集。

把每个二进制数视为其 $1$ 位集合。如果两个集合有包含关系，它们的顺序不随位序变化。把所有互不包含的元素相连，得到不可比图。不同不可比分量之间的元素两两可比，而且包含方向一致。因为一个元素若放在一条不可比边两个端点的中间，这两个端点就会变成可比。沿路径传递即可得到方向一致的结论。因此各分量按数值顺序形成固定的连续段，可以独立处理。

以下只考虑一个大小大于一的不可比分量。删去所有恒定列，并将完全相同的位列合并。恒定列不会参与比较，重复列中只会用到优先级最高的一列，所以这些操作不改变可得到的排序。

我们将证明，这个分量只有两种情况。

- 在归一化的位列上，元素集合是若干完整置位数层的并。每个置位数层恰好是一个最小锚定集。
- 所有元素属于同一个最小锚定集。

**交换相邻两位**

给定任意不变的颜色序列。按某组列的取值限制到一个子立方体，只要把那些列放在最前，这个子立方体就占据一个固定区间。因此其内部的颜色序列也不依赖剩余列的顺序。

在任意这样的子立方体里取两列 $i,j$，把它们放在最前。交换两列只会互换 $10$ 组 $A$ 与 $01$ 组 $B$ 的位置。对任意后缀位序，两个组的颜色字 $U,V$ 满足 $UV=VU$。若两个组均非空，可从较长字中消去较短的共同前缀，再对余下的字使用同样的等式。反复消去，得到二者都是同一个短字的整数次重复，所以每种颜色的占比相同。固定任意部分后缀位后，同样成立。

我们先证明一个更强的性质。在 $A,B$ 非空且多色时，除去各自在后缀中的恒定位，二者具有相同的有色点集。

给后缀的每一位一个变量。记 $P_A$ 为 $A$ 的多重线性生成多项式，每个点的单项式系数为一。把颜色用互不相同的正整数表示，令 $Q_A$ 将系数替换为该点的颜色。对 $B$ 同理定义。考察

$$
D=Q_A P_B-Q_B P_A.
$$

每个变量在 $D$ 中的次数不超过二。固定该位为 $0$ 对应取常数项，固定为 $1$ 对应取二次项，放开该位对应代入一。上面的占比等式说明，对每个变量任选这三种操作，最后结果都是零。它们是二次多项式空间的三个独立线性取值，所以 $D$ 恒等于零。

把公共比值 $Q_A/P_A=Q_B/P_B$ 约分为 $F/G$。存在多项式 $P,Q$ 满足

$$
P_A=GP,\qquad Q_A=FP,\qquad
P_B=GQ,\qquad Q_B=FQ.
$$

由于 $P_A$ 多重线性，$G,P$ 的变量集合互不相交，$P_B$ 也一样。又因为 $Q_A$ 的每一维次数不超过 $P_A$，$F$ 只依赖 $G$ 的变量。乘积中每个单项式只有一个来源，因此 $A$ 是 $G$ 上的有色点集和 $P$ 上的无色点集的直积，颜色由 $F/G$ 的对应系数比给出。$B$ 也是同一有色点集与另一个无色点集的直积。

如果无色点集有 $k>1$ 个点，先比较其变量会把有色核的颜色字重复 $k$ 次。先比较有色核的变量，则是把其中每个字符拉伸为 $k$ 个相同字符。有色核是多色的，这两种顺序的开头同色段长度不同，违反 $A$ 自身的颜色字不变。于是两个无色点集都只有一个点。这就证明了所需性质，也直接得到多色的 $A,B$ 大小相等。

**多色时确实可以对换两列**

按上一步，若多色的 $A,B$ 在后缀中有区别，只能是某些固定列。假设列 $k$ 在 $A=10$ 中恒为零，在 $B=01$ 中恒为一，另外一种方向可交换 $i,j$ 处理。

若存在 $C=(i,j,k)=(0,0,1)$ 的点，固定 $j=0$，交换 $i,k$ 可知 $C$ 和 $A$ 也有相同的彩色多项式比值。它们共享同一有色核，而且其余变量固定。由于 $k$ 在 $B$ 中恒为一，限制到 $i=0,k=1$ 后恰好得到 $B$ 和 $C$ 两组。先比较 $j$ 会连续得到两份有色核的颜色字，先比较有色核的变量会把每个字符拉伸两倍，仍然矛盾。因此 $C$ 为空。同理 $(i,j,k)=(1,1,0)$ 也不存在。

于是列 $k$ 与列 $j$ 完全相同，已经在归一化时合并。不同的有效列之间不存在上述固定值区别。这说明只要 $10,01$ 两组非空且多色，对换两列就是原元素集合的对称。

任何这样的列对称都会把元素映到同一锚定分量，因为相应交换位序后，两个元素可占据同一个排序下标。

**非单色分量的列计数相等**

对列也建立不可比图。一列视为所有该位为一的行的集合，按包含关系比较。若列不可比图有几个分量，它们之间依包含关系排成一列。每个非恒定行只能在一个列分量里同时出现零和一，之前的列分量全为零，之后全为一。在不同列分量里变化的行两两可比。而一个在每个列分量上均恒定的行与所有行可比。既然当前行不可比图连通，所有行只能在同一个列分量里变化，其余列又已经排除了恒定列。因此列不可比图连通。

记 $D_{ij}$ 为两列 $i,j$ 取值不同的行集。若 $i,j$ 不可比且一的个数不同，$10,01$ 两组非空且不等长。上一步说明 $D_{ij}$ 必为同一颜色。

考虑两条这样的边 $i,j$ 与 $i,k$。若其颜色不同，则 $D_{ij},D_{ik}$ 不相交。$j,k$ 的两个交换组于是各包含这两种颜色。一方面它们须等长，另一方面来自 $D_{ij}$ 的颜色在这两个组中数量相同。这意味着 $i,j$ 的 $10$ 与 $01$ 数量相等，与两列一的个数不同矛盾。因此两条相接的异计数边同色。

把一的个数相同的列分组。若一条异计数边 $i,j$ 的颜色为 $c$，则和 $j$ 同计数的每一列 $k$ 都满足 $D_{jk}$ 为颜色 $c$。

- 若 $i,k$ 不可比，则 $D_{ik}$ 同样是颜色 $c$，且 $D_{jk}\subseteq D_{ij}\cup D_{ik}$。
- 若 $i,k$ 可比，$j,k$ 的两个交换组中，有一个完全包含在 $D_{ij}$ 里。既然这一组全为颜色 $c$，另一组也只能是颜色 $c$。

故同计数组中的所有列差都同色，接到该组的不同异计数边颜色也相同。单列组可直接用相接边的结论。若存在不止一个计数组，列不可比图的连通性就迫使所有列不可比边的列差都同色。当前每一行都既有零又有一，否则与所有行可比，所以每一行都在某条列不可比边的列差中。于是整个分量同色。

因此，有多个锚定类的不可比分量中，所有有效列的一的个数相同。

**从列对称得到完整层**

有效列互不相同，计数相等时必两两不可比。连一条列边表示这一对列的对换不是元素集合的对称。每条这样的边 $i,j$ 的 $D_{ij}$ 必须同色，否则上面已经证明对换是真实对称。

两条相接的这种边也必须同色。如果 $D_{ij}$ 和 $D_{ik}$ 异色，它们就不相交，而 $D_{jk}$ 是这二者的并，包含两种颜色。由此 $j,k$ 能真实对换，却会把一部分 $D_{ij}$ 映入异色的 $D_{ik}$，产生矛盾。

假设存在一条非对称边。如果这个图不连通，所有跨分量的对换都是真实对称。跨分量边构成连通图，而连通图上的换位生成所有列排列。因此所有换位都是对称，矛盾。于是非对称边组成的图连通，边的列差都是同一颜色。每行都既有零又有一，沿图中路径必在一条边的列差中，故整个分量同色。

这证明了如果存在多个锚定类，元素集合就对所有列排列封闭。一个含有某置位数的集合必须含有该层所有值。对于这样的集合，所有位序的排序只相差一个整体列置换，置位数不变。同一置位数的点可通过列置换相互到达，所以每个完整层恰好对应一个锚定分量。

**区间询问**

把数按普通数值大小离散成排名。对一位 $b$，在询问区间内找最小的该位为一的排名 $u_b$，以及最大的该位为零的排名 $v_b$。如果 $u_b<v_b$，两端构成一条不可比边，而且介于两端的每个元素都与至少一个端点不可比。任意不可比的数值有序对，也一定被某一位产生的区间覆盖。因此合并这些重叠区间即可得到目标元素所在分量的数值边界 $[L,R]$。

对每一位，把极值查询按原询问的右端点离线处理。扫描数组，用单调栈维护极值的候选位置。当较优元素弹掉栈顶时，令并查集代表所指的最优位置改为当前值。这可以用均摊近似常数时间回答一个固定列的区间极值。

目标分量中存在一位为一，当且仅当 $u_b\le R$。如果这个一出现在更早的分量，由跨分量包含关系可知目标分量全是这一。类似地，目标分量中存在这一位为零，当且仅当 $v_b\ge L$。由此获得恒定列和有效列。

每个有效列在更早分量全为零，在更晚分量全为一。因此有效列在目标分量内相等，等价于它们在整个原询问区间内相等。各有效列在目标分量的一的计数相等，也等价于在整个询问区间的计数相等。用按列的前缀和检查计数，用列后缀的字典序和相邻列的最长公共前缀判断相等。

从右往左增加一行时，对上一位置的列后缀排序按新的一位做稳定二路划分。新排序中，同一部分相邻两列首次差异的位置，是它们在旧排序之间的相邻差异位置的最小值。两个部分可以各用一次顺序扫描完成，总预处理 $O(nm)$。

**检验完整层**

选择每个有效列组的任意一个代表，设有效组数为 $d$，目标值在这些组上共有 $k$ 个一。若当前分量是若干完整层的并，答案为 $\binom{d}{k}$。否则答案为整个分量的大小。

对每个可能的层，指定一个代表值，由固定列和按顺序取前若干个有效列组构造。查该值是否出现在询问分量中。完整层的假设下，代表值是否出现就等价于该层是否出现。先比较这些层的组合数大小之和与实际分量大小。

再用两组独立的多项式指纹比较集合。为每个原始位取一个随机非零域元素 $r_i$，所有一位相乘得到元素的指纹。所有恒为一的位的因子乘积记为 $F$，一个有效列组里所有原始位的乘积记为 $g_j$。完整的第 $k$ 层的指纹和恰为

$$
F\,[z^k]\prod_{j=1}^d(1+g_j z).
$$

用初等对称多项式递推即可计算。对于高次数，改算 $g_j^{-1}$ 的低次数，并乘全部 $g_j$。只需要算 $\binom d k$ 不超过分量大小的那些次数。

实际的分量集合由原下标区间和数值排名区间共同限制，使用带指纹前缀和的波列矩阵查询。若候选集合和实际集合不同，其单项式和之差是非零的至多 $m$ 次多项式。用两组独立随机值在 $2^{61}-1$ 的素数域上取值，每个询问误判概率至多为 $(m/(2^{61}-2))^2$。

**复杂度**

用 $h$ 表示计算初等对称多项式时最大的低侧或反转后次数。准备过程用 $O(m(n+q)\alpha(n)+n\log n)$ 时间，每次询问另外花 $O(m\log m+\log n+mh)$ 时间。空间为 $O((n+q)m+n\log n)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __uint128_t u128;
typedef pair<int,int> P;
const int N=2e5+10,M=60,K=18;
const ull mod=(1ull<<61)-1;

int n,m,q,a[N],id[N],L[N],R[N],T[N],head[N],nxt[N];
int mi[N][M],mx[N][M],sum[M][N],lc[N][M];
int fa[N],st[N],p[N],sz[N],down[N],c[M+1][M+1];
unsigned char ord[N][M];
ull s[N],seed;

ull mul(ull a,ull b) {
    u128 z=(u128)a*b;
    ull x=(z&mod)+(z>>61);
    return x>=mod?x-mod:x;
}

struct H {
    ull a,b;

    H operator+(H x) const {
        ull u=a+x.a,v=b+x.b;
        return {u>=mod?u-mod:u,v>=mod?v-mod:v};
    }

    H operator-(H x) const {
        return {a>=x.a?a-x.a:a+mod-x.a,b>=x.b?b-x.b:b+mod-x.b};
    }

    H operator*(H x) const {
        return {mul(a,x.a),mul(b,x.b)};
    }

    bool operator==(H x) const {
        return a==x.a && b==x.b;
    }
} h[M],inv[M],f[N];

H power(H a,ull k) {
    H res={1,1};
    while(k) {
        if(k&1)res=res*a;
        a=a*a,k>>=1;
    }
    return res;
}

struct hash64 {
    size_t operator()(ull x) const {
        x+=seed+0x9e3779b97f4a7c15ull;
        x=(x^(x>>30))*0xbf58476d1ce4e5b9ull;
        x=(x^(x>>27))*0x94d049bb133111ebull;
        return x^(x>>31);
    }
};

unordered_map<ull,int,hash64> mp;

struct wavelet {
    int k,mid[K],z[K][N],p[N],q[N];
    H f[K][N];

    void build() {
        while((1<<k)<=n)++k;
        for(int i=0;i<n;++i) {
            p[i]=i+1;
        }
        for(int b=k-1;b>=0;--b) {
            for(int i=0;i<n;++i) {
                bool v=(a[p[i]]>>b&1);
                z[b][i+1]=z[b][i]+!v;
                f[b][i+1]=f[b][i];
                if(!v)f[b][i+1]=f[b][i+1]+::f[p[i]];
            }
            int l=0,r=z[b][n];
            mid[b]=r;
            for(int i=0;i<n;++i) {
                if(a[p[i]]>>b&1)q[r++]=p[i];
                else q[l++]=p[i];
            }
            copy(q,q+n,p);
        }
    }

    pair<int,H> lt(int l,int r,int x) {
        int c=0;
        H s={0,0};
        for(int b=k-1;b>=0 && l<r;--b) {
            int a=z[b][l],b1=z[b][r];
            if(x>>b&1) {
                c+=b1-a;
                s=s+f[b][r]-f[b][l];
                l+=mid[b]-a,r+=mid[b]-b1;
            }
            else l=a,r=b1;
        }
        return {c,s};
    }

    pair<int,H> query(int l,int r,int x,int y) {
        auto [a,p]=lt(l-1,r,x);
        auto [b,q]=lt(l-1,r,y+1);
        return {b-a,q-p};
    }
} tr;

int find(int x) {
    int u=x;
    while(fa[u]!=u) {
        u=fa[u];
    }
    while(x!=u) {
        int y=fa[x];
        fa[x]=u,x=y;
    }
    return u;
}

// For every bit, answer its two numeric extrema offline by right endpoint.
void prep() {
    for(int b=0;b<m;++b) {
        for(int i=1;i<=n;++i) {
            sum[b][i]=sum[b][i-1]+(s[i]>>b&1);
        }
        for(int t=0;t<2;++t) {
            int top=0;
            for(int i=1;i<=n;++i) {
                if((s[i]>>b&1)!=t)p[i]=n;
                else p[i]=t?a[i]:n-1-a[i];
                int u=i;
                fa[i]=i,sz[i]=1;
                while(top && p[st[top]]>p[i]) {
                    int v=find(st[top--]);
                    if(sz[u]<sz[v])swap(u,v);
                    fa[v]=u,sz[u]+=sz[v];
                }
                down[u]=i;
                st[++top]=i;
                for(int j=head[i];j;j=nxt[j]) {
                    int x=p[down[find(L[j])]];
                    if(t)mi[j][b]=x;
                    else mx[j][b]=n-1-x;
                }
            }
        }
    }
}

// Adjacent columns store the first row on which their suffixes differ.
void order() {
    for(int b=0;b<m;++b) {
        ord[n+1][b]=b,lc[n+1][b]=n+1;
    }
    for(int i=n;i>=1;--i) {
        int k=0;
        for(int t=0;t<2;++t) {
            int u=n+1,j=k;
            for(int b=0;b<m;++b) {
                u=min(u,lc[i+1][b]);
                int x=ord[i+1][b];
                if((s[i]>>x&1)!=t)continue;
                ord[i][k]=x;
                lc[i][k]=(k==j && k)?i:u;
                ++k,u=n+1;
            }
        }
        lc[i][0]=n+1;
    }
}

P block(int j) {
    int l=a[T[j]],r=l,k=0;
    P p[M];
    for(int b=0;b<m;++b) {
        if(mi[j][b]<mx[j][b])p[k++]={mi[j][b],mx[j][b]};
    }
    sort(p,p+k);
    int x=-1,y=-1;
    for(int i=0;i<k;++i) {
        auto [u,v]=p[i];
        if(u>y) {
            if(x<=l && l<=y)return {x,y};
            if(u>l)break;
            x=u,y=v;
        }
        else y=max(y,v);
    }
    if(x<=l && l<=y)return {x,y};
    return {l,r};
}

int solve(int j) {
    auto [l,r]=block(j);
    if(l==r)return 1;
    auto [sz,real]=tr.query(L[j],R[j],l,r);
    ull A=0,B=0;
    int w=-1;
    for(int b=0;b<m;++b) {
        if(mi[j][b]>r)continue;
        if(mx[j][b]<l) {
            B|=1ull<<b;
            continue;
        }
        int u=sum[b][R[j]]-sum[b][L[j]-1];
        if(w!=-1 && w!=u)return sz;
        w=u,A|=1ull<<b;
    }

    int d=0,k=0;
    ull S[M];
    H g[M],t[M],fix={1,1},tot={1,1};
    for(int b=0;b<m;++b) {
        if(B>>b&1)fix=fix*h[b];
    }
    int l1=L[j],r1=R[j];
    bool fresh=true;
    for(int i=0;i<m;++i) {
        int b=ord[l1][i];
        if(lc[l1][i]<=r1)fresh=true;
        if(!(A>>b&1))continue;
        if(fresh) {
            S[d]=0,g[d]=t[d]={1,1};
            ++d,k+=(s[T[j]]>>b&1),fresh=false;
        }
        S[d-1]|=1ull<<b;
        g[d-1]=g[d-1]*h[b],t[d-1]=t[d-1]*inv[b];
        tot=tot*h[b];
    }
    if(c[d][k]>=sz)return sz;

    bool ok[M+1];
    int n1=0,h1=0,h2=0;
    ull x=B;
    for(int i=0;i<=d;++i) {
        ok[i]=false;
        if(c[d][i]<=sz) {
            auto it=mp.find(x);
            if(it!=mp.end()) {
                int p=it->second;
                if(l1<=p && p<=r1 && l<=a[p] && a[p]<=r) {
                    ok[i]=true,n1+=c[d][i];
                    if(i*2<=d)h1=max(h1,i);
                    else h2=max(h2,d-i);
                }
            }
        }
        if(i<d)x|=S[i];
    }
    if(n1!=sz || !ok[k])return sz;
    // High degrees use the elementary symmetric sums of inverses.
    H f[M+1],p[M+1];
    fill(f,f+h1+1,H{0,0});
    fill(p,p+h2+1,H{0,0});
    f[0]=p[0]={1,1};
    for(int i=0;i<d;++i) {
        for(int j=min(i+1,h1);j>=1;--j) {
            f[j]=f[j]+f[j-1]*g[i];
        }
        for(int j=min(i+1,h2);j>=1;--j) {
            p[j]=p[j]+p[j-1]*t[i];
        }
    }
    H est={0,0};
    for(int i=0;i<=d;++i) {
        if(!ok[i])continue;
        if(i*2<=d)est=est+f[i];
        else est=est+p[d-i]*tot;
    }
    return est*fix==real?c[d][k]:sz;
}

int main() {
    scanf("%d%d%d",&n,&m,&q);
    for(int i=1;i<=n;++i) {
        scanf("%llu",&s[i]);
        id[i]=i;
    }
    sort(id+1,id+n+1,[&](int i,int j){return s[i]<s[j];});
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    seed=rng();
    mp.reserve(n*2);
    for(int i=1;i<=n;++i) {
        a[id[i]]=i-1;
        mp.emplace(s[i],i);
    }

    uniform_int_distribution<ull> dis(1,mod-1);
    for(int b=0;b<m;++b) {
        h[b]={dis(rng),dis(rng)};
        inv[b]=power(h[b],mod-2);
    }
    for(int i=1;i<=n;++i) {
        f[i]={1,1};
        ull S=s[i];
        while(S) {
            int b=__builtin_ctzll(S);
            f[i]=f[i]*h[b],S&=S-1;
        }
    }
    for(int i=0;i<=m;++i) {
        c[i][0]=c[i][i]=1;
        for(int j=1;j<i;++j) {
            c[i][j]=min(N,c[i-1][j-1]+c[i-1][j]);
        }
    }

    for(int i=1;i<=q;++i) {
        scanf("%d%d%d",&L[i],&R[i],&T[i]);
        nxt[i]=head[R[i]],head[R[i]]=i;
    }
    prep();
    order();
    tr.build();
    for(int i=1;i<=q;++i) {
        printf("%d\n",solve(i));
    }
    return 0;
}
```
