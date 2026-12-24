# A · 重拾旋律

本版验证：C++17 编译通过，通过 76430 组全部小排列的独立计数检查、6 组朴素二次递推对拍及全部 4 组原题样例。二十万规模分别核对了全自由、全紧凑、仅前缀紧凑、单个区间及重叠区间的精确计数；尚无当前源码的在线 AC 记录。

## 题意

统计满足前后缀要求的 $1,2,\ldots,n$ 排列数。一段位置紧凑，当且仅当其中的值组成连续整数区间。$a_i$ 约束前缀 $[1,i]$，$b_i$ 约束后缀 $[i,n]$；`1` 要求紧凑，`0` 要求不紧凑，`?` 表示不限。

输入多组数据，每组给出 $n,a,b$；$2\le n\le2\times10^5$，所有测试的 $n$ 之和不超过 $2\times10^5$。

输出每组数据的合法排列数，对 $998244353$ 取模。本题与 D 的要求相同，但需要计数而非构造。

## 题解

**先统一为切口事件**

对切口 $i\in[1,n-1]$，记 $A_i$ 为前缀 $[1,i]$ 紧凑，$C_i$ 为后缀 $[i+1,n]$ 紧凑。$C_i$ 对应输入的 $b_{i+1}$。

单个元素及整个排列必然紧凑。如果 $a_1,a_n,b_1,b_n$ 中有零，答案为零；否则将 $A_1,C_{n-1}$ 固定为必真事件。

先只考虑要求若干事件为真，暂时不处理零约束。用标记表示被要求为真的事件，下面求一组标记的计数。

**同类标记之间产生一个阶乘因子**

设两个相邻的前缀标记长度为 $i<j$，差为 $d=j-i$。从后一个值区间往回看，前一个区间可以在左右两端共删去 $d$ 个值，左边删几个共有 $d+1$ 种选择；新加入的 $d$ 个数在对应位置块内可以任意排列。

所以这一步产生 $(d+1)d!=(d+1)!$。后缀标记同理。由于最左有长度一的前缀、最右有长度一的后缀作为起点，外侧不需要再乘其他初始因子。

**最早后缀标记位于最晚前缀标记右边**

记最晚的前缀标记为 $a$，最早的后缀标记为 $c$。若 $a<c$，两个被标记的外侧位置块不相交，中间有 $g=c-a$ 个位置。

两个值区间在值域中的先后有两种。固定先后后，剩余 $g$ 个值可以分布在“两个区间之前、之间、之后”，共有 $\binom{g+2}{2}$ 种；中间位置中的数还可以任意排列，产生 $g!$。

因此连接左右标记链的因子为

$$2\binom{g+2}{2}g!=(g+2)!.$$

外侧仍使用相邻同类标记之间的 $(d+1)!$ 因子。

**前后缀标记重叠时，产生连续值分块**

若 $c<a$，对应的两个位置区间重叠且互不包含。它们的值区间也如此，并集为 $[1,n]$；取差集可知，切口 $c,a$ 的前后缀都必须紧凑。

同理，$c$ 到 $a$ 之间任何被标记的切口都会成为双切口。这些切口将排列分为连续值块，全部块在值域中同向排列，整体只有递增块序、递减块序两种选择。

中间两个相邻双切口相差 $d$ 时，块内任意排列产生 $d!$；两端的单类标记链仍产生 $(d+1)!$。若 $c=a$，只有一个双切口，整体方向因子仍为二。

至此，只有真约束的计数完全归结为三个阶乘核：$d!$、$(d+1)!$、$(d+2)!$。

**用容斥处理零约束**

对于要求事件为假的位置，容斥中可以不选它，也可以将它临时要求为真并乘上 $-1$。真约束必须选，问号无需选。

为每个事件定义未选系数 $e$ 和选中系数 $s$：

| 输入约束 | $e$ | $s$ |
|---|---:|---:|
| `1` | $0$ | $1$ |
| `0` | $1$ | $-1$ |
| `?` | $1$ | $0$ |

在同一切口，将 $A,C$ 的两个决定合并。只选 $A$、只选 $C$、同时选二者的系数分别为

$$w_A=s_Ae_C,\qquad w_C=e_As_C,\qquad w_{AC}=s_As_C.$$

不选任何事件的系数为 $e_Ae_C$，它只会是零或一：如果跳过某个必选切口，整条转移无效；其他空切口不产生额外因子。

**用三个阶段记录标记链**

从左到右扫描切口，记录最后一个选中标记的位置，维护三个状态：

- $L_i$：还没有选中后缀标记，当前处于左侧前缀链。
- $M_i$：已经选中最早后缀标记，进入重叠区；还要在后面确定最后一个前缀标记。
- $R_i$：最后一个前缀标记已确定，之后只允许选择后缀标记。

每一组完整标记都有唯一的最早 $C$ 和最晚 $A$，因此它的阶段划分唯一。$M$ 不能直接作为最终答案，必须在最后一个前缀标记处转入 $R$。

对目标切口 $j$，令 $d=j-i$，先计算四个历史和：

$$U_j=\sum_iL_i(d+1)!,\qquad V_j=\sum_iL_i(d+2)!,$$
$$W_j=\sum_iM_i d!,\qquad Z_j=\sum_iR_i(d+1)!.$$

求和只包括 $i<j$，且中间没有被跳过的必选切口。根据前面的三种阶乘因子，得到

$$L_j=w_AU_j,$$

$$M_j=(w_A+w_C+w_{AC})W_j+2(w_C+w_{AC})U_j,$$

$$R_j=w_CZ_j+(w_A+w_{AC})W_j+2w_{AC}U_j+w_CV_j.$$

