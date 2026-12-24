# E · Ether Strike

本版通过 C++17 编译、两组原题样例和 500 组随机操作序列对拍，共比较 59097 个查询结果。另对汉明球交集的判定做了穷举和随机核对，并通过三组 $n=2\times10^5$、操作数接近或达到上限的压力测试。

## 题意

维护一个由 64 位无符号整数组成的序列。支持区间条件赋值、区间求和和区间整体赋值。条件赋值给出一个值 $x$，仅将与 $x$ 的二进制表示相差超过三位的元素替换为 $x$。

输入 $n,m,d$ 和 $n$ 个初始值，$1\le n,m\le2\times10^5$，$d=3$。接下来有 $m$ 个操作。

- `1 l r x` 对 $[l,r]$ 做条件赋值。
- `2 l r` 查询 $[l,r]$ 的和。
- `3 l r x` 将 $[l,r]$ 全部赋为 $x$。

对每次求和操作输出答案模 $2^{64}$。至少有一次求和操作。

## 题解

**区间内按不同值维护**

对线段树的每个节点维护元素和。如果不同值至多有 $750$ 个，额外按值排序保存每个值的出现次数。区间被条件赋值完整覆盖时，枚举这些值，删掉所有与 $x$ 的汉明距离大于 $3$ 的项，把它们的计数加到 $x$ 上。这里的汉明距离就是异或的二进制一的个数。

这个更新可以留在当前节点。懒标记是一张从上次下传时的值到当前值的映射，只记录实际变化的键。若接下来的操作要访问子节点，就将映射应用到子节点的计数表，并和子节点已有映射复合。映射保持原值和当前值的对应关系，即使先前不同的两个值已合并也能正确下传。区间所有元素都相等时，可以直接下传整体赋值。

不同值超过 $750$ 时，若所有值都与 $x$ 相距至多三位，则结束，否则递归处理。父节点向下处理后的计数表通过合并两个有序子表得出。一旦合并过程中收集到 $751$ 种值，就可以中止合并，仅维护大区间所需的信息。

**摊还下探次数**

记 $B(a)$ 为与 $a$ 的汉明距离至多 $3$ 的点集。若两个值 $a,b$ 相距 $D>3$，则 $B(a)\cap B(b)$ 中至多有 $374$ 个值。

设候选值在 $a,b$ 不同的 $D$ 个位置中有 $k$ 位与 $a$ 不同，在它们相同的位置中另外翻了 $t$ 位。它到两端的距离分别为 $k+t$ 和 $D-k+t$。两者都至多为 $3$，所以 $D>6$ 时无解。$D=5,6$ 时至多有 $20$ 种候选。$D=4$ 时，取 $k=1,3$ 的候选共 $8$ 种，取 $k=2$ 时允许再翻相同位置中的一位，共 $6(1+60)$ 种，总数为 $374$。

对任意线段树节点，设区间中有 $s$ 个不同值，其中相距超过 $3$ 的无序对数为 $F$，取势能

$$
\Phi=s+\frac{F}{s}.
$$

从当前值集合移除 $r$ 个元素，留下 $s'>0$ 个值。若留下集合的坏对数为 $F'$，则 $F'\le F$，并且

