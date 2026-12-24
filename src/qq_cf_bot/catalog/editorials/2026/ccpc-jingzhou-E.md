# E · 决战前夕

本版通过 C++17 编译、3 组原题样例、1,326,156 组小规模穷举和 10,000 组独立正推生成的可达数据。三组大规模 Linux GCC 压测分别用时 2.20、2.19 和 0.16 秒。精确回溯的最坏复杂度是指数级。 QOJ 正式评测通过前 76 个测试点，第 77 点超过 2 秒时限。

## 题意

有 $n$ 把品阶初始为零的武器。每天给恰好 $k$ 把不同的武器各升一级，再取走一把最高品阶的武器，补入一把零级武器。给定 $m$ 天和最终的 $n$ 个品阶要求，判断能否用留下的武器满足全部要求。

输入满足 $1\le k\le n\le 2000$、$1\le m\le 2000$ 和 $0\le a_i\le 2000$。

可行时输出 `YES`，否则输出 `NO`。

## 题解

**逆向模拟**

先将要求排成非降序 $a_0,\ldots,a_{n-1}$。正向固定强化的排名时，提高原品阶只会提高操作后排序所得的各项。于是可以按每天至多强化 $k$ 把来判定，再在正向逐日补满 $k$ 次。

逆向时，删去一个零，补入一把品阶等于当前最大值的武器，再给至多 $k$ 把正品阶武器各减一级。若已有一条满足要求的正向轨迹，从恰好等于 $a$ 的状态开始逆推。把补入的武器也算上，排序后按位置对照原轨迹当天征调前的品阶。对每个位置使用原轨迹对应的减法，遇零就跳过，得到的品阶逐项不超过原轨迹前一天的品阶。以后逐日重复，最后一定回到全零。

逆向维护一个非降序队列。相同品阶中，优先减左边的武器可以保持队列有序，品阶的多重集相同。每天删队首的零，在队尾补入一把武器。因此，初始第 $i$ 把武器应在逆向第 $i$ 天结束前降到零，第 $b$ 天补入的武器应在第 $b+n-1$ 天结束前降到零。逆向结束时也要求所有剩余武器降到零。

将每把武器看成一个作业，记出生日期为 $b$，自然截止日期为 $e$，初始工作量为 $v$。一次操作减少一单位工作量，同一作业每天至多处理一单位。初始的非零作业从第 $1$ 天开始就能处理，补入作业的工作量等于上一天的最大品阶。于是 $a_i\le\min(i,m)$，最大品阶每天保持或下降一。

**用区间约束选择品阶上界**

设第 $t$ 天末的品阶上界为 $H_t$。每个已出生的作业到这一天至少要处理

$$
w=\max\{0,v-\min(H_t,\max(0,e-t))\}
$$

个单位，因为剩余工作量不能超过品阶上界和截止前剩余天数。区间 $[l,t]$ 之前至多能给这个作业处理 $\max(0,l-b)$ 个单位，故有必要条件

$$
\sum_{b\le t}\max(0,w-\max(0,l-b))\le k(t-l+1).
$$

每个作业对左端点 $l$ 的贡献等于 $[b,b+w-1]$ 中不小于 $l$ 的整数个数。将这些区间用差分叠加，再求后缀和，就能一起检查所有左端点。

按日期先试 $H_t=H_{t-1}-1$，这一档失败时试保持 $H_{t-1}$。若两档都失败，原题无解。贪心得到的 $H_t$ 不会高于任何可行轨迹在同一天的最大品阶。

归纳假设此前的贪心上界均不高于一条可行轨迹。若可行轨迹当天等于低档，则它的作业工作量逐个不小于贪心，低档一定通过。现在考虑高档 $H=H_{t-1}$ 也失败的情形，取一个导致失败的左端点 $l$。可行轨迹在第 $t$ 天必须高于 $H$，并会在某天 $r>t$ 首次降到 $H$。让候选轨迹从第 $t$ 天起保持 $H$，每天以 $H$ 补入作业。

固定 $l$ 并把右端点从 $s-1$ 移到 $s$。左侧求和的增量等于满足下列条件的作业数，其中 $u=e-s$。

$$
0\le u<H,\qquad v-\max(0,l-b)>u.
$$

每天恰有一个自然截止日期为 $e$ 的作业，零工作量也保留在这个顺序中。把上述作业替换为下一个自然截止日期的作业，并把 $s$ 加一，$u$ 保持不变。初始作业的 $v$ 随截止日期不降。对补入作业，$b+v$ 随出生日期不降，因为品阶上界每天至多下降一。因此，出生日期小于 $l$ 时，第二个不等式继续成立。出生日期达到 $l$ 后，补入作业的 $v$ 总不小于 $H$，也满足不等式。初始作业与第一把补入武器的出生日期同为 $1$，且后者的 $v$ 最大。