其中 $M$ 的第二项表示首次选到 $C$，乘二确定全局块方向。$R$ 的四项依次对应：右侧后缀链继续、从重叠区选到最后一个 $A$、最早 $C$ 与最晚 $A$ 在同一切口、完全不重叠的左右链直接连接。

初始切口为一，$A_1$ 必选，所以

$$L_1=w_A,\qquad M_1=R_1=2w_{AC}.$$

最后一个切口 $n-1$ 的 $C$ 必选，最终答案为 $R_{n-1}$。

**分段 CDQ 卷积优化**

四个历史和都是状态数组与阶乘数组的卷积。使用 CDQ 分治：先算左半区间的状态，再将左半对右半的贡献用 NTT 卷积加入，最后处理右半区间。

只要某个切口含有真约束，它就不能被跳过。可以将这些切口作为分段边界，每段只允许使用左边界及本段内部的历史状态。算出右边界后，以它作为下一段的已知初值，避免任何转移越过必选位置。

短区间直接进行二次转移，减少小规模 NTT 的常数。所有负系数都在模意义下归一化。

**正确性**

只有真事件的计数由区间扩展、值域放置和重叠分块得到，每个因子都对应一项独立选择。容斥恰好排除所有被要求不紧凑却实际紧凑的排列。

三阶段由最早后缀标记和最晚前缀标记唯一确定，转移覆盖不重叠、单个双切口和重叠三种情况，且不重不漏。必选切口分段排除了所有非法跳过事件的转移。CDQ 仅改变求和顺序，因此得到的 $R_{n-1}$ 就是所求计数。

**复杂度**

总时间 $O(n\log^2 n)$，空间 $O(n)$。阶乘预处理到最大 $n$ 即可，NTT 长度不超过 $2^{19}$。

## 代码

独立源码：`solutions/icpc_xian_2026/A.cpp`。

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef vector<int> poly;
const int N=1<<19,M=2e5+10,mod=998244353;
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
int n,st,fac[M],f[3][M],sum[4][M];
char a[M],b[M],c[M];
int take(char c){
    if(c=='1')return 1;
    if(c=='0')return -1;
    return 0;
}
int norm(ll x){
    x%=mod;
    if(x<0)x+=mod;
    return x;
}
void calc(int i){
    int x=take(a[i]),y=take(c[i]);
    int A=x*(c[i]!='1'),B=y*(a[i]!='1'),C=x*y;
    f[0][i]=norm((ll)A*sum[0][i]);
    f[1][i]=norm((ll)(A+B+C)*sum[2][i]+2ll*(B+C)*sum[0][i]);
    f[2][i]=norm((ll)B*sum[3][i]+(ll)(A+C)*sum[2][i]
                +2ll*C*sum[0][i]+(ll)B*sum[1][i]);
}
void update(int l,int mid,int r){
    poly x,y,z;
    bool fx=false,fy=false,fz=false;
    for(int i=l;i<=mid;++i){
        x.push_back(f[0][i]);y.push_back(f[1][i]);z.push_back(f[2][i]);
        fx|=f[0][i]!=0;fy|=f[1][i]!=0;fz|=f[2][i]!=0;
    }
    poly a(r-l+1),b(r-l+1),c(r-l+1);
    for(int i=0;i<=r-l;++i){
        a[i]=fac[i];b[i]=fac[i+1];c[i]=fac[i+2];
    }
    if(fx){
        poly u=mul(x,b),v=mul(x,c);
        for(int i=mid+1;i<=r;++i){
            sum[0][i]=(sum[0][i]+u[i-l])%mod;
            sum[1][i]=(sum[1][i]+v[i-l])%mod;
        }
    }
    if(fy){
        poly u=mul(y,a);
        for(int i=mid+1;i<=r;++i){
            sum[2][i]=(sum[2][i]+u[i-l])%mod;
        }
    }
    if(fz){
        poly u=mul(z,b);
        for(int i=mid+1;i<=r;++i){
            sum[3][i]=(sum[3][i]+u[i-l])%mod;
        }
    }
}
void cdq(int l,int r){
    if(r-l<=48){
        for(int i=l;i<=r;++i){
            if(i!=st)calc(i);
            for(int j=i+1;j<=r;++j){
                int d=j-i;
                sum[0][j]=(sum[0][j]+(ll)f[0][i]*fac[d+1])%mod;
                sum[1][j]=(sum[1][j]+(ll)f[0][i]*fac[d+2])%mod;
                sum[2][j]=(sum[2][j]+(ll)f[1][i]*fac[d])%mod;
                sum[3][j]=(sum[3][j]+(ll)f[2][i]*fac[d+1])%mod;
            }
        }
        return;
    }
    int mid=(l+r)/2;
    cdq(l,mid);
    update(l,mid,r);
    cdq(mid+1,r);
}
int solve(){
    if(a[1]=='0' || a[n]=='0' || b[1]=='0' || b[n]=='0')return 0;
    for(int i=1;i<n;++i){
        c[i]=b[i+1];
    }
    a[1]=c[n-1]='1';
    for(int i=0;i<3;++i){
        memset(f[i],0,sizeof(int)*n);
    }
    for(int i=0;i<4;++i){
        memset(sum[i],0,sizeof(int)*n);
    }
    f[0][1]=(c[1]!='1');
    f[1][1]=f[2][1]=norm(2ll*take(c[1]));
    st=1;
    for(int i=2;i<n;++i){
        if(a[i]=='1' || c[i]=='1'){
            cdq(st,i);
            st=i;
        }
    }
    return f[2][n-1];
}
int main(){
    Init();
    fac[0]=1;
    for(int i=1;i<M;++i){
        fac[i]=(ll)fac[i-1]*i%mod;
    }
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%d%s%s",&n,a+1,b+1);
        printf("%d\n",solve());
    }
    return 0;
}
```
