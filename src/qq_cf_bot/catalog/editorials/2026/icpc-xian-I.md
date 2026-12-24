# I · Incyde

本版验证：C++17 编译通过，核对了十六个点以内的全部环上切分、1620 组独立小规模计数及全部 8 组原题样例，并完成 $n=10^{12}$ 的规模检查；尚无当前源码的在线 AC 记录。

## 题意

将按顺序排成环的 $0,1,\ldots,n-1$ 切成 $m$ 个非空连续段，一种切分的权值为所有段和的最大公约数。求全部 $\binom nm$ 种切分的权值乘积。

输入多组数据，每组给出 $n,m$；测试数不超过 $100$，$2\le m\le n\le10^{12}$。

输出乘积对 $q=10^9+123$ 取模的结果。

## 题解

**分别计算每个质因子的次数**

所有段和的总和为 $S=n(n-1)/2$，所以权值的质因子只可能来自 $S$。分别分解 $n,n-1$ 即可得到 $S$ 的分解，不必用整数保存可能超过 64 位的 $S$。

对 $d\mid S$，记 $F(d)$ 为所有段和均被 $d$ 整除的切分数。乘积中质数 $p$ 的次数就是 $\sum_{k\ge1}F(p^k)$。

切口 $i$ 前面的前缀和为 $s_i=i(i-1)/2$，$i=0,\ldots,n-1$。由于总和被 $d$ 整除，所有段和被 $d$ 整除，等价于所选切口的 $s_i$ 在模 $d$ 下相等。因此每个余数类可以独立选出 $m$ 个切口，其贡献为一个组合数。这一计数入口参考 [ucup-team7455 的原始讨论](https://qoj.ac/problem/20059/discussion/3123)。

**二的幂**

若 $d=2^k\mid S$，则 $n$ 或 $n-1$ 被 $2d$ 整除。三角数序列模 $d$ 的周期为 $2d$，每个余数在一周期中恰好出现两次。

令 $c=2\lfloor n/(2d)\rfloor$。若 $n\equiv0\pmod{2d}$，全部 $d$ 个余数类均有 $c$ 个切口；若 $n\equiv1\pmod{2d}$，零类多一个切口。因此

$$F(d)=d\binom cm+[n\bmod2d=1]\left(\binom{c+1}m-\binom cm\right).$$

**奇质数的幂**

令 $d=p^k$，$p$ 为奇质数。因为 $8s_i+1=(2i-1)^2$，且乘二、乘八在模 $d$ 下都可逆，一个完整周期的余数类大小，等于平方映射各原像的个数。

平方为零有 $p^{\lfloor k/2\rfloor}$ 个原像。非零平方的赋值必须为偶数 $2j<k$：写成 $p^{2j}u$ 后，单位部分有两个平方根，每个根可提升出 $p^j$ 个原像。这样的余数类共有

$$\frac{p-1}{2}p^{k-2j-1}$$

个，每类大小为 $2p^j$。这些类与零类恰好覆盖一个完整周期。

记 $a=\lfloor n/d\rfloor$。完整周期的贡献为

$$\binom{a p^{\lfloor k/2\rfloor}}m+
\sum_{0\le2j<k}\frac{p-1}{2}p^{k-2j-1}\binom{2ap^j}m.$$

又因为 $d\mid n(n-1)$，$n\bmod d$ 只能为零或一。余一时多出的切口属于 $s_i=0$ 的类，该类在一周期中有两个原像，因此再加上 $\binom{2a+1}m-\binom{2a}m$。

**大组合数与取模**

当 $p\ne q$ 时，指数只需要模 $q-1$。这里

$$q-1=2\cdot3\cdot11\cdot2089\cdot7253$$

是五个不同质数的乘积。分别预处理这些小质数下的阶乘与逆阶乘，使用 Lucas 定理计算组合数，再用中国剩余定理合并。

$p=q$ 时不能仅检查指数的模数结果。由于 $q^2>n$，$q$ 在 $S$ 中至多出现一次；此时最大余数类大小为 $2\lfloor n/q\rfloor+[n\bmod q=1]$。若它不小于 $m$，存在权值被 $q$ 整除的切分，答案直接为零，否则该质数不贡献。

**正确性**

逐质数累加 $F(p^k)$，恰好计算所有权值中该质数的总次数。前缀和同余把合法切分与同一余数类中的切口集合建立一一对应；周期和平方根计数给出了各余数类的准确大小。Lucas 与 CRT 仅在指数的合法模数下计算，另行处理不可约去的 $q$，所以最终各质数幂的乘积就是答案。

**复杂度**

预处理筛到 $10^6$。每组数据的试除最多检查 $\pi(10^6)$ 个质数，所有质数幂计数至多 $O(\log^2 n)$ 项；每项组合数计算需要 $O(\log n)$ 次小模运算，总时间可界为 $O(\pi(10^6)+\log^3 n)$，额外空间 $O(10^6)$。

## 代码

独立源码：`solutions/icpc_xian_2026/I.cpp`。

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1000010,M=7260,mod=1000000123;
int p[N],cnt,f[5][M],g[5][M];
bool vis[N];
int q[5]={2,3,11,2089,7253};
ll w[5];
ll n,m;

ll power(ll a,ll b,ll md) {
    ll res=1;
    a%=md;
    while(b) {
        if(b&1) {
            res=res*a%md;
        }
        a=a*a%md;
        b>>=1;
    }
    return res;
}

void init() {
    for(int i=2;i<N;i++) {
        if(!vis[i]) {
            p[++cnt]=i;
        }
        for(int j=1;j<=cnt&&1ll*i*p[j]<N;j++) {
            vis[i*p[j]]=true;
            if(i%p[j]==0) {
                break;
            }
        }
    }
    for(int i=0;i<5;i++) {
        f[i][0]=1;
        for(int j=1;j<q[i];j++) {
            f[i][j]=1ll*f[i][j-1]*j%q[i];
        }
        g[i][q[i]-1]=power(f[i][q[i]-1],q[i]-2,q[i]);
        for(int j=q[i]-1;j>=1;j--) {
            g[i][j-1]=1ll*g[i][j]*j%q[i];
        }
        ll x=(mod-1)/q[i];
        w[i]=x*power(x,q[i]-2,q[i])%(mod-1);
    }
}

ll C(ll a,ll b) {
    if(a<b) {
        return 0;
    }
    ll res=0;
    for(int i=0;i<5;i++) {
        ll x=a,y=b,v=1;
        while(x||y) {
            int u=x%q[i],t=y%q[i];
            if(u<t) {
                v=0;
                break;
            }
            v=v*f[i][u]%q[i]*g[i][t]%q[i]*g[i][u-t]%q[i];
            x/=q[i];
            y/=q[i];
        }
        res=(res+v*w[i])%(mod-1);
    }
    return res;
}

void factor(ll x,map<ll,int>& a) {
    for(int i=1;i<=cnt&&1ll*p[i]*p[i]<=x;i++) {
        while(x%p[i]==0) {
            a[p[i]]++;
            x/=p[i];
        }
    }
    if(x>1) {
        a[x]++;
    }
}

ll calc(ll p,int k,ll d) {
    ll a=n/d,res=0;
    if(p==2) {
        ll c=2*(n/(2*d));
        res=d%(mod-1)*C(c,m)%(mod-1);
        if(n%(2*d)==1) {
            res=(res+C(c+1,m)-C(c,m)+mod-1)%(mod-1);
        }
        return res;
    }
    ll z=1;
    for(int i=0;i<k/2;i++) {
        z*=p;
    }
    res=C(a*z,m);
    ll r=1;
    for(int i=0;2*i<k;i++) {
        ll c=d/r/r/p*((p-1)/2);
        res=(res+c%(mod-1)*C(a*2*r,m))%(mod-1);
        r*=p;
    }
    if(n%d==1) {
        res=(res+C(2*a+1,m)-C(2*a,m)+mod-1)%(mod-1);
    }
    return res;
}

int main() {
    init();
    int T;
    scanf("%d",&T);
    while(T--) {
        scanf("%lld%lld",&n,&m);
        map<ll,int> a;
        factor(n,a);
        factor(n-1,a);
        a[2]--;
        ll ans=1;
        for(auto [p,k]:a) {
            if(!k) {
                continue;
            }
            if(p==mod) {
                if(m<=2*(n/mod)+(n%mod==1)) {
                    ans=0;
                    break;
                }
                continue;
            }
            ll e=0,d=1;
            for(int i=1;i<=k;i++) {
                d*=p;
                e=(e+calc(p,i,d))%(mod-1);
            }
            ans=ans*power(p,e,mod)%mod;
        }
        printf("%lld\n",ans);
    }
    return 0;
}
```
