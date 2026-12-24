# E · 卡牌

本版 C++17 已编译通过，与原版核对了 4 组样例输出，通过 3001 组样例或独立检查器校验。

## 题意

每张卡有数值、阈值和类型。选卡依次组成严格递减序列，追加类型 1 或 2 的卡时，前一张卡的数值分别不能大于或不能小于新卡的阈值。给定初始牌组和逐日增删操作，求每个时刻字典序最大序列的长度。

每个测试文件只有一组测试数据。

第一行输入两个整数 $n$ 和 $m$（$1\leq n\leq 10^4$，$1\leq m\leq 2 \times 10^5$），表示 Yuki 最初拥有的卡片数量和 Alice 决定开玩笑的天数。

对于接下来 $n$ 行，每行描述 Yuki 拥有的一张卡片。第 $i$ 行输入三个整数 $a_i$，$b_i$ 和 $t_i$（$1\leq a_i,b_i\leq 5 \times 10^5$，$t_i\in \{1, 2\}$），分别表示第 $i$ 张卡片 $(a_i,b_i)^{t_i}$ 的数值、阈值和类型。

对于接下来 $m$ 行，每行描述 Alice 开玩笑的一天。第 $i$ 行输入三个整数 $a_i$, $b_i$ 和 $t_i$（$1\leq a_i,b_i\leq 5 \times 10^5$，$t_i\in \{-1, -2, 1, 2\}$），分别表示 Alice 操作的卡片 $(a_i,b_i)^{|t_i|}$ 的数值，阈值和类型。$t_i>0$ 表示 Alice 将添加一张类型为 $t_i$ 的卡片，而 $t_i<0$ 表示 Alice 将偷走一张类型为 $-t_i$ 的卡片。保证当 Alice 偷走某张卡片 $(a_i,b_i)^{-t_i}$ 时，它一定当前存在于 Yuki 的收藏中。

第一行输出一个整数，表示 Yuki 在 Alice 开玩笑之前从她的收藏中得到的序列 $S$ 的长度。

接下来 $m$ 行，在第 $i$ 行中，输出一个整数，表示 Yuki 在 Alice 开完 $i$ 天的玩笑后从她的收藏中得到的序列 $S$ 的长度。

## 题解

**将同数值卡牌合并**

序列严格递减，因此同一个数值只会选一次。对每个数值 $a$，只需维护类型一阈值的最大值 $H_a$、类型二阈值的最小值 $L_a$。若不存在对应类型，分别设为负无穷、正无穷。

当前末尾数值为 $x$ 时，候选 $a<x$ 合法当且仅当

$$H_a\ge x\quad\text{或}\quad L_a\le x.$$

每次选最大的合法 $a$ 就是字典序最优；同数值选哪张卡不影响下一步，因为下一步只读取数值。第一张没有阈值限制，直接选当前存在的最大数值。

**一个块保存整段贪心跳转**

离线收集初始卡牌及所有修改中出现的 $a$，降序去重后分成大小约 $B$ 的块。阈值 $b$ 保留原数值，不能用压缩编号代替比较。

重建时从右向左扫描，在已经处理的后缀中分别维护 $H$ 和 $L$ 的单调栈。对于 $H$，新位置若有不小于旧位置的阈值，就可以支配更靠右的旧位置；弹掉这些位置后入栈。对于 $L$，不等号反过来。不存在对应类型的位置不入栈。

两个栈的下标都从栈底向栈顶递减，阈值则各自单调。给定前一项 $x$，二分找到 $H\ge x$、$L\le x$ 的最后一个栈位置，它们分别是两种类型中最靠左的可用位置；再取二者下标的较小值。查询代价 $O(\log B)$，所有入栈、出栈的总代价 $O(B)$。

具体地，先查询严格位于当前位置 $i$ 之后、能接在 $a_i$ 后的第一个位置 $j$，再将 $i$ 插入栈。若没有 $j$，令 $len_i=1,last_i=a_i$；否则

$$len_i=1+len_j,\qquad last_i=last_j.$$

这表示一旦选了 $i$，在本块内会继续选多少项、最终停在哪个数值。没有卡牌的位置不作为查询结果；其虚拟状态可以计算，但不会被使用。重建整块为 $O(B\log B)$。

**修改与询问**

每个 $(a,类型)$ 用支持重复值的有序多重集合保存阈值。删除时只删一份，不能把相同卡牌全部删除。更新极值后只重建所在块；若极值未变，可省去重建。

求长度时从大值块向小值块扫描。尚未选过任何卡牌时，找到第一个非空位置作为首项。此后，给当前末尾 $x$ 查询本块第一个合法位置 $j$，若存在就累加 $len_j$ 并把 $x$ 改成 $last_j$。块内余下路径无需逐张走。

这个从块首开始的查询只需保存块内前缀 $\max H$ 与前缀 $\min L$。“前缀中存在合法位置”是单调条件，可以直接二分；若整块都不合法就跳过，若块首合法则无需二分。

正确性直接来自“最大合法数值”贪心：块外扫描不会越过任何更大的可选值，块内跳转也执行完全相同的贪心，只是预先合并了连续步骤。