$$
\frac{F'}{s'}-\frac{F}{s}
\le \frac{F'(s-s')}{ss'}
\le \frac{s-s'}{2}.
$$

因此删值不会增加势能。删空时将势能记为零，同样成立。插入一个新值最多让 $s$ 增加一，让 $F/s$ 增加一。一次部分覆盖的修改至多新增一种值，故增加的势能至多为二。

一次整段条件赋值会删掉所有离 $x$ 太远的值，再在必要时插入 $x$。新 $x$ 和保留的值都相容。如果不同值数下降，按同样的估计，势能至少下降 $1/2$。如果恰好将一种值 $y$ 换成原先不存在的 $x$，不同值数不变。此时保留值都在 $B(x)$ 中，其中与 $y$ 相容的至多 $374$ 个，所以删除 $y$ 至少去掉 $s-1-374$ 个坏对。$s>750$ 时，这使势能下降至少 $1/2$。

因此，每次在完整覆盖的大节点上发生修改并继续下探，都能由一次势能下降支付。每个区间操作只有 $O(\log n)$ 个部分覆盖节点，而所有节点的初始势能之和为 $O(n\log n)$。这给出了总下探次数的上界。

**精确判定是否所有值都在三位以内**

要跳过无需修改的大区间，维护其值集合 $S$ 对应的中心集合

$$
H(S)=\bigcap_{a\in S}B(a).
$$

合并左右区间时，只要求两个中心集合的交集。判定整段是否保持原值，则检查 $x$ 是否属于对应的 $H$。中心集合用以下方式压缩，避免枚举全部 64 位整数。

如果区间出现了一对相距 $D\ge3$ 的值 $a,b$，就用这对值作为基准。$D>6$ 时中心集合为空。否则，枚举 $x$ 在两者不同的 $D$ 位上的形态，再令其它位先与 $a$ 相同，得到基准值 $c$。仍然有

$$
t\le 3-\max(k,D-k).
$$

由于 $D\ge3$，右边至多为一。因此一个形态只需记录两件事。第一件是 $c$ 自身是否可用，第二件是哪些相同位可以额外翻转，由一个 64 位掩码表示。所有形态中至多有二十个基准值，至多有六个形态允许额外翻转。

和另一个中心集合求交时，直接验证每个基准值。对形如 $c\oplus 2^j$ 的一组候选，则按另一个集合的差异位划分。若翻的位属于其差异位，至多六种，逐个检查即可。若翻的是其它位，就只改变与它的基准值在这些位上的异或掩码。已有零处不同可以增加一处，已有一处可以把它消掉，已有两处只能消掉其中一处。由此能用位运算同时更新该组允许的位置。

**直径较小时的表示**

以任意一个已有值为基准。若所有两两距离都不超过二，则其余值和基准的差至多两位。两位差的集合必须两两相交，一位差的位置也必须落在每个两位差集合内。

两两相交的二元集合要么共享一位，要么是一个三角形的三条边。共享一位时，通常可将所有值表示为某个中心 $c$ 及只翻转其一位的若干值。这时只存 $c$ 是否出现和所有可翻位的掩码。唯一需要额外区分的是一个二元集合配齐两个一位差，此时共四个值。三角形情形也只有至多四个值。因此无法用一位球表示时，直接存这至多四个值即可。

用一位球表示时，若候选 $x$ 与中心 $c$ 相距至多二，则它距全部成员至多三。若距离为三或四，要求所有出现的一位差都落在 $x\oplus c$ 上，而且距离为四时 $c$ 自身不能出现。更多距离直接排除。对允许额外翻一位的一组候选，按翻位使距离增一或减一分别套用这个条件，就能一次算出所需掩码。

在计数表上寻找相距至少三的点对时，先试基准值与其它值。如果它们都相距至多二，只需寻找与一位差不相交的两位差，或一对相互不交的两位差。取一个两位差作为基准。其它两位差如果都与它相交，按和它共享哪一位分组，每组只保留两个不同的候选即可找到跨组不交的一对。大节点合并时，两个孩子中必有一个已经有距离至少三的点对，因为直径至多二的子集至多只有 $65$ 个值。

**复杂度**

记小计数表上限为 $B=750$。小表更新、懒标记复合与中心集合维护只处理至多 $B$ 个不同值和常数大小的位掩码。若把 $B$ 以及字长作为固定常数，总时间为 $O((n+m)\log n)$。计数表在每层最多存 $n$ 项，覆盖区间长度超过 $B$ 后每节点仍至多存 $B$ 项，总空间为 $O(n\log B)$。使用 `unsigned long long` 自然实现模 $2^{64}$ 的求和。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef pair<ull,int> P;
typedef pair<ull,ull> Q;
const int N=2e5+10,B=750,K=6;

int n,m,l,r,op,st[7][64],ix[7][K],sc[7];
ull a[N],x;

int pop(ull x) {
    return __builtin_popcountll(x);
}

ull bit(ull x) {
    return x&-x;
}

int pack(ull x,ull S) {
    int res=0,i=0;
    while(S) {
        if(x&bit(S))res|=1<<i;
        S-=bit(S);
        ++i;
    }
    return res;
}

ull unpack(int x,ull S) {
    ull res=0;
    while(x) {
        if(x&1)res|=bit(S);
        S-=bit(S),x>>=1;
    }
    return res;
}

struct region {
    int t,d;
    ull a,S,b,w[K];
    bool z;

    void pair(ull x,ull y) {
        t=2,a=x,S=x^y,d=pop(S),b=0;
        fill(w,w+K,0);
        if(d>6)return;
        for(int i=0;i<(1<<d);++i) {
            int k=pop(i);
            if(max(k,d-k)<=3)b|=1ull<<i;
            if(st[d][i]>=0)w[st[d][i]]=~S;
        }
    }

    bool has(int i,ull y) const {
        if(!y)return (b>>i)&1;
        int j=st[d][i];
        return j>=0 && !(y&(y-1)) && (w[j]&y);
    }

    bool near(ull x) const {
        ull y=x^a;
        int h=pop(y);
        if(t==0) {
            if(h<=2)return true;
            return h<=4 && (h<=3 || !z) && !(S&~y);
        }
        if(t==1) {
            for(int i=0;i<d;++i) {
                if(pop(w[i]^x)>3)return false;
            }
            return true;
        }
        if(d>6)return false;
        return has(pack(y,S),y&~S);
    }

    ull star(ull x,ull q) const {
        if(!q)return 0;
        ull y=x^a;
        int h=pop(y);
        if(t==0) {
            ull res=0,s=S&~y;
            if(h<=3)res=q&y;
            else if(h<=5 && (h<=4 || !z) && !s)res=q&y&~S;
            if(h<=1)res|=q&~y;
            else if(h<=3 && (h<=2 || !z)) {
                if(!s)res|=q&~y;
                else if(!(s&(s-1)))res|=q&s;
            }
            return res;
        }
        if(t==1) {
            for(int i=0;i<d && q;++i) {
                ull S=x^w[i];
                int h=pop(S);
                if(h>4)return 0;
                if(h>2)q&=S;
            }
            return q;
        }
        if(d>6)return 0;
        int i=pack(y,S),j=st[d][i];
        ull v=y&~S,res=0;
        if(!v) {
            if(j>=0)res=q&w[j];
        }
        else if(!(v&(v-1))) {
            if((b>>i)&1)res=q&v;
        }
        else if(j>=0 && pop(v)==2) {
            ull c=bit(v),e=v^c;
            if(w[j]&e)res|=q&c;
            if(w[j]&c)res|=q&e;
        }
        ull p=S;
        int k=0;
        while(p) {
            ull c=bit(p);
            if((q&c) && has(i^(1<<k),v))res|=c;
            p^=c;
            ++k;
        }
        return res;
    }

    void cut(ull x) {
        ull s=b;
        while(s) {
            int i=__builtin_ctzll(s);
            if(pop((a^unpack(i,S))^x)>3)b^=1ull<<i;
            s-=bit(s);
        }
        if(d>6)return;
        for(int j=0;j<sc[d];++j) {
            if(!w[j])continue;
            ull y=(a^unpack(ix[d][j],S))^x;
            int k=pop(y);
            if(k>4)w[j]=0;
            else if(k>2)w[j]&=y;
        }
    }

    void cut(const region &o) {
        if(o.t==2 && o.S==S && o.a==a) {
            b&=o.b;
            for(int j=0;j<K;++j) {
                w[j]&=o.w[j];
            }
            return;
        }
        ull s=b;
        while(s) {
            int i=__builtin_ctzll(s);
            if(!o.near(a^unpack(i,S)))b^=1ull<<i;
            s-=bit(s);
        }
        if(d>6)return;
        for(int j=0;j<sc[d];++j) {
            if(w[j])w[j]=o.star(a^unpack(ix[d][j],S),w[j]);
        }
    }

    bool empty() const {
        if(t!=2 || b)return false;
        for(ull x:w) {
            if(x)return false;
        }
        return true;
    }

    void finish(ull x,ull y,const vector<P> &v) {
        pair(x,y);
        for(auto &[a,c]:v) {
            if(empty())break;
            cut(a);
        }
    }

    void build(const vector<P> &v) {
        ull q=v[0].first;
        for(auto &[x,c]:v) {
            if(pop(x^q)>=3) {
                finish(q,x,v);
                return;
            }
        }
        ull s=0,p=0;
        for(auto &[x,c]:v) {
            ull y=x^q;
            if(pop(y)==1)s|=y;
            else if(y)p=y;
        }
        if(!p) {
            t=0,a=q,S=s,z=true;
            return;
        }
        ull v1[2],v2[2];
        int n1=0,n2=0;
        ull b1=bit(p);
        for(auto &[x,c]:v) {
            ull y=x^q;
            if(pop(y)!=2)continue;
            if(s&~y) {
                finish(x,q^bit(s&~y),v);
                return;
            }
            if(!(p&y)) {
                finish(x,q^p,v);
                return;
            }
            if(p==y)continue;
            if(y&b1) {
                if(n1<2)v1[n1++]=y;
                for(int i=0;i<n2;++i) {
                    if(!(v2[i]&y)) {
                        finish(x,q^v2[i],v);
                        return;
                    }
                }
            }
            else {
                if(n2<2)v2[n2++]=y;
                for(int i=0;i<n1;++i) {
                    if(!(v1[i]&y)) {
                        finish(x,q^v1[i],v);
                        return;
                    }
                }
            }
        }
        while(p) {
            ull x=q^bit(p),s=0;
            bool ok=true,eq=false;
            for(auto &[y,c]:v) {
                ull d=x^y;
                if(d&(d-1)) {
                    ok=false;
                    break;
                }
                s|=d,eq|=(!d);
            }
            if(ok) {
                t=0,a=x,S=s,z=eq;
                return;
            }
            p-=bit(p);
        }
        t=1,d=v.size();
        for(int i=0;i<d;++i) {
            w[i]=v[i].first;
        }
        return;
    }
};

struct segtree {
    struct node {
        int l,r;
        ull sum,A,O;
        bool big,ok;
        vector<P> h;
        vector<Q> g;
        region f;
    } e[N*4];

    #define l(p) e[p].l
    #define r(p) e[p].r

    vector<Q> g,h;

    int len(int p) {
        return r(p)-l(p)+1;
    }

    void set(int p,ull x) {
        auto &v=e[p];
        v.sum=x*len(p),v.A=v.O=x,v.big=false;
        v.h.assign(1,{x,len(p)}),v.g.clear();
        v.ok=false;
    }

    const region &get(int p) {
        auto &v=e[p];
        if(!v.ok)v.f.build(v.h),v.ok=true;
        return v.f;
    }

    void compact(vector<P> &h) {
        sort(h.begin(),h.end());
        int k=0;
        for(auto &[x,c]:h) {
            if(k && h[k-1].first==x)h[k-1].second+=c;
            else h[k++]={x,c};
        }
        h.resize(k);
    }

    void pull(int p) {
        auto &v=e[p],&a=e[p*2],&b=e[p*2+1];
        v.sum=a.sum+b.sum,v.A=a.A&b.A,v.O=a.O|b.O;
        v.ok=false;
        v.big=(a.big || b.big);
        v.h.clear(),v.g.clear();
        if(!v.big) {
            int i=0,j=0,n=a.h.size(),m=b.h.size();
            while(i<n || j<m) {
                if(j==m || (i<n && a.h[i].first<b.h[j].first)) {
                    v.h.push_back(a.h[i++]);
                }
                else if(i==n || b.h[j].first<a.h[i].first) {
                    v.h.push_back(b.h[j++]);
                }
                else {
                    v.h.push_back({a.h[i].first,a.h[i].second+b.h[j].second});
                    ++i,++j;
                }
                if((int)v.h.size()>B) {
                    v.big=true,v.h.clear();
                    break;
                }
            }
        }
        if(v.big) {
            const region &a=get(p*2),&b=get(p*2+1);
            if(a.empty())v.f=a;
            else if(b.empty())v.f=b;
            else if(a.t==2)v.f=a,v.f.cut(b);
            else v.f=b,v.f.cut(a);
            v.ok=true;
        }
    }

    void build(int p,int l,int r) {
        l(p)=l,r(p)=r;
        if(l==r) {
            set(p,a[l]);
            return;
        }
        int m=(l+r)/2;
        build(p*2,l,m);
        build(p*2+1,m+1,r);
        pull(p);
    }

    bool near(int p,ull x) {
        auto &v=e[p];
        return pop((v.A^x)|(v.O^x))<=3 || (v.ok && v.f.near(x));
    }


    int cnt(int p,ull x) {
        const auto &h=e[p].h;
        auto i=lower_bound(h.begin(),h.end(),P(x,0));
        return i!=h.end() && i->first==x?i->second:0;
    }

    ull val(const vector<Q> &g,ull x) {
        auto i=lower_bound(g.begin(),g.end(),Q(x,0));
        return i!=g.end() && i->first==x?i->second:x;
    }

    void compose(int p,const vector<Q> &g) {
        auto &f=e[p].g;
        if(g.size()==1 && f.size()<=1) {
            ull x=g[0].first,y=g[0].second;
            if(f.empty()) {
                f.push_back(g[0]);
                return;
            }
            if(f[0].second==x)f[0].second=y;
            if(f[0].first!=x && (cnt(p*2,x) || cnt(p*2+1,x))) {
                if(f[0].first<x)f.push_back(g[0]);
                else f.insert(f.begin(),g[0]);
            }
            f.erase(remove_if(f.begin(),f.end(),[&](Q &v){
                return v.first==v.second;
            }),f.end());
            return;
        }

        for(auto &[x,y]:f) {
            y=val(g,y);
        }
        h.clear();
        int k=0;
        for(auto &[x,y]:g) {
            while(k<(int)f.size() && f[k].first<x) {
                ++k;
            }
            if(k<(int)f.size() && f[k].first==x)continue;
            if(cnt(p*2,x) || cnt(p*2+1,x))h.push_back({x,y});
        }
        if(!h.empty()) {
            int k=f.size();
            f.insert(f.end(),h.begin(),h.end());
            inplace_merge(f.begin(),f.begin()+k,f.end());
        }
        f.erase(remove_if(f.begin(),f.end(),[&](Q &v){
            return v.first==v.second;
        }),f.end());
    }

    void add(int p,ull x,int c) {
        auto &h=e[p].h;
        auto i=lower_bound(h.begin(),h.end(),P(x,0));
        if(i!=h.end() && i->first==x)i->second+=c;
        else h.insert(i,{x,c});
    }

    bool map(int p,const vector<Q> &g) {
        auto &v=e[p];
        if(g.size()==1) {
            auto [x,y]=g[0];
            auto i=lower_bound(v.h.begin(),v.h.end(),P(x,0));
            if(i==v.h.end() || i->first!=x)return false;
            int c=i->second;
            if(c+cnt(p,y)==len(p)) {
                set(p,y);
                return true;
            }
            compose(p,g);
            v.h.erase(i);
            add(p,y,c);
            v.sum+=(y-x)*c,v.A&=y,v.O|=y,v.ok=false;
            return true;
        }

        if(v.h.size()==1) {
            ull x=v.h[0].first,y=val(g,x);
            if(x==y)return false;
            set(p,y);
            return true;
        }
        bool dif=false;
        int k=0;
        for(auto &[x,c]:v.h) {
            while(k<(int)g.size() && g[k].first<x) {
                ++k;
            }
            if(k==(int)g.size())break;
            dif|=g[k].first==x;
        }
        if(!dif)return false;
        compose(p,g);
        k=0;
        for(auto &[x,c]:v.h) {
            while(k<(int)g.size() && g[k].first<x) {
                ++k;
            }
            if(k==(int)g.size())break;
            if(g[k].first==x) {
                ull y=g[k].second;
                v.sum+=(y-x)*c,v.A&=y,v.O|=y;
                x=y;
            }
        }
        compact(v.h);
        if(v.h.size()==1)set(p,v.h[0].first);
        else v.ok=false;
        return true;
    }

    bool change(int p,ull x) {
        auto &v=e[p];
        if(near(p,x))return false;
        g.clear();
        int c=0,k=0;
        for(auto &[y,w]:v.h) {
            if(pop(y^x)>3)g.push_back({y,x}),c+=w;
        }
        if(!c)return false;
        if(c+cnt(p,x)==len(p)) {
            set(p,x);
            return true;
        }
        compose(p,g);
        for(auto &[y,w]:v.h) {
            if(pop(y^x)<=3)v.h[k++]={y,w};
            else v.sum+=(x-y)*w;
        }
        v.h.resize(k);
        add(p,x,c);
        v.A&=x,v.O|=x,v.ok=false;
        return true;
    }

    void push(int p) {
        auto &v=e[p];
        if(v.big)return;
        if(v.h.size()==1) {
            ull x=v.h[0].first;
            set(p*2,x),set(p*2+1,x);
        }
        else if(!v.g.empty()) {
            map(p*2,v.g),map(p*2+1,v.g);
        }
        v.g.clear();
    }

    bool update(int p) {
        auto &v=e[p];
        if(op==1 && near(p,x))return false;
        if(!v.big && v.h.size()==1 && v.h[0].first==x)return false;
        if(l<=l(p) && r(p)<=r) {
            if(op==3 || pop((v.A&~x)|(x&~v.O))>3) {
                set(p,x);
                return true;
            }
            if(!v.big)return change(p,x);
        }
        push(p);
        int m=(l(p)+r(p))/2;
        bool ok=false;
        if(l<=m)ok|=update(p*2);
        if(r>m)ok|=update(p*2+1);
        if(ok)pull(p);
        return ok;
    }

    ull query(int p) {
        if(l<=l(p) && r(p)<=r)return e[p].sum;
        if(!e[p].big && e[p].h.size()==1) {
            return e[p].h[0].first*(min(r,r(p))-max(l,l(p))+1);
        }
        push(p);
        int m=(l(p)+r(p))/2;
        ull res=0;
        if(l<=m)res+=query(p*2);
        if(r>m)res+=query(p*2+1);
        return res;
    }
} tr;

int main() {
    for(int d=3;d<=6;++d) {
        fill(st[d],st[d]+64,-1);
        for(int i=0;i<(1<<d);++i) {
            if(max(pop(i),d-pop(i))<=2) {
                st[d][i]=sc[d],ix[d][sc[d]++]=i;
            }
        }
    }
    int d;
    scanf("%d%d%d",&n,&m,&d);
    for(int i=1;i<=n;++i) {
        scanf("%llu",&a[i]);
    }
    tr.build(1,1,n);
    while(m--) {
        scanf("%d%d%d",&op,&l,&r);
        if(op==2)printf("%llu\n",tr.query(1));
        else {
            scanf("%llu",&x);
            tr.update(1);
        }
    }
    return 0;
}
```