所以增量随 $s$ 不降。在 $t-1$ 时，区间条件已满足。若 $l=t$，空区间的求和为零，这由截止日期和之前品阶上界每天最多下降一得到。到 $t$ 时出现超额，可知这一步增量大于 $k$，然后保持 $H$，超额不会消失。到 $r$ 时，可行轨迹每个已出生作业的工作量都不小于候选轨迹，且当日上界同为 $H$，矛盾。若最低可用上界已经大于剩余天数，同样可判无解。

**用整数流检验轨迹**

区间条件可以筛选轨迹。对于要输出 YES 的轨迹，再检查能否把所有作业真正安排到各天。对每个作业建一条按日期前进的链，从源点注入 $v$ 单位流。链边承载当天之后剩余的工作量，容量是 $\min(v,H_t,e-t)$。从每日的链节点向公共日期节点连容量为一的边，表示当天处理一单位。每个日期节点向汇点连容量为 $k$ 的边。所有工作量都必须在当日截止或时间用完前流到汇点。

整数满流给出合法倒序。验算时只要求各日实际最大值不超过 $H_t$，所以补入武器的品阶可能比当时的最大值更高。倒放时它仍然可以作为一把最高品阶的武器被征调。

实现先按每个作业最迟开工日和各级必须消失的日期安排一条部分流。某天处理后超过上界的部分先舍去，等价于这些单位尚未从源点送入。实际处理过的单位构成一条合法部分流。

增广时无需显式存储链的全部边。源点容量已限制总工作量，每个余下日期只会承接一单位，所以链边只需显式检查 $H_t$。未做完的作业可从链首进入。已占用某日期的作业，还可从该日期沿反向边进入对应的链节点。之前的链边都承载过这个单位，故能向左到达链首。向右只能走到第一条正向剩余容量为零的边。维护这个右端点，从可达前缀中用位集找到尚未占用的日期。到达一个仍有空位的日期后，按增广路修改日程。整数流补满时可以输出 YES。

若贪心轨迹没有通过整数流核验，则从头枚举保持或下降一的决定。用贪心序列作为逐日下界，并在每层用区间条件剪枝。所有合法轨迹均在枚举范围内，只有每条候选都不可行时才输出 NO。

**复杂度**

贪心阶段用 $O(m(n+m))$ 时间。流核验用 $O(m(n+m))$ 空间。设初始部分流缺 $D$ 个单位，至多尝试 $D+1$ 次增广，每次最多扫描 $O(m(n+m))$ 个状态。后备枚举最坏可以有指数条轨迹。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;
const int W=32,V=63;

struct Flow {
    int n,m,k,tot,words;
    const vector<int> &h;
    vector<int> a,load,done,base;
    vector<array<ull,W>> use;
    vector<array<ull,V>> occ;
    vector<unsigned short> nxt;

    Flow(const vector<int> &a,const vector<int> &h,int k)
        : n((int)a.size()),m((int)h.size()-1),k(k),tot(n+m),words((tot+63)>>6),
          h(h),a(a),load(m+1),done(tot),base(tot),use(tot),occ(m+1),nxt(n*m) {
        int p=0;
        for(int i=0;i<tot;++i) {
            base[i]=p;
            p+=max(0,end(i)-beg(i)+1);
        }
        this->a.insert(this->a.end(),h.begin(),h.end()-1);
    }

    int beg(int i) const {
        return max(1,i-n+1);
    }

    int end(int i) const {
        return min(i,m);
    }

    bool used(int i,int d) const {
        return use[i][d>>6]>>(d&63)&1;
    }

    void flip(int i,int d) {
        int w=used(i,d)?-1:1;
        use[i][d>>6]^=1ull<<(d&63);
        occ[d][i>>6]^=1ull<<(i&63);
        done[i]+=w;
        load[d]+=w;
    }

    void build(int i) {
        int b=beg(i),e=end(i),r=e,sum=0;
        for(int d=e;d>=b;--d) {
            if(d<e && sum==h[d]) {
                r=d;
            }
            nxt[base[i]+d-b]=(unsigned short)r;
            sum+=used(i,d);
        }
    }

    void init() {
        vector<int> due(h[0]+1,m),a0=a,q;
        for(int d=1;d<=m;++d) {
            if(h[d]<h[d-1]) {
                due[h[d-1]]=d;
            }
        }
        for(int d=1;d<=m;++d) {
            q.clear();
            for(int i=d;i<n+d;++i) {
                if(a0[i]) {
                    q.push_back(i);
                }
            }
            auto key=[&](int i) {
                return make_tuple(min(end(i)-a0[i]+1,due[a0[i]]),-a0[i],i);
            };
            int c=min(k,(int)q.size());
            if(c<(int)q.size()) {
                nth_element(q.begin(),q.begin()+c,q.end(),[&](int i,int j) {
                    return key(i)<key(j);
                });
            }
            for(int j=0;j<c;++j) {
                int i=q[j];
                flip(i,d);
                --a0[i];
            }
            for(int i=d;i<n+d;++i) {
                a0[i]=min(a0[i],h[d]);
            }
        }
        for(int i=0;i<tot;++i) {
            if(a[i]) {
                build(i);
            }
        }
    }

