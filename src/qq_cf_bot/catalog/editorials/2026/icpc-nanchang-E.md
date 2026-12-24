# E · The Last Maximum

本地验证采用枚举所有区间并比较左右两种删除顺序的完整得分序列。未在 QOJ 提交此版本。

## 题意

令 $f(b)$ 为数组的最大非空连续子段和，规定空数组的值为 0。每次删除数组最左或最右的一个元素，直到删空。记录每次删除后的 $f$，不含初始值。求字典序最大的记录序列，无需输出操作。

首行 $T\le10^4$。每组输入 $1\le n\le2\cdot10^5$ 和 $n$ 个绝对值不超过 $10^9$ 的整数。所有组 $n$ 之和不超过 $2\cdot10^5$。时间限制 8 秒，空间限制 1024 MB。

每组按时间顺序输出 $n$ 个整数，最后一个一定为 0。

## 题解

**按得分相同的连续段处理**

忽略最后一步的 0，在非空阶段分数不会增加。设当前能取得的最大和是 $V$，达到它的最短子段长度是 $d$。只要保留其中一段，就能让分数一直保持到长度 $d$。长度再短时一定低于 $V$。因此把所有长度为 $d$ 的最优子段留下，其他方案此后不必考虑。初始用前缀和扫描，最小前缀和相同时取最右位置。即使全为负数也能找到最优单点。

写 $S$ 为前缀和，区间 $(l,r]$ 的和为 $S_r-S_l$。若 $d=r-l>1$，则任意内部点都满足 $S_l<S_i<S_r$，否则可以取得更大和或更短的同分子段。任意不碰两端的非空子段，向左延伸到 $l$ 就能严格增大。所以分数下一次下降时只有两种候选。

- 保留右端，在 $l<z<r$ 中选最右的最小 $S_z$，分数减少 $S_z-S_l$，长度减少 $z-l$。
- 保留左端，对称地选最左的最大 $S_z$。在反向取负的前缀和上可以复用上一条规则。

把每个候选编码为二元组（分数减少量，长度减少量的相反数），在所有状态中选字典序最小者。第一项越小下一分越高，第二项越小该分数维持越久。相同二元组的后继全部保留，这正好给出了按分数段归纳的最优子结构。

**用单调栈列出所有变化**

考虑左端跳到 $z$。由于 $l$ 是唯一最小值，$l$ 必为 $z$ 左边最近的严格更小位置，且中间各点都不小于 $S_z$。若中间另有等值点，同样的 $l$ 仍然成立，只需保留最右的 $z$。设 $i$ 为 $z$ 右边第一个小于等于 $S_z$ 的位置，缺省为 $n+1$。当区间长度从大往小扫到 $i-l$ 时，$i$ 刚好离开开区间，令 $l$ 对应的候选变成 $z$。再缩短到 $z$ 离开时，就由更早的候选接替。

维护严格递增栈，弹出 $z$ 时栈顶是 $l$，当前下标是 $i$。若一次弹出多个元素，只有在当前 $l$ 确实为唯一最小端点时才会查询它。两侧总共只有 $O(n)$ 个事件。把所有二元组离散化为有序编号，跳过若干长度时也要执行中间的全部事件。

**并行处理平局**

用位集表示可行左端点，左移 $d$ 位就是相应右端点。每 64 个端点分一块，块内按候选编号排序，同编号的端点合成一个掩码，再维护前缀掩码。用当前可行位与前缀掩码求交，二分第一个非空的位置，便同时得到了块内最优编号和全部获胜位。第一组已有交集时直接返回。发生事件的块在下次用到时才重建。

比较两侧所有块的最优编号。设获胜跳长为 $k$，获胜左端点左移 $k$，获胜右端点右移旧长度 $d$，按位或即为新左端点。把分数减去第一项并写入接下来的 $k$ 个长度，直到只剩单点。输出从长度 $n-1$ 到 0 的答案。

令机器字宽 $W=64$。排序和块重建共 $O(n\log n+nW\log W)$，各轮查询与移位共 $O((n+n^2/W)\log W)$，空间 $O(n)$。这是按机器字加速的二次算法。分数、前缀和均用 64 位有符号整数，位移使用无符号数并单独处理整字偏移。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<ll,int> P;
const int N=2e5+10,M=N/64+3,INF=0x3f3f3f3f;
int n,d,st[N],best;
ll s[N],a[N],ans[N];
ull cur[M],tmp[M];

struct Event{
    int x,r;
};
vector<Event> ev[2][N];
vector<P> key;

struct Block{
    int val[64],id[64],cnt;
    ull mask[64],pre[64];
    bool dirty;

    void build(){
        pair<int,int> p[64];
        for(int i=0;i<64;++i){
            p[i]={val[i],i};
        }
        sort(p,p+64);
        cnt=0;
        ull u=0;
        for(auto &[v,i]:p){
            if(!cnt || id[cnt-1]!=v){
                id[cnt]=v;
                mask[cnt++]=0;
            }
            u|=1ull<<i;
            mask[cnt-1]|=1ull<<i;
            pre[cnt-1]=u;
        }
        dirty=false;
    }

