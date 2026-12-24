# I · 左移 4

本版 C++17 已编译通过，与原版核对了 1 组样例输出，通过 300 组样例或独立检查器校验。

## 题意

向多重集合逐一插入字符串。每次插入后求最小正整数 $k$，使所有字符串同时左移 $k$ 位后多重集合保持原样，答案对 $998244353$ 取模。

有多组测试数据。第一行输入一个整数 $T$（$1\le T\le 10^4$），表示测试数据组数。对于每组测试数据：

第一行输入一个整数 $n$（$1\le n\le 2\times 10^5$），表示依次加入的字符串个数。

对于接下来的 $n$ 行，第 $i$ 行输入一个仅由小写英文字母组成的字符串 $S_i$（$1\le |S_i|\le 10^6$）。

保证所有测试数据中 $n$ 的总和不超过 $2\times 10^5$，所有字符串的总长度不超过 $10^6$。

每组测试数据输出一行，包含 $n$ 个由单个空格分隔的整数，其中第 $i$ 个整数表示加入 $S_i$ 后的答案对 $998\,244\,353$ 取模的结果。

## 题解

**按旋转轨道分组**

字符串只有长度相同且互为循环移位，才可能在操作后相互替代。用“长度加字典序最小循环移位”作为组的键。即使 `ab` 与 `abab` 的最短循环节相同，也必须属于不同组。

设一个组代表串的最短周期为 $d$，这个组恰好有 $d$ 种不同旋转。用 $cnt[0\ldots d-1]$ 记录它们的出现次数，零次数也必须保留。若输入串左移 $t$ 得到最小表示，则输入串在组内的编号为 $(-t)\bmod d$。

整体左移 $k$ 后，这个计数数组也循环平移 $k$。因此组内多重集合不变，当且仅当 $k$ 是计数数组最短循环周期 $p$ 的倍数。

**KMP 与动态 LCM**

给计数数组计算前缀函数。设长度为 $d$、最后的前缀函数为 $\pi_{d-1}$，令 $t=d-\pi_{d-1}$；若 $t\mid d$ 则 $p=t$，否则 $p=d$。

所有组同时不变的最小正移位为各组 $p$ 的最小公倍数。某次插入既可能使周期增大，也可能变小，例如依次插入 `xyxy,yxyx,xyxy`，答案是 $2,1,2$，不能只做累积 LCM。

筛出最小质因子。每个质数维护各指数出现的频数及当前最大指数。更新组时先移除旧周期的分解，再加入新周期的分解；某质数的最大指数从 $e$ 变到 $e'$ 时，将模意义答案乘 $q^{e'-e}$，负指数用逆元。

所有周期不超过 $10^6$，质数均小于模数 $998244353$，所以逆元存在。不需要保存可能极大的真实 LCM；其质因子最大指数足以精确确定它。

**为什么整组重算仍然线性**

每次插入重新扫描长度 $d$ 的计数数组，看似昂贵，但 $d$ 不超过本次输入串长度。把这次扫描记账到当前输入串，总扫描量不超过输入字符总量 $L$。Booth 和字符串 KMP 同样为线性。

使用哈希字典保存完整代表串时，期望总时间 $O(L+n\log L)$，空间 $O(L)$；若要求确定性查找，可使用有序结构并计入键比较成本。质因数指数维护的额外规模也受所有周期分解约束。

验证逐次插入短字符串，暴力尝试从一到字符串长度 LCM 的所有移位，直接比较完整多重集合。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

const int mod=998244353,LIMIT=1000000;
ll power(ll a,int b) {
    ll r=1;
    for(;b;b>>=1,a=a*a%mod) {
        if(b&1) {
            r=r*a%mod;
        }
    }
    return r;
}
template<class S>int period(const S&s) {
    int n=s.size();
    vector<int>pi(n);
    for(int i=1;i<n;++i) {
        int j=pi[i-1];
        while(j && s[i]!=s[j]) {
            j=pi[j-1];
        }
        if(s[i]==s[j]) {
            ++j;
        }
        pi[i]=j;
    }
    int d=n-pi[n-1];
    return n%d==0?d:n;
}
int booth(const string&s) {
    int n=s.size(),i=0,j=1,k=0;
    while(i<n && j<n && k<n) {
        char a=s[(i+k)%n],b=s[(j+k)%n];
        if(a==b) {
            ++k;
            continue;
        }
        if(a>b) {
            i+=k+1;
            if(i==j) {
                ++i;
            }
        }
        else {
            j+=k+1;
            if(i==j) {
                ++j;
            }
        }
        k=0;
    }
    return min(i,j);
}
struct Group {
    vector<int>cnt;
    int p=1;
};
int main() {

    vector<int>spf(LIMIT+1);
    for(int i=2;i<=LIMIT;++i) {
        if(!spf[i]) {
            spf[i]=i;
            if(ll(i)*i<=LIMIT) {
                for(int j=i*i;j<=LIMIT;j+=i) {
                    if(!spf[j]) {
                        spf[j]=i;
                    }
                }
            }
        }
    }
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        unordered_map<string,int>id;
        vector<Group>groups;
        unordered_map<int,array<int,21>>freq;
        unordered_map<int,int>mx;
        ll ans=1;
        auto change=[&](int val,int delta) {
            while(val>1) {
                int q=spf[val],e=0;
                while(val%q==0) {
                    val/=q;
                    ++e;
                }
                auto&f=freq[q];
                int old=mx[q];
                f[e]+=delta;
                int now=old;
                if(delta>0) {
                    now=max(now,e);
                }
                else {
                    while(now && !f[now]) {
                        --now;
                    }
                }
                if(now>old) {
                    ans=ans*power(q,now-old)%mod;
                }
                if(now<old) {
                    ans=ans*power(power(q,old-now),mod-2)%mod;
                }
                mx[q]=now;
            }
        };
        for(int z=0;z<n;++z) {
            string s;
            read(s);
            int d=period(s),t=booth(s);
            string key=s.substr(t)+s.substr(0,t);
            auto it=id.find(key);
            int idx;
            if(it==id.end()) {
                idx=groups.size();
                id.emplace(move(key),idx);
                groups.push_back({vector<int>(d),1});
            }
            else {
                idx=it->second;
            }
            auto&group=groups[idx];
            change(group.p,-1);
            ++group.cnt[(d-t%d)%d];
            group.p=period(group.cnt);
            change(group.p,1);
            if(z) {
                printf(" ");
            }
            printf("%lld",ans);
        }
        printf("\n");
    }
}
```
