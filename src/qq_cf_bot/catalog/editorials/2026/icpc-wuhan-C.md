# C · 普罗的同余方程

本版验证：C++17 编译通过，通过全部 3 组原题样例、1320 组独立循环卷积对拍，以及 $p=9999901$、$a=300$、300 位指数的规模检查。这里只记录本地验证，尚无当前源码的在线 AC 记录。

## 题意

计算满足 $x_1^a+\cdots+x_n^a\equiv r\pmod p$ 的有序 $n$ 元组数量，其中每个 $x_i$ 可以独立取 $0,1,\ldots,p-1$。

输入依次为 $p,a,r$ 和十进制整数 $n$；$p\le10^7$ 为质数，$1\le a\le300$，$0\le r<p$，$1\le n<10^{300}$。

输出方案数对 $10^9+7$ 取模的结果。

## 题解

**先求一个数取 $a$ 次方后有哪些可能**

令 $d=\gcd(a,p-1)$，取模 $p$ 的原根 $g$。非零元素构成一个阶为 $p-1$ 的循环群，故非零 $a$ 次幂恰好构成子群

$$H=\{g^{dj}:0\le j<(p-1)/d\}.$$

$H$ 中每个值恰有 $d$ 个原像；$0$ 只有一个原像。注意，答案需要保留原像的重数，不能只把每个可取值计算一次。

**把 $p$ 个余数压缩为 $d+1$ 类**

非零余数按乘法陪集划分为 $C_i=g^iH$，其中 $0\le i<d$；另外为 $0$ 单独保留一个状态。设 $f_j(z)$ 为前 $j$ 个数的幂之和等于 $z$ 的方案数。

若 $z,z'$ 属于同一陪集，则存在非零 $u$ 使 $z'=u^az$。将一组解中的每个 $x_i$ 同时乘以 $u$，就得到和为 $z'$ 的一组解；乘以 $u^{-1}$ 是逆操作。因此，同一陪集内每个余数的方案数相同，只需记录代表元 $g^i$ 的答案。

这里的状态表示“陪集中一个指定余数的方案数”，不是整个陪集的方案总数。两种定义混用会多乘或少乘 $(p-1)/d$。

**构造状态转移**

对任意余数 $z$，加入最后一个数后有

$$f_{j+1}(z)=f_j(z)+d\sum_{h\in H}f_j(z-h).$$

第一项对应最后一个数为 $0$。对每个非零代表元 $g^i$，枚举 $h\in H$，查询 $g^i-h$ 所在的类，将对应转移系数增加 $d$ 即可。共有 $d$ 个代表元，每个枚举 $(p-1)/d$ 个元素，这部分总计 $O(p)$。

当 $z=0$ 时，所有 $-h$ 位于同一个陪集 $-H$，于是

$$f_{j+1}(0)=f_j(0)+(p-1)f_j(-1).$$

从空元组开始，初始状态只有 $f_0(0)=1$。原根、陪集编号、$H$ 都可以通过连续乘法生成，无需对每个数分别求离散对数。

**只求目标余数对应的一条递推**

转移矩阵的阶数为 $d+1\le301$。直接矩阵快速幂需要 $O(d^3\log n)$，没有必要。

固定目标 $r$，记 $s_j=f_j(r)$。由 Cayley–Hamilton 定理，$s_j$ 满足阶数至多为 $d+1$ 的常系数线性递推。先进行 $2(d+1)$ 次矩阵乘向量，得到足够多的初始项，再用 Berlekamp–Massey 求出最短递推：

$$s_j=c_0s_{j-1}+c_1s_{j-2}+\cdots+c_{k-1}s_{j-k}.$$

这些递推系数和方案数都在模 $10^9+7$ 下计算，和用于区分余数的质数 $p$ 是两回事。若目标序列恒为 $0$，最短递推的阶数就是 $0$，答案直接为 $0$。

**用多项式求第 $n$ 项**

在多项式模

$$Q(x)=x^k-c_0x^{k-1}-\cdots-c_{k-1}$$

的意义下计算 $x^n$。若余式为 $b_0+b_1x+\cdots+b_{k-1}x^{k-1}$，则

$$s_n=\sum_{i=0}^{k-1}b_is_i.$$

多项式相乘后从高次向低次消去 $x^k$ 及以上项，一次乘法为 $O(k^2)$。将十进制 $n$ 反复除以 $2$ 得到二进制位，再进行快速幂即可；不需要把 $n$ 存入内置整数，也不能将其随意对 $10^9+6$ 取模。

**正确性**

乘法双射保证陪集压缩不丢失任何余数的答案。转移式按最后一个数是否为零，以及非零幂的 $d$ 个原像，完整且不重复地枚举了所有元组，因此矩阵生成的每一项都等于实际方案数。

目标序列由一个 $(d+1)$ 阶线性变换产生，前 $2(d+1)$ 项足以确定其最短线性递推。多项式降幂只是反复应用该递推，所以余式对初始项的线性组合恰好等于 $s_n$，即所求答案。

**复杂度**