    bool augment() {
        ull rem[W],free[W];
        memset(rem,0,sizeof rem);
        memset(free,0,sizeof free);
        vector<int> right(tot),row(m+1),pre(m+1),q;
        for(int d=1;d<=m;++d) {
            int w=d>>6;
            ull S=1ull<<(d&63);
            rem[w]|=S;
            if(load[d]<k) {
                free[w]|=S;
            }
        }
        for(int i=0;i<tot;++i) {
            right[i]=beg(i)-1;
        }
        int f=0;
        auto add=[&](int i,int d,int p) {
            int l=right[i]+1,r=nxt[base[i]+d-beg(i)];
            if(l>r) {
                return;
            }
            right[i]=r;
            for(int w=l>>6;w<=r>>6;++w) {
                ull S=rem[w]&~use[i][w];
                if(w==(l>>6)) {
                    S&=~0ull<<(l&63);
                }
                if(w==(r>>6)) {
                    S&=~0ull>>(63-(r&63));
                }
                if(S&free[w]) {
                    f=w*64+__builtin_ctzll(S&free[w]);
                    row[f]=i;
                    pre[f]=p;
                    return;
                }
                rem[w]^=S;
                while(S) {
                    int t=w*64+__builtin_ctzll(S);
                    S&=S-1;
                    row[t]=i;
                    pre[t]=p;
                    q.push_back(t);
                }
            }
        };
        for(int i=0;i<tot && !f;++i) {
            if(done[i]<a[i]) {
                add(i,beg(i),0);
            }
        }
        for(int j=0;j<(int)q.size() && !f;++j) {
            int d=q[j];
            for(int w=0;w<words && !f;++w) {
                ull S=occ[d][w];
                while(S && !f) {
                    int i=w*64+__builtin_ctzll(S);
                    S&=S-1;
                    add(i,d,d);
                }
            }
        }
        if(!f) {
            return false;
        }
        vector<int> ids;
        vector<bool> vis(tot);
        for(int d=f;d;d=pre[d]) {
            int i=row[d];
            flip(i,d);
            if(pre[d]) {
                flip(i,pre[d]);
            }
            if(!vis[i]) {
                vis[i]=true;
                ids.push_back(i);
            }
        }
        for(int i:ids) {
            build(i);
        }
        return true;
    }

    bool solve() {
        int sum=accumulate(a.begin(),a.end(),0);
        if(sum>k*m) {
            return false;
        }
        init();
        int rem=sum-accumulate(done.begin(),done.end(),0);
        while(rem>0) {
            if(!augment()) {
                return false;
            }
            --rem;
        }
        return true;
    }
};

const int N=2005;
int a[N],h[N],low[N],diff[N],n,m,k;

bool check(int t,int cap) {
    fill(diff,diff+t+2,0);
    auto add=[&](int v,int b,int e) {
        int w=v-min(cap,max(0,e-t));
        if(w>0) {
            ++diff[b];
            --diff[min(t+1,b+w)];
        }
    };
    for(int i=1;i<n;++i) {
        add(a[i],1,i);
    }
    for(int b=1;b<=t;++b) {
        add(h[b-1],b,b+n-1);
    }
    for(int i=1;i<=t;++i) {
        diff[i]+=diff[i-1];
    }
    for(int l=t,sum=0;l>=1;--l) {
        sum+=diff[l];
        if(sum>k*(t-l+1))return false;
    }
    return true;
}

bool certify(int t) {
    vector<int> cap(h,h+t+1);
    return Flow(vector<int>(a,a+n),cap,k).solve();
}

bool search(int t) {
    if(!h[t-1])return certify(t-1);
    for(int x=max(low[t],h[t-1]-1);x<=min(h[t-1],m-t);++x) {
        if(!check(t,x))continue;
        h[t]=x;
        if(search(t+1))return true;
    }
    return false;
}

bool solve() {
    sort(a,a+n);
    for(int i=0;i<n;++i) {
        if(a[i]>min(i,m))return false;
    }
    h[0]=a[n-1];
    int t=0;
    while(h[t]) {
        int x=h[t]-1;
        ++t;
        if(!check(t,x))++x;
        if(x>m-t || (x==h[t-1] && !check(t,x)))return false;
        h[t]=x;
    }
    if(certify(t))return true;
    copy(h,h+t+1,low);
    return search(1);
}

int main() {
    if(scanf("%d%d%d",&n,&m,&k)!=3)return 0;
    for(int i=0;i<n;++i) {
        scanf("%d",&a[i]);
    }
    puts(solve()?"YES":"NO");
    return 0;
}
```
