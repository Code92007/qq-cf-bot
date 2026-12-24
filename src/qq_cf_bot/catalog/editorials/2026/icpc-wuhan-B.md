# B · BPE 何时停止倍增？

本版 C++17 已编译通过，与原版核对了 1 组样例输出。

## 题意

给定若干全零词元串，长度以二进制输入。按出现次数和字典序反复选择最优相邻词元对进行 BPE 合并，找出第一次选中不同词元的轮次及对应的词元对和出现次数。

## 题解

**只研究第一次混合之前**

假设前 $k$ 次都是自合并。长度为 $n_i$ 的字符串此时由 $\lfloor n_i/2^k\rfloor$ 个 token $k$ 开头，后面接上 $n_i\bmod2^k$ 的各个置位对应的 token，且编号严格递减。因此唯一可能继续自合并的对是 $(k,k)$，频次为

$$S_k=\sum_i\max(\lfloor n_i/2^k\rfloor-1,0).$$

其他相邻对均是编号递减的混合对，在同一个字符串里最多出现一次。所以任意混合对的频次最多为 $d$。计算 $S_k$ 时只需把它截断到 $d+1$，完全不需要高精度整数。逐个字符串从高位到低位读二进制前缀，维护截断到 $d+2$ 的商，即可在总位数线性时间内算出所有截断后的 $S_k$。

**混合对的出现区间**

对一个长度为 $L$ 的二进制串，枚举 $k=0,\ldots,L-1$，设低于第 $k$ 位的最高置位为 $h$；不存在则跳过。在阶段 $k$，前缀 token $k$ 与后缀第一个 token $h$ 形成一对 $(k,h)$。

- 若第 $k$ 位为 0，这一对只在阶段 $k$ 存在，下一阶段消失。
- 若第 $k$ 位为 1，下一阶段它变为二进制后缀内部的相邻对，此后一直存在。

因此为该对在阶段 $k$ 加一；仅在第 $k$ 位为 0 时，再在阶段 $k+1$ 减一。所有字符串的事件总数不超过总二进制位数的两倍。

用映射保存每对的频次，用有序集合按 `(-频次,x,y)` 排序，扫描阶段时执行事件即可拿到当前最优混合对。

**第一次混合的判定**

每个混合对都满足 $x\le k$ 且 $y<x$，故它的字典序一定小于 $(k,k)$。所以混合对的最大频次一旦大于等于 $S_k$，就立即选中它。阶段按顺序检查，返回的就是第一次混合。若扫到最大位数仍未找到，所有字符串最终都只有一个 token，训练终止，输出 -1。

上述字符串表示由每次从左向右合并相同 token 直接归纳得到；事件恰好覆盖表示中的每一对相邻混合 token，频次维护与训练的选取规则一致，因此答案正确。设输入总位数为 $N$，时间 $O(N\log N)$，空间 $O(N)$。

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

struct Event {
    int x,y,delta;
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int d;
        scanf("%d",&d);
        vector<string>input(d);
        int L=0;
        for(auto&s:input) {
            read(s);
            L=max(L,(int)s.size());
        }
        vector<int>self(L);
        vector<vector<Event>>events(L+1);
        for(auto&s:input) {
            int len=s.size(),q=0;
            for(int i=0;i<len;++i) {
                q=min(d+2,q*2+s[i]-'0');
                int k=len-1-i;
                self[k]=min(d+1,self[k]+q-1);
            }
            int lower=-1;
            for(int k=0;k<len;++k) {
                char bit=s[len-1-k];
                if(lower>=0) {
                    events[k].push_back({k,lower,1});
                    if(bit=='0') {
                        events[k+1].push_back({k,lower,-1});
                    }
                }
                if(bit=='1') {
                    lower=k;
                }
            }
        }
        map<pair<int,int>,int>count;
        set<tuple<int,int,int>>best;
        bool found=false;
        for(int k=0;k<L;++k) {
            for(auto e:events[k]) {
                auto key=make_pair(e.x,e.y);
                int old=count[key];
                if(old) {
                    best.erase({-old,e.x,e.y});
                }
                int now=old+e.delta;
                if(now) {
                    count[key]=now;
                    best.insert({-now,e.x,e.y});
                }
                else {
                    count.erase(key);
                }
            }
            if(!best.empty()) {
                auto [negative,x,y]=*best.begin();
                int f=-negative;
                if(f>=self[k]) {
                    printf("%d %d %d %d\n",k,x,y,f);
                    found=true;
                    break;
                }
            }
        }
        if(!found) {
            printf("%d\n",-1);
        }
    }
}
```