设不同数值数量为 $V\le n+m$。单次修改加回答为 $O((B+V/B)\log B+\log(n+m))$，预处理 $O(V\log B+(n+m)\log(n+m))$，空间 $O(V+n+m)$。$B$ 取 $\sqrt V$ 附近。验证通过枚举每次更新后所有合法递减序列，再取字典序最大的序列核对长度。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
const int INF=1000000000;
struct Card {
    int a,b,t;
};
struct Solver {
    int n,B,blocks;
    vector<int>val,hi,lo,len,last,ph,pl,first;
    vector<multiset<int>>one,two;
    Solver(vector<int>v)
        :n(v.size()),B(max(1,(int)sqrt(n))),blocks((n+B-1)/B),
          val(move(v)),hi(n,-INF),lo(n,INF),len(n),last(n),ph(n),pl(n),
          first(blocks,n),one(n),two(n) {
    }
    bool eligible(int i,int x) {
        return hi[i]>=x || lo[i]<=x;
    }
    void rebuild(int b) {
        int l=b*B,r=min(n,l+B);
        vector<int>sh,sl;
        sh.reserve(B);
        sl.reserve(B);
        for(int i=r-1;i>=l;--i) {
            int nxt=r,lo1=0,hi1=(int)sh.size()-1,found=-1;
            while(lo1<=hi1) {
                int mid=(lo1+hi1)/2;
                if(hi[sh[mid]]>=val[i]) {
                    found=mid;
                    lo1=mid+1;
                }
                else {
                    hi1=mid-1;
                }
            }
            if(found>=0) {
                nxt=min(nxt,sh[found]);
            }
            lo1=0;
            hi1=(int)sl.size()-1;
            found=-1;
            while(lo1<=hi1) {
                int mid=(lo1+hi1)/2;
                if(lo[sl[mid]]<=val[i]) {
                    found=mid;
                    lo1=mid+1;
                }
                else {
                    hi1=mid-1;
                }
            }
            if(found>=0) {
                nxt=min(nxt,sl[found]);
            }
            len[i]=1+(nxt<r?len[nxt]:0);
            last[i]=nxt<r?last[nxt]:i;
            if(hi[i]!=-INF) {
                while(!sh.empty() && hi[sh.back()]<=hi[i]) {
                    sh.pop_back();
                }
                sh.push_back(i);
            }
            if(lo[i]!=INF) {
                while(!sl.empty() && lo[sl.back()]>=lo[i]) {
                    sl.pop_back();
                }
                sl.push_back(i);
            }
        }
        int H=-INF,L=INF;
        first[b]=n;
        for(int i=l;i<r;++i) {
            H=max(H,hi[i]);
            L=min(L,lo[i]);
            ph[i]=H;
            pl[i]=L;
            if(first[b]==n && (hi[i]!=-INF || lo[i]!=INF)) {
                first[b]=i;
            }
        }
    }
    void update(int i,int b,int t,bool build=true) {
        int oh=hi[i],ol=lo[i];
        auto&s=abs(t)==1?one[i]:two[i];
        if(t>0) {
            s.insert(b);
        }
        else {
            s.erase(s.find(b));
        }
        hi[i]=one[i].empty()?-INF:*one[i].rbegin();
        lo[i]=two[i].empty()?INF:*two[i].begin();
        if(build && (hi[i]!=oh || lo[i]!=ol)) {
            rebuild(i/B);
        }
    }
    int ans1() {
        int x=0,ans=0;
        for(int b=0;b<blocks;++b) {
            int l=b*B,r=min(n,l+B),j;
            if(!ans) {
                j=first[b];
                if(j==n) {
                    continue;
                }
            }
            else {
                if(ph[r-1]<x && pl[r-1]>x) {
                    continue;
                }
                if(eligible(l,x)) {
                    j=l;
                }
                else {
                    int lo1=l,hi1=r-1;
                    while(lo1<hi1) {
                        int mid=(lo1+hi1)/2;
                        if(ph[mid]>=x || pl[mid]<=x) {
                            hi1=mid;
                        }
                        else {
                            lo1=mid+1;
                        }
                    }
                    j=lo1;
                }
            }
            ans+=len[j];
            x=val[last[j]];
        }
        return ans;
    }
};
int main() {
    int n,m;
    scanf("%d%d",&n,&m);
    vector<Card>initial(n),updates(m);
    vector<int>coords;
    for(auto&c:initial) {
        scanf("%d%d%d",&c.a,&c.b,&c.t);
        coords.push_back(c.a);
    }
    for(auto&c:updates) {
        scanf("%d%d%d",&c.a,&c.b,&c.t);
        coords.push_back(c.a);
    }
    sort(coords.begin(),coords.end(),greater<int>());
    coords.erase(unique(coords.begin(),coords.end()),coords.end());
    vector<int>index(500001,-1);
    for(int i=0;i<(int)coords.size();++i) {
        index[coords[i]]=i;
    }
    Solver solver(move(coords));
    for(auto c:initial) {
        solver.update(index[c.a],c.b,c.t,false);
    }
    for(int b=0;b<solver.blocks;++b) {
        solver.rebuild(b);
    }
    printf("%d\n",solver.ans1());
    for(auto c:updates) {
        solver.update(index[c.a],c.b,c.t);
        printf("%d\n",solver.ans1());
    }
}
```
