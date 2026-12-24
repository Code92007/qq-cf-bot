# L · 完全平方数

通过官方 4 组样例、62,500 个小区间的独立穷举对拍和 30,057 个大数及边界区间检查。[QOJ #3643758 · AC · 39 ms · 4348 KB](https://qoj.ac/submission/3643758)

## 题意

给定正整数区间 $[l,r]$，找两个不同的整数 $x,y$，使 $x+y$ 和 $xy+1$ 都是完全平方数。

输入有 $T$ 组数据，$1\le T\le 10^5$，每组给出 $l,r$，满足 $1\le l<2l\le r\le 10^{18}$。

每组输出任意一对满足条件的 $x,y$。无解输出 $-1$。

## 题解

取两个相差 $2$ 的数 $x=n-1$、$y=n+1$，乘积加一恰好是 $n^2$。两数之和是 $2n$，因此令 $n=2k^2$，和就成了 $(2k)^2$。现在只需把这两个数放进区间。

当 $r\ge 19$，二分找到满足 $2k^2-1\ge l$ 的最小正整数 $k$。左端点已经满足，下面证明右端点 $2k^2+1\le r$。

- 若 $k\le 3$，则 $2k^2+1\le 19\le r$。
- 若 $k\ge 4$，由 $k$ 的最小性有 $2(k-1)^2-1<l$，即 $2(k-1)^2\le l$。此时 $4(k-1)^2-(2k^2+1)=2(k-2)^2-5\ge 3$，所以 $2k^2+1\le 4(k-1)^2\le 2l\le r$。

当 $r<19$，直接枚举 $l\le x<y\le r$，依次检查两个平方条件。至多检查 $\binom{18}{2}=153$ 对，全部失败即可判定无解。

二分上界取 $10^9$，每组最多二分 30 次，额外空间为 $O(1)$。构造时最大的中间量为 $2\cdot(10^9)^2$，在有符号 64 位整数范围内。只有小区间分支会直接计算 $xy+1$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

ll l,r;

bool square(int x){
    int k=sqrt(x);
    return k*k==x;
}

void sol(){
    if(r<19){
        for(int x=l;x<r;x++){
            for(int y=x+1;y<=r;y++){
                if(square(x+y)&&square(x*y+1)){
                    printf("%d %d\n",x,y);
                    return;
                }
            }
        }
        puts("-1");
        return;
    }
    ll a=1,b=1e9;
    while(a<b){
        ll m=(a+b)/2;
        if(2*m*m-1>=l) b=m;
        else a=m+1;
    }
    ll n=2*a*a;
    printf("%lld %lld\n",n-1,n+1);
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        scanf("%lld%lld",&l,&r);
        sol();
    }
    return 0;
}
```
