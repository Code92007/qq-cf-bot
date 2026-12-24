# J · Journey

本版 C++17 已编译通过，通过 11463 组样例或独立检查器校验。

## 题意

给定每个数出现两次的序列。构造合法括号串，使括号配对边与同值位置连边合在一起恰好组成一个环。

## 题解

**做法与正确性**

把每个值的两个出现位置先连边，得到 $n$ 条互不相交的路径。我们不断选择当前尚未匹配的、在位置顺序中相邻的两个端点，加入一条括号匹配边，并从双向链表中删除这两个端点。若它们属于同一条路径，暂时不能选择，否则会提前封成一个小环；只有最后剩两个端点时才允许封环。用并查集维护路径所属分量，队列维护可能相邻的端点对。

在最后一步前，每个分量都是一条路径，而且恰有两个未匹配端点。若还有至少两个分量，按位置排序的端点序列中一定有一对相邻端点属于不同分量。连接它们会把两条路径合并，端点数减少二。因此算法一定能继续，最后形成包含全部顶点的一个环。

每次只匹配当前相邻的未匹配位置，所以不会产生交叉弧。把较小位置写为 `(`、较大位置写为 `)`，得到的非交叉完美匹配恰好对应合法括号序列。初始把所有相邻位置加入队列；每次删除后只需加入新产生的一对邻居。遇到已删除或不再相邻的队列项就跳过。同一分量的端点对被跳过后，其分量以后只会合并，不会拆开；若它最终成为最后一对，其新邻接关系会在最后一次删除时重新入队。总队列长度 $O(n)$，时间 $O(n\alpha(n))$，空间 $O(n)$。

## 代码

```cpp
#include<bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int>p,s;
    DSU(int n):p(n),s(n,1) {
        iota(p.begin(),p.end(),0);
    }
    int find(int x) {
        while(p[x]!=x) {
            p[x]=p[p[x]];
            x=p[x];
        }
        return x;
    }
    void join(int x,int y) {
        x=find(x);
        y=find(y);
        if(x==y) {
            return;
        }
        if(s[x]<s[y]) {
            swap(x,y);
        }
        p[y]=x;
        s[x]+=s[y];
    }
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        int N=2*n;
        DSU dsu(N);
        vector<int>first(n+1,-1),l1(N),r1(N);
        vector<char>alive(N,1);
        for(int i=0;i<N;++i) {
            int a;
            scanf("%d",&a);
            if(first[a]<0) {
                first[a]=i;
            }
            else {
                dsu.join(i,first[a]);
            }
            l1[i]=i-1;
            r1[i]=i+1;
        }
        queue<pair<int,int>>q;
        for(int i=0;i+1<N;++i) {
            q.push({i,i+1});
        }
        int remain=N;
        string ans(N,'?');
        while(!q.empty()) {
            auto [u,v]=q.front();
            q.pop();
            if(!alive[u] || !alive[v] || r1[u]!=v) {
                continue;
            }
            if(remain>2 && dsu.find(u)==dsu.find(v)) {
                continue;
            }
            ans[u]='(';
            ans[v]=')';
            dsu.join(u,v);
            alive[u]=alive[v]=0;
            remain-=2;
            int l=l1[u],r=r1[v];
            if(l>=0) {
                r1[l]=r;
            }
            if(r<N) {
                l1[r]=l;
            }
            if(l>=0 && r<N) {
                q.push({l,r});
            }
        }
        printf("%s\n",(ans).c_str());
    }
}
```