设 $L$ 为 $n$ 的二进制位数，则时间为 $O(p+d^3+d^2L)$，空间为 $O(p+d^2)$。十进制转二进制还需要 $O(\log^2 n)$ 次个位数运算，在 300 位范围内可以忽略。

## 代码

独立源码：`solutions/icpc_wuhan_2026/C.cpp`。

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e7+10,M=305,mod=1e9+7;
int p,a,r,d,k,g,id[N],h[N],pw[M],tr[M][M];
int f[M],v[M],seq[M*2],c[M*2],b[M*2],tmp[M*2];
int rec[M],ans[M],base[M];
char s[M];
int qpow(int x,int y,int m){
    int res=1;
    while(y){
        if(y&1)res=(ll)res*x%m;
        x=(ll)x*x%m;
        y>>=1;
    }
    return res;
}
int root(){
    vector<int> fac;
    int x=p-1;
    for(int i=2;i*i<=x;++i){
        if(x%i)continue;
        fac.push_back(i);
        while(x%i==0){
            x/=i;
        }
    }
    if(x>1)fac.push_back(x);
    for(int z=2;;++z){
        bool ok=true;
        for(int &v:fac){
            if(qpow(z,(p-1)/v,p)==1)ok=false;
        }
        if(ok)return z;
    }
}
void bm(int n){
    c[0]=b[0]=1;
    int len=0,last=1,step=1;
    for(int i=0;i<n;++i){
        int delta=seq[i];
        for(int j=1;j<=len;++j){
            delta=(delta+(ll)c[j]*seq[i-j])%mod;
        }
        if(!delta){
            ++step;
            continue;
        }
        memcpy(tmp,c,sizeof c);
        int w=(ll)delta*qpow(last,mod-2,mod)%mod;
        for(int j=0;j+step<n;++j){
            c[j+step]=(c[j+step]-(ll)w*b[j]%mod+mod)%mod;
        }
        if(2*len<=i){
            len=i+1-len;
            memcpy(b,tmp,sizeof b);
            last=delta;
            step=1;
        }
        else ++step;
    }
    k=len;
    for(int i=0;i<k;++i){
        rec[i]=(mod-c[i+1])%mod;
    }
}
void mul(int *x,int *y){
    memset(tmp,0,sizeof tmp);
    for(int i=0;i<k;++i){
        if(!x[i])continue;
        for(int j=0;j<k;++j){
            tmp[i+j]=(tmp[i+j]+(ll)x[i]*y[j])%mod;
        }
    }
    for(int i=2*k-2;i>=k;--i){
        if(!tmp[i])continue;
        for(int j=0;j<k;++j){
            tmp[i-1-j]=(tmp[i-1-j]+(ll)tmp[i]*rec[j])%mod;
        }
    }
    memcpy(x,tmp,sizeof(int)*k);
}
int main(){
    scanf("%d%d%d%s",&p,&a,&r,s);
    d=gcd(a,p-1);
    g=(p==2?1:root());
    int w=qpow(g,d,p),m=(p-1)/d;
    pw[0]=1;
    for(int i=1;i<d;++i){
        pw[i]=(ll)pw[i-1]*g%p;
    }
    h[0]=1;
    for(int i=1;i<m;++i){
        h[i]=(ll)h[i-1]*w%p;
    }
    for(int i=0;i<d;++i){
        int x=pw[i];
        for(int j=0;j<m;++j){
            id[x]=i+1;
            x=(ll)x*w%p;
        }
    }
    tr[0][0]=1;
    tr[0][id[p-1]]=p-1;
    for(int i=0;i<d;++i){
        tr[i+1][i+1]=1;
        for(int j=0;j<m;++j){
            int x=pw[i]-h[j];
            if(x<0)x+=p;
            tr[i+1][id[x]]+=d;
        }
    }
    f[0]=1;
    int t=id[r],n=2*(d+1);
    for(int z=0;z<n;++z){
        seq[z]=f[t];
        memset(v,0,sizeof v);
        for(int i=0;i<=d;++i){
            for(int j=0;j<=d;++j){
                v[i]=(v[i]+(ll)tr[i][j]*f[j])%mod;
            }
        }
        memcpy(f,v,sizeof f);
    }
    bm(n);
    ans[0]=1;
    if(k==1)base[0]=rec[0];
    else base[1]=1;
    vector<int> bits;
    int len=strlen(s);
    while(len){
        int carry=0;
        for(int i=0;i<len;++i){
            int x=carry*10+s[i]-'0';
            s[i]='0'+x/2;
            carry=x%2;
        }
        bits.push_back(carry);
        int z=0;
        while(z<len && s[z]=='0'){
            ++z;
        }
        memmove(s,s+z,len-z);
        len-=z;
    }
    for(int &x:bits){
        if(x)mul(ans,base);
        mul(base,base);
    }
    int res=0;
    for(int i=0;i<k;++i){
        res=(res+(ll)ans[i]*seq[i])%mod;
    }
    printf("%d\n",res);
    return 0;
}
```
