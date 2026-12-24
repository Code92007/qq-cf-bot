# F · 第一个单词

本版验证：C++17 编译通过，通过 1010 组直接枚举不同子串的计数对拍、30 个字符串的字典与字母置换穷举，以及全部 3 组原题样例。长度十万的常串与交替串逐项核对了全部答案，另检查了随机串的规模。这里只记录本地验证，尚无当前源码的在线 AC 记录。

## 题意

从字符串 $S$ 的不同非空子串中选出 $k$ 个，组成一本词典。要求存在同一个被选单词，在任意一种小写字母重标号后，始终是词典中字典序最小的单词。

输入多组数据。每组给出 $n$ 和长度为 $n$ 的小写字符串 $S$；$1\le n\le10^5$，所有测试的 $n$ 之和不超过 $10^5$。内容相同的子串只算一种单词，与出现次数无关。

对每组数据，依次输出 $k=1,2,\ldots,n$ 时的合法词典数量，对 $998244353$ 取模。

## 题解

**最小单词必须是其他所有单词的前缀**

如果单词 $w$ 是其余单词的前缀，无论怎样重排字母的大小关系，它都最小。

反过来，若某个单词 $v$ 是 $w$ 的严格前缀，则 $w$ 不可能最小；若两者都不是对方的前缀，则在第一个不同字符处，可以将 $v$ 的字符排在 $w$ 的字符前面，使 $v$ 更小。因此，满足要求的 $w$ 必须是所有被选单词的前缀。

这样的 $w$ 一定是词典中唯一最短的单词。

**反转字符串，将前缀关系放到后缀链接树上**

反转 $S$，建立后缀自动机。反转后的单词仍是不同子串，原来的前缀关系变成后缀关系。

对非根状态 $u$，它代表

$$d_u=\operatorname{len}_u-\operatorname{len}_{\operatorname{link}_u}$$

个不同子串。这些串按长度构成一条后缀链。令

$$D_u=\sum_{v\in\operatorname{subtree}(u)}d_v,$$

其中子树指后缀链接树的子树。状态 $u$ 内的任意字符串，都是其严格后代状态所代表字符串的后缀。

若词典最短单词属于 $u$，则所有被选单词都在 $u$ 的子树中，且至少有一个来自 $u$ 本身。反过来，任意满足这两个条件的选择，其在 $u$ 内最短的被选串就是其他所有被选串的后缀。

因此

$$\operatorname{ans}_k=\sum_{u\ne\text{root}}
\left(\binom{D_u}{k}-\binom{D_u-d_u}{k}\right).$$

每本词典只会由其唯一最短单词对应的状态计算一次。后缀自动机只负责计算这两组整数，接下来是一个多项式问题。

**先把两组整数转换成幂和之差**

记 $X_u=D_u$、$Y_u=D_u-d_u$，并定义

$$P_i=\sum_u(X_u^i-Y_u^i).$$

两组整数的个数相同，所以 $P_0=0$。构造

$$A(x)=\prod_u(1-X_ux),\qquad B(x)=\prod_u(1-Y_ux).$$

利用对数导数展开，有

$$\frac{B'(x)}{B(x)}-\frac{A'(x)}{A(x)}
=\sum_{i\ge1}P_ix^{i-1}.$$

分治相乘构造 $A,B$，再求导、求逆、相乘，就得到 $P_1,\ldots,P_n$。每一步只保留需要的前 $n+1$ 项；零值因子等于 $1$，可以直接跳过。

**目标是把普通幂换成下降阶乘**

定义

$$(x)_k=x(x-1)\cdots(x-k+1),\qquad
Q_k=\sum_u((X_u)_k-(Y_u)_k).$$

由于 $k\le n<998244353$，$k!$ 在模意义下可逆，最终有 $\operatorname{ans}_k=Q_k/k!$。

若 $(x)_k=\sum_i c_ix^i$，那么 $Q_k=\sum_i c_iP_i$。可以把它理解为一个线性函数：对多项式 $F(x)=\sum_i f_ix^i$，定义

$$L(F)=\sum_i f_iP_i.$$

我们要同时求出 $L((x)_1),\ldots,L((x)_n)$。

**分治计算所有前缀乘积对应的值**

考虑因子区间 $[l,r]$。递归输入数组 $a$ 表示当前线性函数对 $1,x,x^2,\ldots$ 的取值。叶子只有因子 $(x-l)$，答案就是 $a_1-la_0$。

令中点为 $m$，左半区间的完整乘积为

$$G(x)=\prod_{t=l}^{m}(x-t)=\sum_i g_ix^i.$$

左半区间直接使用原数组的前几项。右半区间的任意前缀乘积都要先乘上 $G$。若将新的线性函数记为 $L'(H)=L(GH)$，则

$$a'_j=L'(x^j)=\sum_i g_ia_{i+j}.$$

这是一段互相关：反转数组 $a$ 后与 $G$ 卷积，取对应位置即可得到全部 $a'_j$。用它作为右半区间的递归输入，问题结构保持不变。

