# M · Melodiniq

本版 C++17 已编译通过，通过 3 组样例或独立检查器校验。

## 题意

给定四位玩家逐音符的判定。按规则同步扣减能量、触发连击回复并记录曾归零的玩家，输出结算后的能量。

## 题解

**做法与正确性**

维护四人的 Gauge、各自连续 H 的数量，以及是否曾在某次结算后降到不大于零。每个音符分两步处理：先读取四人的判定，计算扣血，并找出本次恰好达到 100 连 H 的玩家；然后统一加上来自其他玩家的回复，再把 Gauge 上限截到 2000。只有 H 增加连击，其他所有判定都会把该玩家连击清零。100 连 H 触发回复后，该玩家连击也清零；回复不作用于本人。

不能逐人直接修改 Gauge，否则同一个音符的扣血、回复、上限截断顺序会影响结果。判断是否曾归零也必须在同一音符全部变化结算之后进行。题面要求在最后才强制把曾经归零的人设成零，所以即使某人中途归零，后续仍照常处理其判定和给队友的回复。

逐音符同步结算恰好复现规则，曾归零标记记录所有历史状态，因此最终输出正确。时间 $O(n)$，额外状态空间 $O(1)$，输入字符串空间 $O(n)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        array<string,4>s;
        for(auto&v:s) {
            read(v);
        }
        array<int,4>g{2000,2000,2000,2000},combo{};
        array<bool,4>dead{};
        for(int j=0;j<n;++j) {
            array<int,4>delta{};
            int heals=0;
            array<int,4>give{};
            for(int i=0;i<4;++i) {
                char c=s[i][j];
                combo[i]=c=='H'?combo[i]+1:0;
                if(combo[i]==100) {
                    combo[i]=0;
                    give[i]=1;
                    ++heals;
                }
                delta[i]=c=='J'?-50
                          :c=='A'?-100
                          :c=='M'?-200
                                     :0;
            }
            for(int i=0;i<4;++i) {
                g[i]=min(2000,g[i]+delta[i]+30*(heals-give[i]));
                if(g[i]<=0) {
                    dead[i]=true;
                }
            }
        }
        for(int i=0;i<4;++i) {
            printf("%d%c",(dead[i]?0:g[i]),(i==3?'\n':' '));
        }
    }
}
```
