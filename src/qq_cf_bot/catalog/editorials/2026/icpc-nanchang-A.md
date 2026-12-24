# A · Balanced Forever

本地验证采用直接模拟置换直到括号串重复。未在 QOJ 提交此版本。

## 题意

给定长度为 $n$ 的括号串 $S$ 和位置排列 $f$。每轮同时把原位置 $i$ 的括号移到 $f_i$。判断做任意非负整数轮后，左右括号总数是否相等，且每个前缀的左括号数都不少于右括号数。第零轮也要检查。

首行 $T\le 10^4$。每组依次输入 $n$、仅由左右圆括号组成的串 $S$ 和 $1$ 到 $n$ 的排列 $f$。$1\le n\le500$，所有测试的 $n^2$ 之和不超过 $500^2$。时间限制 2.5 秒，空间限制 1024 MB。

每组输出 YES 或 NO，大小写不限。

## 题解

**把无限轮数变成有限个余数**

左括号记 $+1$，右括号记 $-1$。若总和不为零，立刻输出 NO。接下来对每个前缀，求它在所有轮数中的最小和。只要其中一个最小值为负就找到了反例，不同前缀的最坏轮数不必相同。

按 $f$ 的方向把每个环写成数组 $c$。长度为 $m$ 的环维护一张表 $F$，其中 $F[t]$ 表示当前前缀在第 $t$ 轮从这个环收到的贡献。前缀新纳入环上位置 $i$ 时，给每个 $F[t]$ 加上 $c[(i-t)\bmod m]$。例如长度为 4 和 6 的两个环，轮数的奇偶性必须相同，不能直接把两张表各自的最小值相加。

**一次消去一位**

给周期 $m>1$ 标上它最大的质数幂因子。取当前最大的标号 $h=p^e$，收集标号为 $h$ 的所有表，令其周期的最小公倍数为 $L$。把它们重复铺到长度 $L$ 后逐项相加得到 $B$，用一张周期为 $D=L/p$ 的表替换整组。

$$
G[r]=\min_{0\le j<p}B[r+jD],\qquad 0\le r<D.
$$

其余表的周期都不含 $p^e$。固定轮数 $t$，设其余周期和 $D$ 的最小公倍数为 $U$，则 $\gcd(U,L)=D$。把轮数改成 $t+jU$ 不会影响其余表，却能遍历模 $L$ 下同余于 $t\bmod D$ 的所有可能。因此每次取最小都能实现，整体最优值不变。最后只剩周期为 1 的常数表。

合并关系只依赖环长。先建好这棵合并树，初始所有表全为零，每次纳入一个位置只需沿祖先链更新。若相同周期出现多次，仍分别作为叶子加入。

**表究竟有多大**

处理 $h$ 时，$L$ 中除 $h$ 外的最高质数幂都小于 $h$。这些额外幂的和不超过 $\lfloor n/h\rfloor$，下面证明这个界。

把本次合并涉及的原环视为点。若两个环长共享一个至少为 $h$ 的质数幂，就把它们连边。按合并过程归纳，这些点连通，且至少有一个环长含 $h$。对每个额外幂 $q^a$，从含它的环走向含 $h$ 的环，取第一个含有其他质数的、至少为 $h$ 的质数幂的环。该环依然含 $q^a$，因为在此之前只能沿着 $q$ 的更高次幂移动。把 $q^a$ 记在这个环上。

若一个长度为 $m$ 的环只记了一项，该项不超过 $m/h$。若记了多项且只有一个质因子的最高幂达到 $h$，它本身不能被记账，其余项的和至多为它们的积，也不超过 $m/h$。若有两个或更多最高幂达到 $h$，取其中两个 $X,Y$。它们对应的记账项至多为 $X/2,Y/2$，和至多为 $XY/h$。其他项乘入各自对应的原始最高幂后也覆盖得住，因为对 $a,b\ge2$ 有 $a+b\le ab$。逐环相加即得所需界限。

按质数分组，每组至多选一个小于 $h$ 的幂，以 $\lfloor500/h\rfloor$ 为容量做背包，最大化乘积，再乘 $h$。遍历所有 $h$ 得到的表长上界是 $180180$，出现在 $h=13$。背包仅用于估计空间，程序按实际周期开表。

记每个合并结点的临时周期为 $L_h$，子表数为 $c_h$。预处理好周期分解后，时间上界为 $O(n^2+n\sum_h c_h L_h)$，实际只重算当前叶子到根的祖先。空间为 $O(n+\sum_h L_h)$。表中存的是括号净数，绝对值至多为 $n$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N=505;
int n,p[N],id[N],at[N],nxt[N],tot;
char s[N];
bool vis[N];
vector<int> cyc[N],f[2*N],son[N],buf;

int power(int x){
    int res=1;
    for(int i=2;i*i<=x;++i){
        int v=1;
        while(x%i==0){
            x/=i;
            v*=i;
        }
        res=max(res,v);
    }
    return max(res,x);
}

void build(){
    tot=0;
    for(int i=1;i<=n;++i){
        vis[i]=false;
        cyc[i].clear();
        son[i].clear();
    }
    for(int i=1;i<=n;++i){
        if(vis[i])continue;
        ++tot;
        for(int j=i;!vis[j];j=p[j]){
            vis[j]=true;
            id[j]=tot;
            at[j]=cyc[tot].size();
            cyc[tot].push_back(s[j]=='('?1:-1);
        }
        f[tot].assign(cyc[tot].size(),0);
        int h=power(f[tot].size());
        son[h].push_back(tot);
    }
    for(int h=n;h>1;--h){
        if(son[h].empty())continue;
        int l=1,q=2;
        while(h%q){
            ++q;
        }
        for(int &j:son[h]){
            l=lcm(l,(int)f[j].size());
        }
        f[++tot].assign(l/q,0);
        nxt[h]=tot;
        son[power(l/q)].push_back(tot);
    }
}

bool check(){
    int sum=0;
    for(int i=1;i<=n;++i){
        sum+=(s[i]=='('?1:-1);
    }
    if(sum)return false;
    build();
    for(int i=1;i<=n;++i){
        int x=id[i],m=f[x].size();
        for(int j=0;j<m;++j){
            f[x][j]+=cyc[x][(at[i]-j+m)%m];
        }
        int h=power(m);
        while(h>1){
            int l=1;
            for(int &j:son[h]){
                l=lcm(l,(int)f[j].size());
            }
            buf.assign(l,0);
            for(int &j:son[h]){
                int d=f[j].size();
                for(int k=0;k<l;k+=d){
                    for(int t=0;t<d;++t){
                        buf[k+t]+=f[j][t];
                    }
                }
            }
            x=nxt[h];
            int d=f[x].size();
            copy(buf.begin(),buf.begin()+d,f[x].begin());
            for(int k=d;k<l;k+=d){
                for(int t=0;t<d;++t){
                    f[x][t]=min(f[x][t],buf[k+t]);
                }
            }
            h=power(d);
        }
        int low=0;
        for(int &j:son[1]){
            low+=f[j][0];
        }
        if(low<0)return false;
    }
    return true;
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d%s",&n,s+1);
        for(int i=1;i<=n;++i){
            scanf("%d",&p[i]);
        }
        puts(check()?"YES":"NO");
    }
    return 0;
}
```