    int get(ull x){
        if(x&mask[0])return 0;
        int l=1,r=cnt-1,res=r;
        while(l<=r){
            int mid=(l+r)/2;
            if(x&pre[mid])res=mid,r=mid-1;
            else l=mid+1;
        }
        return res;
    }
};

struct Side{
    Block b[M];
    int win[M];
    ull take[M];

    void init(int op){
        for(int i=0;i<=n/64;++i){
            fill(b[i].val,b[i].val+64,INF);
            b[i].dirty=true;
        }
        int top=0;
        for(int i=0;i<=n;++i){
            while(top && a[st[top]]>=a[i]){
                int z=st[top--];
                if(!top)continue;
                int l=st[top];
                key.push_back({a[z]-a[l],l-z});
                ev[op][i-l].push_back({op?n-l:l,(int)key.size()-1});
            }
            st[++top]=i;
        }
        while(top>1){
            int z=st[top--],l=st[top];
            key.push_back({a[z]-a[l],l-z});
            ev[op][n+1-l].push_back({op?n-l:l,(int)key.size()-1});
        }
    }

    void update(int op,int k){
        for(auto &[x,r]:ev[op][k]){
            b[x/64].val[x%64]=r;
            b[x/64].dirty=true;
        }
        ev[op][k].clear();
    }

    void query(int i,ull x){
        if(!x){
            win[i]=INF;
            return;
        }
        Block &t=b[i];
        if(t.dirty)t.build();
        int j=t.get(x);
        win[i]=t.id[j];
        best=min(best,win[i]);
        take[i]=t.mask[j]&x;
    }

    void move(int l,int r,int k){
        int w=k/64,h=k%64;
        for(int i=l;i<=r;++i){
            if(win[i]!=best)continue;
            ull x=take[i];
            if(k>=0){
                tmp[i+w]|=x<<h;
                if(h)tmp[i+w+1]|=x>>(64-h);
            }
            else{
                tmp[i+w]|=x>>(-h);
                if(h && i+w>0)tmp[i+w-1]|=x<<(64+h);
            }
        }
    }
} L,R;

int rk[2*N],ord[2*N];
void sol(){
    scanf("%d",&n);
    ll mn=0,mx=LLONG_MIN;
    int l=0;
    d=n;
    vector<int> start;
    for(int i=1;i<=n;++i){
        scanf("%lld",&s[i]);
        s[i]+=s[i-1];
        ll v=s[i]-mn;
        if(v>mx || (v==mx && i-l<d)){
            mx=v;
            d=i-l;
            start.clear();
        }
        if(v==mx && i-l==d)start.push_back(l);
        if(s[i]<=mn)mn=s[i],l=i;
    }
    for(int i=n;i>=d;--i){
        ans[i]=mx;
    }
    if(d>1){
        key.clear();
        for(int i=0;i<=n;++i){
            a[i]=s[i];
        }
        L.init(0);
        for(int i=0;i<=n;++i){
            a[i]=-s[n-i];
        }
        R.init(1);
        int m=key.size();
        iota(ord,ord+m,0);
        sort(ord,ord+m,[&](int x,int y){
            return key[x]<key[y];
        });
        for(int i=0;i<m;++i){
            if(i && key[ord[i]]==key[ord[i-1]])rk[ord[i]]=rk[ord[i-1]];
            else rk[ord[i]]=i;
        }
        for(int i=0;i<=n+1;++i){
            for(int op=0;op<2;++op){
                for(auto &e:ev[op][i]){
                    e.r=rk[e.r];
                }
            }
        }
        fill(cur,cur+n/64+2,0);
        for(int &x:start){
            cur[x/64]|=1ull<<(x%64);
        }
        int last=n+2;
        while(d>1){
            while(last>d){
                --last;
                L.update(0,last);
                R.update(1,last);
            }
            best=INF;
            int r=(n-d)/64,w=d/64,h=d%64;
            for(int i=0;i<=r;++i){
                L.query(i,cur[i]);
            }
            for(int i=w;i<=n/64;++i){
                ull x=cur[i-w]<<h;
                if(h && i>w)x|=cur[i-w-1]>>(64-h);
                R.query(i,x);
            }
            auto [v,neg]=key[ord[best]];
            fill(tmp,tmp+(n-d-neg)/64+2,0);
            L.move(0,r,-neg);
            R.move(w,n/64,-d);
            mx-=v;
            for(int i=0;i<-neg;++i){
                ans[--d]=mx;
            }
            copy(tmp,tmp+(n-d)/64+2,cur);
        }
        for(int i=1;i<last;++i){
            ev[0][i].clear();
            ev[1][i].clear();
        }
    }
    for(int i=n-1;i>=0;--i){
        printf("%lld%c",ans[i],i?' ':'\n');
    }
}

int main(){
    int T;
    scanf("%d",&T);
    while(T--){
        sol();
    }
    return 0;
}
```
