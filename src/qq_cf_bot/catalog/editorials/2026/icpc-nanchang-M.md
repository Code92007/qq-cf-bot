# M · Shift and Reflect

本地验证采用显式建出小图，对每个连通分量做二染色并统计。未在 QOJ 提交此版本。

## 题意

有 $n$ 个顶点，编号为 $0$ 到 $n-1$。对每个 $a_i$，把每个 $x$ 与 $(x+a_i)\bmod n$ 连无向边。对每个 $b_i$，把每个 $x$ 与 $(b_i-x)\bmod n$ 连无向边。允许重边、自环，负数取非负余数。求是二分图的连通分量个数，孤立点算一个，含自环的分量不算。

首行 $T\le10^4$。每组输入 $n,p,q$，随后分别输入 $p$ 个平移参数和 $q$ 个反射参数，空行可省略。$1\le n\le10^{18}$，$0\le p,q\le2\cdot10^5$，参数在 $[0,n)$ 内，$\sum(p+q)\le2\cdot10^5$。时间限制 2 秒，空间限制 1024 MB。

每组输出二分图连通分量数。

## 题解

**改为数两次连通分量**

若没有任何操作，所有点孤立，答案为 $n$。否则每个点都有邻边。把只能经过偶数条边互达的点划为一类。二分分量恰好拆成两个颜色类，含奇环的分量可以绕奇环改变路径奇偶性，仍然只有一类。因此偶步类数减普通分量数就是答案。

**平移和反射怎么计数**

若可用的平移生成了模 $g$ 的全部同余关系，就先把点缩成 $g$ 个剩余类。没有反射时答案就是 $g$。若还可用一种反射 $x\mapsto h-x$，它是对合，每个轨道大小为 1 或 2。不动点满足 $2x\equiv h\pmod g$，令 $d=\gcd(2,g)$，则不动点数为 $d$ 或 0，取决于 $d$ 是否整除 $h$。所以轨道数为

$$
F(g,h)=\frac{g+d[d\mid h]}2.
$$

取第一种平移参数 $a$ 和第一种反射参数 $b$，缺省取 0。令 $g$ 为 $n$、所有 $a_i-a$、所有 $b_i-b$ 的最大公约数。无向边可反走，平移可以取负。两次反射等于参数之差的平移，因此普通连通分量数为 $F(\gcd(g,a),b)$。没有反射时这里及下文均约定 $F(g,h)=g$。

偶步行走可按每两步一组拆开。两次平移产生差以及 $2a$，两次反射产生差，混合两步得到参数为 $b_i\pm a_j$ 的反射。若有平移，这些反射模 $\gcd(g,2a)$ 全都等价于 $b+a$，而该反射也确实可以走出。因此偶步类数为 $F(\gcd(g,2a),b+a)$。若无平移，则偶步只有平移差，类数直接为 $g$。

每读入一个数更新一次最大公约数，时间 $O((p+q+1)\log(n+1))$，额外空间 $O(1)$。所有倍数与和不超过 $2\cdot10^{18}$，有符号 64 位整数足够。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int p,q;
ll n,a,b;

ll count(ll g,ll h){
    if(!q)return g;
    ll d=gcd(g,2ll);
    return (g+(h%d==0?d:0))/2;
}

void sol(){
    scanf("%lld%d%d",&n,&p,&q);
    ll g=n;
    a=b=0;
    for(int i=0;i<p;++i){
        ll x;
        scanf("%lld",&x);
        if(!i)a=x;
        g=gcd(g,x-a);
    }
    for(int i=0;i<q;++i){
        ll x;
        scanf("%lld",&x);
        if(!i)b=x;
        g=gcd(g,x-b);
    }
    ll all=count(gcd(g,a),b);
    ll even=p?count(gcd(g,2*a),b+a):g;
    printf("%lld\n",p || q?even-all:n);
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
```