预处理每个分治节点的因子乘积后，每层只需若干次总长度为 $O(n)$ 的 NTT 卷积。根节点输入 $P_0,\ldots,P_n$，因子依次为 $x,x-1,\ldots,x-n+1$，叶子便给出全部 $Q_k$。

**正确性**

前缀判定与任意字母重标号下的最小单词要求等价。反转与后缀链接树把每本合法词典唯一归入最短单词对应的状态，因此组合数公式不重不漏。

对数导数按形式幂级数恒等式给出真实幂和之差。分治的左分支保持原线性函数，右分支通过互相关准确计入左侧全部因子；由区间长度归纳，每个叶子得到对应下降阶乘的线性函数值。除以 $k!$ 后正好还原组合数公式，所以输出正确。

**复杂度**

后缀自动机及子树权值计算为 $O(n)$；分治乘积与线性函数转换为 $O(n\log^2 n)$，多项式求逆为 $O(n\log n)$。总时间 $O(n\log^2 n)$，空间 $O(n\log n)$。

$D_u$ 可能超过 32 位整数，用 `ll` 累加；进入多项式运算后对模数取模。NTT 采用本题需要的乘法与求逆部分，不需要额外的通用多项式运算。

## 代码

独立源码：`solutions/icpc_chengdu_2026/F.cpp`。

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef vector<int> poly;
const int N=1<<19,M=2e5+10,K=4e5+10,mod=998244353;
int qpow(int a,ll n){
    int res=1;
    for(;n;n>>=1,a=(ll)a*a%mod){
        if(n&1)res=(ll)res*a%mod;
    }
    return res;
}
int size(int x){
    int n=1;
    while(n<x){
        n<<=1;
    }
    return n;
}
namespace Poly{
    int w[N];
    ull F[N];
    void Init(){
        for(int i=1;i<N;i<<=1){
            w[i]=1;
            int t=qpow(3,(mod-1)/i/2);
            for(int j=1;j<i;++j){
                w[i+j]=(ll)w[i+j-1]*t%mod;
            }
        }
    }
    int Mod(int x){
        return x<mod?x:x-mod;
    }
    void DFT(poly &f,int n){
        f.resize(n);
        for(int i=0,j=0;i<n;++i){
            F[i]=f[j];
            for(int k=n>>1;(j^=k)<k;k>>=1){
            }
        }
        if(n<=4){
            for(int i=1;i<n;i<<=1){
                for(int j=0;j<n;j+=i<<1){
                    for(int k=0;k<i;++k){
                        ull t=F[j+k+i]*w[i+k]%mod;
                        F[j+k+i]=F[j+k]+mod-t;
                        F[j+k]+=t;
                    }
                }
            }
        }
        else{
            for(int j=0;j<n;j+=2){
                int t=F[j+1];
                F[j+1]=Mod(F[j]+mod-t);
                F[j]=Mod(F[j]+t);
            }
            for(int j=0;j<n;j+=4){
                int x=F[j+2],y=F[j+3]*w[3]%mod;
                F[j+2]=F[j]+mod-x;F[j]+=x;
                F[j+3]=F[j+1]+mod-y;F[j+1]+=y;
            }
            for(int i=4;i<n;i<<=1){
                for(int j=0;j<n;j+=i<<1){
                    int *W=w+i;
                    ull *a=F+j,*b=F+j+i;
                    for(int k=0;k<i;k+=4,W+=4,a+=4,b+=4){
                        int t0=(ull)W[0]*b[0]%mod;
                        int t1=(ull)W[1]*b[1]%mod;
                        int t2=(ull)W[2]*b[2]%mod;
                        int t3=(ull)W[3]*b[3]%mod;
                        b[0]=a[0]+mod-t0;a[0]+=t0;
                        b[1]=a[1]+mod-t1;a[1]+=t1;
                        b[2]=a[2]+mod-t2;a[2]+=t2;
                        b[3]=a[3]+mod-t3;a[3]+=t3;
                    }
                }
            }
        }
        for(int i=0;i<n;++i){
            f[i]=F[i]%mod;
        }
    }
    void IDFT(poly &f,int n){
        f.resize(n);
        reverse(f.begin()+1,f.end());
        DFT(f,n);
        int v=qpow(n,mod-2);
        for(int &x:f){
            x=(ll)x*v%mod;
        }
    }
}
using namespace Poly;
poly mul(poly a,poly b){
    if(a.empty() || b.empty())return {};
    int len=a.size()+b.size()-1;
    if(min(a.size(),b.size())<=32){
        poly c(len);
        for(int i=0;i<(int)a.size();++i){
            for(int j=0;j<(int)b.size();++j){
                c[i+j]=(c[i+j]+(ll)a[i]*b[j])%mod;
            }
        }
        return c;
    }
    int n=size(len);
    a.resize(n);b.resize(n);
    DFT(a,a.size());DFT(b,b.size());
    for(int i=0;i<n;++i){
        a[i]=(ll)a[i]*b[i]%mod;
    }
    IDFT(a,a.size());
    a.resize(len);
    return a;
}
struct node{
    int ch[26],fa,len;
};
node e[M];
int n,tot,last,cnt[M],ord[M],fac[M],ifac[M],ans[M];
ll sum[M];
char s[M];
poly tr[K];
void extend(int c){
    int u=++tot,p=last;
    e[u].len=e[p].len+1;
    while(p && !e[p].ch[c]){
        e[p].ch[c]=u;
        p=e[p].fa;
    }
    if(!p)e[u].fa=1;
    else{
        int v=e[p].ch[c];
        if(e[v].len==e[p].len+1)e[u].fa=v;
        else{
            int w=++tot;
            e[w]=e[v];
            e[w].len=e[p].len+1;
            e[v].fa=e[u].fa=w;
            while(p && e[p].ch[c]==v){
                e[p].ch[c]=w;
                p=e[p].fa;
            }
        }
    }
    last=u;
}
poly prod(poly &a,int l,int r){
    if(l>r)return {1};
    if(l==r)return {1,(mod-a[l])%mod};
    int mid=(l+r)/2;
    poly f=mul(prod(a,l,mid),prod(a,mid+1,r));
    if((int)f.size()>n+1)f.resize(n+1);
    return f;
}
poly inv(poly &a,int n){
    poly b{qpow(a[0],mod-2)};
    for(int len=2;len/2<n;len<<=1){
        int m=min(len,n);
        poly f(a.begin(),a.begin()+min(m,(int)a.size()));
        poly c=mul(f,b);
        c.resize(m);
        for(int &x:c){
            x=(mod-x)%mod;
        }
        c[0]=(c[0]+2)%mod;
        b=mul(b,c);
        b.resize(m);
    }
    return b;
}
poly logder(poly &a){
    poly f(max(1,(int)a.size()-1));
    for(int i=1;i<(int)a.size();++i){
        f[i-1]=(ll)a[i]*i%mod;
    }
    f=mul(f,inv(a,n));
    f.resize(n);
    return f;
}
void build(int p,int l,int r){
    if(l==r){
        tr[p]={(mod-l)%mod,1};
        return;
    }
    int mid=(l+r)/2;
    build(p*2,l,mid);
    build(p*2+1,mid+1,r);
    tr[p]=mul(tr[p*2],tr[p*2+1]);
}
void solve(int p,int l,int r,poly a){
    if(l==r){
        ans[l+1]=(a[1]-(ll)l*a[0]%mod+mod)%mod;
        return;
    }
    int mid=(l+r)/2,L=mid-l+1,R=r-mid,len=r-l+1;
    poly left(a.begin(),a.begin()+L+1);
    reverse(a.begin(),a.end());
    poly f=mul(a,tr[p*2]),right(R+1);
    for(int i=0;i<=R;++i){
        right[i]=f[len-i];
    }
    solve(p*2,l,mid,left);
    solve(p*2+1,mid+1,r,right);
}
int main(){
    Init();
    fac[0]=1;
    for(int i=1;i<M;++i){
        fac[i]=(ll)fac[i-1]*i%mod;
    }
    ifac[M-1]=qpow(fac[M-1],mod-2);
    for(int i=M-1;i;--i){
        ifac[i-1]=(ll)ifac[i]*i%mod;
    }
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d%s",&n,s);
        memset(e,0,sizeof(node)*(tot+1));
        memset(cnt,0,sizeof(int)*(n+1));
        tot=last=1;
        reverse(s,s+n);
        for(int i=0;i<n;++i){
            extend(s[i]-'a');
        }
        for(int i=1;i<=tot;++i){
            ++cnt[e[i].len];
            sum[i]=e[i].len-e[e[i].fa].len;
        }
        for(int i=1;i<=n;++i){
            cnt[i]+=cnt[i-1];
        }
        for(int i=1;i<=tot;++i){
            ord[cnt[e[i].len]--]=i;
        }
        for(int i=tot;i>1;--i){
            int u=ord[i];
            sum[e[u].fa]+=sum[u];
        }
        poly x,y;
        for(int i=2;i<=tot;++i){
            int d=e[i].len-e[e[i].fa].len;
            int a=sum[i]%mod,b=(sum[i]-d)%mod;
            if(a)x.push_back(a);
            if(b)y.push_back(b);
        }
        poly a=prod(x,0,(int)x.size()-1);
        poly b=prod(y,0,(int)y.size()-1);
        a=logder(a);b=logder(b);
        poly P(n+1);
        for(int i=1;i<=n;++i){
            P[i]=(b[i-1]-a[i-1]+mod)%mod;
        }
        build(1,0,n-1);
        solve(1,0,n-1,P);
        for(int i=1;i<=n;++i){
            printf("%d%c",(int)((ll)ans[i]*ifac[i]%mod),i==n?'\n':' ');
        }
    }
    return 0;
}
```
