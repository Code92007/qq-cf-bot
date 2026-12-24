# L · XOR Subsets of Intervals

本地验证采用逐区间用集合枚举全部可达异或值再统计查询。未在 QOJ 提交此版本。

## 题意

给出非负整数数组。每次询问 $v$，求有多少个非空连续区间可以选出一个下标子集，使对应元素的异或和为 $v$。允许空子集，异或和为 0。区间按端点计数，同一区间有多种选法也只算一次。

只有一组。输入 $1\le n\le10^5$ 和 $1\le q\le5\cdot10^5$，接着输入 $n$ 个数组元素，每行一个询问，共 $q$ 行。元素和询问值都在 $[0,2^{18})$ 内。时间限制 3 秒，空间限制 1024 MB。

每个询问输出一行，表示满足要求的区间数。

## 题解

**按右端点分组**

把每个数看成 $B=18$ 维二元向量。固定右端点 $r$，从右往左扫描，只保留能使秩增加的下标。相邻保留下标之间的一整段左端点对应同一空间，段长就是它的权重。第一个独立向量之前可能有若干个零，对应零维空间，也要统计。

右端点向后移动一格，只需先插入新数，再按从新到旧的顺序重新插入上一次保留的下标。曾被舍弃的数可以由它右边的数表示，新增元素后仍可表示，因此不必重新扫描。每轮只处理至多 $B+1$ 个数。

**小空间枚举，大空间转到正交补**

设当前空间为 $V$，维数为 $d$，权重为 $w$。若 $d\le9$，从集合 $\{0\}$ 开始，每加入一个基向量就把已有元素异或它并追加到末尾。独立性保证恰好枚举 $2^d$ 个不同值，给各自答案加 $w$。

当 $d>9$ 时，正交补 $V^\perp$ 的维数只有 $B-d$。二元内积是按位与之后 1 的个数的奇偶性。对任意询问 $x$ 有

$$
[ x\in V ]=2^{d-B}\sum_{y\in V^\perp}(-1)^{x\cdot y}.
$$

若 $x\in V$，每项都为 1。否则存在 $y_0\in V^\perp$ 使 $x\cdot y_0=1$，把 $y$ 与 $y\oplus y_0$ 配对恰好抵消。于是枚举正交补，把 $w2^d$ 加到各个 $f[y]$ 上。全部区间处理完，对 $f$ 做一次异或沃尔什变换，再整除 $2^B$ 加入答案。

程序以最高位为主元。每个无主元的位依次单独置 1，其余自由位为 0，再由低到高补出各主元位，使其与每行基向量正交，即得正交补的一组基。

各秩的枚举量组成两段几何级数。总时间 $O(n(B^3+2^{\lceil B/2\rceil})+B2^B+q)$，空间 $O(n+2^B)$。变换中间值绝对值至多为 $2^B n(n+1)/2$，需要 64 位整数。询问 0 应得到全部区间数。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int B=18,N=1<<B,M=1<<(B/2);
int n,q,a[N],p[B+1],b[B],v[M];
ll ans[N],f[N];

void add(int d,int w){
    if(!w)return;
    int len=1;
    for(int j=0;j<B;++j){
        int x=0;
        if(d<=B/2)x=b[j];
        else if(!b[j]){
            x=1<<j;
            for(int k=j+1;k<B;++k){
                if(__builtin_parity(b[k]&x))x|=1<<k;
            }
        }
        if(!x)continue;
        for(int k=0;k<len;++k){
            v[len+k]=v[k]^x;
        }
        len*=2;
    }
    if(d<=B/2){
        for(int i=0;i<len;++i){
            ans[v[i]]+=w;
        }
    }
    else{
        ll z=1ll*w*(1<<d);
        for(int i=0;i<len;++i){
            f[v[i]]+=z;
        }
    }
}

int main(){
    scanf("%d%d",&n,&q);
    int cnt=0;
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        memset(b,0,sizeof b);
        int d=0,last=i;
        for(int j=cnt;j>=1;--j){
            p[j]=p[j-1];
        }
        p[0]=i;
        for(int j=0;j<=cnt;++j){
            int k=p[j],x=a[k];
            while(x){
                int t=31-__builtin_clz(x);
                if(!b[t]){
                    add(d,last-k);
                    b[t]=x;
                    last=k;
                    p[d++]=k;
                    break;
                }
                x^=b[t];
            }
        }
        add(d,last);
        cnt=d;
    }
    for(int d=1;d<N;d*=2){
        for(int i=0;i<N;i+=2*d){
            for(int j=i;j<i+d;++j){
                ll x=f[j],y=f[j+d];
                f[j]=x+y;
                f[j+d]=x-y;
            }
        }
    }
    while(q--){
        int x;
        scanf("%d",&x);
        printf("%lld\n",ans[x]+f[x]/N);
    }
    return 0;
}
```
