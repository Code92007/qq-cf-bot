# F · 明明是我先来的

本地验证通过。3 组样例，441 个独立搜索最短程序的实例，以及 100 万条指令的上限输入。 [QOJ #3645053 · AC](https://qoj.ac/submission/3645053)

## 题意

一个程序沿整数轴移动机器人，并可翻转当前位置的灯。给定净位移 $d>0$ 的程序 $P$，求一个净位移也为正的最短程序 $Q$，使得 $PQ$ 和 $QP$ 留下相同的灯光状态。

## 题解

**用翻转奇偶性描述程序。** 记 $A_i$ 表示 $P$ 是否把坐标 $i$ 的灯翻转了奇数次。程序效果由 $(d,A)$ 唯一确定。记 $Q$ 的效果为 $(k,B)$，$k>0$。比较两种顺序在每个位置的灯，可得

$$B_i\oplus B_{i-d}=A_i\oplus A_{i-k}.$$

设 $H_i=A_i\oplus A_{i-d}\oplus A_{i-2d}\oplus\cdots$，负无穷方向只有有限个非零项。把上式沿同余类从左到右累积便得到 $B_i=H_i\oplus H_{i-k}$，因此一旦选定 $k$，要翻转的灯也完全确定。如果 $A$ 全零，直接选一条 R 指令。

**哪些位移可行？** 设 $l,r$ 为 $A$ 最左、最右的非零位置。在 $i\ge r$ 时有 $H_{i+d}=H_i$。无限右尾由长度 $d$ 的块 $H_r,\ldots,H_{r+d-1}$ 循环生成。有限程序能够产生 $B$，当且仅当 $H$ 的右尾与其右移 $k$ 位的结果重合，亦即 $k$ 是这个无限周期串最小周期 $t$ 的倍数。对一个长度 $d$ 的块求前缀函数，候选周期为 $d-\pi_{d-1}$。若它整除 $d$ 就取它，否则取 $d$。

**固定 $k$ 的最短路程。** $B$ 左端必为 $l$，因为 $k>0$ 且 $H_i=0$ 对 $i<l$ 成立。若 $B$ 右端为 $b$，则方程左侧最右非零项出现在 $b+d$，右侧出现在 $r+k$，于是 $b=r+k-d$。机器人从 $0$ 出发，在 $k$ 结束，需要到访所有需翻转的灯。先走到 $\min(0,l)$，再走到 $\max(k,b)$，最后走回 $k$。区间 $[0,k]$ 每条边至少走一次，两侧额外伸出的边至少各走两次，因此这条路线最短。移动数为

$$k+2\max(0,-l)+2\max(0,r-d).$$

再为每盏需要翻转的灯各用一次 T 指令，就得到这个位移的最短总长度。

**批量计算翻转数。** $Q=P$ 总是可行，所以只需考虑 $k\le n$。截取从 $l$ 开始的 $w=r-l+1+n$ 项 $H$，下标平移为 $0,\ldots,w-1$，向左补零。对可行的 $k$，所有不相同的位置都落在这段窗口内。令 $S(j)$ 为前 $j$ 项的和，则

$$|B|=S(w)+S(w-k)-2\sum_{i=k}^{w-1} H_iH_{i-k}.$$

最后一项是自相关系数。把数组补零到至少 $w+n$ 的二次幂长度 $m$，所有 $k\le n$ 的循环自相关都等于上式的线性自相关。记 NTT 频谱为 $U$，把第 $j$ 项换成 $U_jU_{(-j)\bmod m}$，再作逆变换即可取得所有系数。乘积频谱关于正负下标对称，因此实现中第二次正变换并乘以 $m^{-1}$ 与逆变换等价。每个系数至多为 $w<998244353$，模运算可精确还原其整数值。

枚举 $t$ 的正倍数并取移动数与翻转数之和的最小值。总时间 $O(n\log n)$，空间 $O(n)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int mod=998244353;
const int N=1e6+5;
char s[N];
int a[2*N],pi[N];

int power(int a,int b){
    int r=1;
    while(b){
        if(b&1) r=(ll)r*a%mod;
        a=(ll)a*a%mod;
        b>>=1;
    }
    return r;
}

void dft(vector<int>& f,const vector<int>& w){
    int n=f.size();
    for(int i=1,j=0;i<n;i++){
        int k=n>>1;
        while(j&k){
            j^=k;
            k>>=1;
        }
        j^=k;
        if(i<j) swap(f[i],f[j]);
    }
    for(int k=1;k<n;k<<=1){
        for(int i=0;i<n;i+=2*k){
            for(int j=0;j<k;j++){
                int u=f[i+j],v=(ll)f[i+j+k]*w[k+j]%mod;
                f[i+j]=u+v<mod?u+v:u+v-mod;
                f[i+j+k]=u>=v?u-v:u-v+mod;
            }
        }
    }
}

int main(){
    int n,d=0;
    scanf("%d%s",&n,s);
    for(int i=0;i<n;i++){
        if(s[i]=='R') ++d;
        else if(s[i]=='L') --d;
        else a[N+d]^=1;
    }
    int l=-n,r=n;
    while(l<=r && !a[N+l]) l++;
    if(l>r){
        puts("1");
        return 0;
    }
    while(!a[N+r]) r--;
    int w=r-l+1+n,lim=1;
    while(lim<w+n) lim<<=1;
    vector<int> h(lim),sum(w+1),root(lim);
    for(int i=0;i<w;i++){
        h[i]=(i<=r-l?a[N+l+i]:0)^(i>=d?h[i-d]:0);
        sum[i+1]=sum[i]+h[i];
    }
    int start=r-l;
    for(int i=1,j=0;i<d;i++){
        while(j && h[start+i]!=h[start+j]) j=pi[j-1];
        if(h[start+i]==h[start+j]) j++;
        pi[i]=j;
    }
    int t=d-pi[d-1];
    if(d%t) t=d;
    int extra=2*(max(0,-l)+max(0,r-d)),ans=n;
    if(t>=n-extra){
        printf("%d\n",ans);
        return 0;
    }
    for(int k=1;k<lim;k<<=1){
        root[k]=1;
        int step=power(3,(mod-1)/(2*k));
        for(int j=1;j<k;j++){
            root[k+j]=(ll)root[k+j-1]*step%mod;
        }
    }
    dft(h,root);
    for(int i=0;i<=lim/2;i++){
        int j=(lim-i)%lim;
        h[i]=h[j]=(ll)h[i]*h[j]%mod;
    }
    dft(h,root);
    int inv=power(lim,mod-2);
    for(int k=t;k+extra<ans;k+=t){
        int both=(ll)h[k]*inv%mod;
        int lights=sum[w]+sum[w-k]-2*both;
        ans=min(ans,extra+k+lights);
    }
    printf("%d\n",ans);
    return 0;
}
```
