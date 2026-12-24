# K · Kikai No Tsubasa

本版通过 C++17 编译、原题样例图、530 个穷举小图和 1200 个随机图的双进程验证。另检查了 $n=10^5$、$m=5\times10^5$ 的规模数据，其中一组恰好使用 $5\times10^5$ 位。

## 题意

给一张 $n$ 个点的简单无向图和顶点标号排列 $p$，满足每条边 $(u,v)$ 都有 $p_u+p_v\le n+1$。第一次运行要把必要信息编码为二进制串，第二次运行根据同一张图和这段信息，构造任意合法标号排列。

两次输入都包含阶段名称和 $n,m$，以及顺序相同的 $m$ 条边。第一阶段额外给出合法排列，第二阶段额外给出第一阶段输出的二进制串。$2\le n\le10^5$，$n$ 为偶数，$0\le m\le5\times10^5$。

第一阶段输出长度为 $1$ 到 $5\times10^5$ 的二进制串，第二阶段输出一个合法标号排列。

## 题解

**先传高低划分**

设 $k=n/2$。将原排列的前 $k$ 个标号称为低位，后 $k$ 个称为高位。用 $n$ 位记录每个点属于哪一侧。

两个低点的标号之和一定满足限制，两个高点一定没有边。对一个低点和一个高点，令低点顺位为 $p_u$，高点顺位为 $n+1-p_v$。跨侧边的条件变为低点顺位不超过高点顺位。

接下来从顺位 $1$ 开始，依次取一个低点和一个高点配成一对。高点配对时，必须保证它的所有低邻居都已经配对，或就是这一对中的低点。所有度数都只统计尚未配对的低邻居。

**度为一时直接配对**

如果某个高点 $v$ 的剩余度数为一，就把它和唯一低邻居 $u$ 配成下一对。这个选择可由双方按相同规则完成，无需传信息。

考虑一组剩余点的合法顺序，设 $u,v$ 在各自一侧的顺位分别为 $i,j$，由边的条件有 $i\le j$。删掉这一对，其它点分别压缩顺位。对一条剩余边，设原低、高顺位为 $a\le b$。若压缩后不合法，只可能是 $a=b$，高点排在 $j$ 之后被减一，而低点排在 $i$ 之前未被减一。这与 $i\le j$ 矛盾。因此剩余顺序仍合法。

**一次传一个高点**

如果没有度为一的高点，但还存在边，第一阶段使用原高位顺序中第一个仍有边的点 $v$。只传它在初始高点列表中的编号。

记 $v$ 的剩余顺位为 $j$，剩余度为 $d$。其低邻居的顺位都不超过 $j$，所以 $d\le j$。排在 $v$ 之前的 $j-1$ 个高点都是孤立点，可以用任意 $d-1$ 个孤立高点和 $v$ 的前 $d-1$ 个低邻居配对，再用 $v$ 和最后一个低邻居配对。代码按邻接表顺序取低点，并从队列中依次取孤立高点。

这一批配完后，原相对顺序仍合法。设某条剩余边的高点原顺位为 $b$。它此前就有边，所以 $b>j$，压缩后顺位至少为 $b-d$。若低点原顺位 $a>j$，被删的 $d$ 个低点都排在它之前，压缩后为 $a-d\le b-d$。若 $a\le j$，压缩后至多为 $j-d<b-d$。两种情况都满足限制。

因此第一阶段只需在原高位顺序中向右扫描。度数从不增加，跳过的高点不可能重新有边。第二阶段按同样的配对规则模拟，遇到这一分支就读一个编号。

**传输长度与复杂度**

高点个数至多为 $5\times10^4$，编号用 $16$ 位。每次发送编号时无度一高点，因而一批至少消耗两个低点。总长度至多为

$$
n+16\left\lfloor\frac{n}{4}\right\rfloor\le 5n\le5\times10^5.
$$

使用两个队列分别维护剩余度为零和一的高点，取出时跳过过期条目。所有跨侧边消失后，剩余高低点可以任意配对。每条边至多随低端删除访问一次，再随选中的高端访问一次，时间和空间均为 $O(n+m)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=5e5+10,B=16;

int n,m,k,u[M],v[M],p[N],lo[N],hi[N],id[N],ord[N],deg[N];
int q[2][N],l[2],r[2],nb[N],rem,sz,step;
char op[10],s[M];
vector<int> g[N];
bool enc;

int pop(int b) {
    while(l[b]<r[b]) {
        int v=q[b][l[b]++];
        if(!p[v] && deg[v]==b)return v;
    }
    return 0;
}

void put(int u,int v) {
    p[u]=++step,p[v]=n+1-step;
    for(int w:g[u]) {
        --rem;
        --deg[w];
        if(!p[w] && deg[w]<2) {
            int b=deg[w];
            q[b][r[b]++]=w;
        }
    }
}

int main() {
    scanf("%9s%d%d",op,&n,&m);
    enc=(op[0]=='f');
    k=n/2;
    for(int i=1;i<=m;++i) {
        scanf("%d%d",&u[i],&v[i]);
    }
    if(enc) {
        for(int i=1,x;i<=n;++i) {
            scanf("%d",&x);
            s[i-1]='0'+(x>k);
            if(x>k)ord[n+1-x]=i;
        }
    }
    else scanf("%500000s",s);
    for(int u=1,a=0,b=0;u<=n;++u) {
        if(s[u-1]=='1') {
            hi[b]=u,id[u]=b;
            ++b;
        }
        else lo[a++]=u;
    }
    for(int i=1;i<=m;++i) {
        int a=u[i],b=v[i];
        if(s[a-1]==s[b-1])continue;
        if(s[a-1]=='1')swap(a,b);
        g[a].push_back(b),g[b].push_back(a);
        ++deg[b],++rem;
    }
    for(int i=0;i<k;++i) {
        int u=hi[i],b=deg[u];
        if(b<2)q[b][r[b]++]=u;
    }

    sz=n;
    int j=1;
    while(rem>0) {
        int v=pop(1);
        if(v) {
            for(int u:g[v]) {
                if(!p[u]) {
                    put(u,v);
                    break;
                }
            }
            continue;
        }

        if(enc) {
            while(p[ord[j]] || !deg[ord[j]]) {
                ++j;
            }
            v=ord[j];
            int x=id[v];
            for(int b=0;b<B;++b) {
                s[sz++]='0'+(x>>b&1);
            }
        }
        else {
            int x=0;
            for(int b=0;b<B;++b) {
                x|=(s[sz++]-'0')<<b;
            }
            v=hi[x];
        }

        int d=0;
        for(int u:g[v]) {
            if(!p[u])nb[d++]=u;
        }
        for(int i=0;i+1<d;++i) {
            put(nb[i],pop(0));
        }
        put(nb[d-1],v);
    }

    for(int i=0;i<k;++i) {
        int u=lo[i];
        if(!p[u])put(u,pop(0));
    }

    if(enc) {
        s[sz]=0;
        puts(s);
    }
    else {
        for(int i=1;i<=n;++i) {
            printf("%d%c",p[i],i==n?'\n':' ');
        }
    }
    return 0;
}
```
