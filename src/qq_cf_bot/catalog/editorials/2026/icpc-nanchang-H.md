# H · Split String

本地验证采用枚举每个人的全部切法，逐段拼接并统计与原串一致的方案。未在 QOJ 提交此版本。

## 题意

把小写字母串 $s$ 切成 $m$ 个非空连续段。每人独立、等概率地从全部切法中选一种，第 $i$ 个人只抄下自己切法的第 $i$ 段。按人员编号拼接各段，求所得字符串恰好等于 $s$ 的概率。拼接总长度并不固定。

只有一组，输入 $1\le m\le n\le600$，顺序为 $n,m$，随后输入长度为 $n$ 的串 $s$。时间限制 3 秒，空间限制 1024 MB。

若概率为最简分数 $a/b$，输出 $a b^{-1}\bmod(10^9+7)$。

## 题解

记 $W(x,y)$ 为长 $x$ 的串切成 $y$ 个非空段的方案数。若 $x\ge y>0$，它等于 $\binom{x-1}{y-1}$。另外 $W(0,0)=1$，其他情况为零。边界定义保证第一人和最后一人不必特判。

第 $i$ 人选中从 $j$ 开始、长为 $d$ 的那次出现时，共有

$$
W(j-1,i-1)W(n-j-d+1,m-i)
$$

种切法。固定 $i,d$ 后，把相同内容的所有出现的上述乘积相加，得到该字符串的权重 $w$。例如全是同一个字母时，长度相同的所有来源都要进入同一个桶。

令 $dp[x]$ 为前 $i-1$ 人恰好拼出前 $x$ 个字符的方案数，初值只有 $dp[0]=1$。若目标区间为 $[j,j+d-1]$，向新数组的 $j+d-1$ 位置加上 $dp[j-1]$ 乘该子串的权重。人之间独立，所以乘法不需要额外约束。每轮枚举所有合法长度后再交换数组。最后除以 $W(n,m)^m$，即乘它的模逆元。

**精确地给子串编号**

倒序预处理任意两个后缀的最长公共前缀。对每个起点 $i$，从小到大看更早的起点 $j$。若公共前缀超过已经填过的长度，就把新覆盖的长度都标为 $j$。剩余长度标为 $i$。这样每个子串都以最早出现的下标为编号，完全相同的串必有相同编号，预处理为 $O(n^2)$。

每轮只需枚举 $1\le d\le n-m+1$ 和 $i\le j\le n-(m-i)-d+1$，两侧都要给其他人留足字符。时间 $O(n^2+m(n-m+1)^2)$，空间 $O(n^2)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N=605,mod=1e9+7;
int n,m,c[N][N],id[N][N],dp[N],g[N],w[N],lcp[N][N];
char s[N];

int modpow(int x,int n,int mod){
    int res=1;
    for(;n;x=1ll*x*x%mod,n>>=1)
        if(n&1)res=1ll*res*x%mod;
    return res;
}

int ways(int x,int y){
    if(!y)return x==0;
    return x>=y?c[x-1][y-1]:0;
}

int main(){
    scanf("%d%d%s",&n,&m,s+1);
    for(int i=0;i<=n;++i){
        c[i][0]=1;
        for(int j=1;j<=i;++j){
            c[i][j]=(c[i-1][j]+c[i-1][j-1])%mod;
        }
    }
    for(int i=n;i>=1;--i){
        for(int j=n;j>i;--j){
            if(s[i]==s[j])lcp[i][j]=lcp[i+1][j+1]+1;
        }
    }
    for(int i=1;i<=n;++i){
        int len=0;
        for(int j=1;j<i;++j){
            while(len<lcp[j][i]){
                id[++len][i]=j;
            }
        }
        for(int d=len+1;i+d-1<=n;++d){
            id[d][i]=i;
        }
    }
    dp[0]=1;
    for(int i=1;i<=m;++i){
        memset(g,0,sizeof g);
        for(int d=1;d<=n-m+1;++d){
            int r=n-(m-i)-d+1;
            for(int j=i;j<=r;++j){
                w[id[d][j]]=0;
            }
            for(int j=i;j<=r;++j){
                int &v=w[id[d][j]];
                int a=ways(j-1,i-1),b=ways(n-j-d+1,m-i);
                v=(v+1ll*a*b)%mod;
            }
            for(int j=i;j<=r;++j){
                int &v=g[j+d-1];
                v=(v+1ll*dp[j-1]*w[id[d][j]])%mod;
            }
        }
        swap(dp,g);
    }
    int inv=modpow(ways(n,m),mod-2,mod);
    printf("%d\n",int(1ll*dp[n]*modpow(inv,m,mod)%mod));
    return 0;
}
```
