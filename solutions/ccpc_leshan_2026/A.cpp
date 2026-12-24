#include<bits/stdc++.h>
#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC optimize("O3")
#endif
using namespace std;
using u32=uint32_t;
struct RadixHeap {
    array<vector<pair<u32,u32>>,33>bucket;
    u32 last=0;
    size_t count=0;
    static int index(u32 x) {
        return x?32-__builtin_clz(x):0;
    }
    void push(u32 key,u32 val) {
        assert(key>=last);
        bucket[index(key^last)].emplace_back(key,val);
        ++count;
    }
    pair<u32,u32>pop() {
        if(bucket[0].empty()) {
            int i=1;
            while(bucket[i].empty()) {
                ++i;
            }
            last=numeric_limits<u32>::max();
            for(auto entry:bucket[i]) {
                last=min(last,entry.first);
            }
            for(auto entry:bucket[i]) {
                bucket[index(entry.first^last)].push_back(entry);
            }
            bucket[i].clear();
        }
        auto ans=bucket[0].back();
        bucket[0].pop_back();
        --count;
        return ans;
    }
};
int main() {

    int n,m;
    scanf("%d%d",&n,&m);
    const int INF=1000000000;
    vector<vector<int>>edge(n,vector<int>(n,INF)),dis=edge;
    for(int i=0;i<n;++i) {
        dis[i][i]=0;
    }
    for(int t=0;t<m;++t) {
        int u,v,w;
        scanf("%d%d%d",&u,&v,&w);
        --u;
        --v;
        edge[u][v]=edge[v][u]=dis[u][v]=dis[v][u]=w;
    }
    int s1,s2;
    scanf("%d%d",&s1,&s2);
    --s1;
    --s2;
    for(int k=0;k<n;++k) {
        for(int i=0;i<n;++i) {
            int base=dis[i][k];
            int*row=dis[i].data(),*via=dis[k].data();
            for(int j=0;j<n;++j) {
                row[j]=min(row[j],base+via[j]);
            }
        }
    }
    vector<vector<int>>cost(n,vector<int>(n,INF)),order(n,vector<int>(n));
    for(int a=0;a<n;++a) {
        cost[a][a]=0;
        for(int k=0;k<n;++k) {
            int base=2*dis[a][k];
            int*row=cost[a].data(),*weights=edge[k].data();
            for(int i=0;i<n;++i) {
                row[i]=min(row[i],base+weights[i]);
            }
        }
        iota(order[a].begin(),order[a].end(),0);
        sort(order[a].begin(),order[a].end(),
             [&](int i,int j) { return cost[a][i]<cost[a][j];});
    }
    int states=n*n;
    const u32 UNREACHED=numeric_limits<u32>::max();
    vector<u32>ans(states,UNREACHED);
    vector<array<int,2>>done(states),cursor(states);
    vector<vector<int>>sc(n,vector<int>(n));
    for(int i=0;i<n;++i) {
        for(int j=0;j<n;++j) {
            sc[i][j]=cost[i][order[i][j]];
        }
    }
    RadixHeap heap;
    vector<int>rr(n,n),rc(n,n);
    int dis1=0;
    // Each person needs at least its ordinary shortest-path distance.
    // A single synchronized teleport gives a matching upper bound in many
    // states.
    for(int i=0;i<n;++i) {
        for(int j=0;j<n;++j) {
            int lower=max(dis[s1][i],dis[s2][j]);
            int upper=max(cost[s1][i],cost[s2][j]);
            if(lower==upper) {
                ans[i*n+j]=lower;
                ++dis1;
                --rr[i];
                --rc[j];
            }
        }
    }
    auto schedule=[&](int state,int axis) {
        int a=state/n,b=state%n;
        int origin=axis==0?a:b,other=axis==0?b:a;
        int&p=cursor[state][axis];
        while(p<n) {
            int tar=order[origin][p],val1=sc[origin][p];
            if((axis==0?rr[tar]:rc[tar])==0) {
                ++p;
                continue;
            }
            int&covered=done[other*n+tar][axis];
            while(covered<n) {
                int des=order[other][covered];
                int next=axis==0?tar*n+des:des*n+tar;
                if(ans[next]==UNREACHED) {
                    break;
                }
                ++covered;
            }
            if(covered<n && sc[other][covered]<=val1) {
                heap.push(ans[state]+u32(val1),states+2*state+axis);
                return;
            }
            ++p;
        }
    };
    if(dis1<states) {
        for(int state=0;state<states;++state) {
            if(ans[state]!=UNREACHED) {
                schedule(state,0);
                schedule(state,1);
            }
        }
    }
    while(heap.count && dis1<states) {
        auto [time,id]=heap.pop();
        int encoded=int(id)-states,state=encoded/2,axis=encoded%2;
        int a=state/n,b=state%n;
        int origin=axis==0?a:b,other=axis==0?b:a;
        int tar=order[origin][cursor[state][axis]],
            val1=sc[origin][cursor[state][axis]];
        int&covered=done[other*n+tar][axis];
        while(covered<n && sc[other][covered]<=val1) {
            int des=order[other][covered++];
            int next=axis==0?tar*n+des:des*n+tar;
            if(ans[next]==UNREACHED) {
                ans[next]=time;
                ++dis1;
                --rr[next/n];
                --rc[next%n];
                schedule(next,0);
                schedule(next,1);
            }
        }
        ++cursor[state][axis];
        schedule(state,axis);
    }
    for(int i=0;i<n;++i) {
        for(int j=0;j<n;++j) {
            printf("%u%c",ans[i*n+j],(j+1==n?'\n':' '));
        }
    }
}
