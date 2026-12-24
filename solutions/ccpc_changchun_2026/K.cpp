#include<bits/stdc++.h>
using namespace std;
struct Segment {
    int l,r,id;
};
int main() {
    int n,m,q;
    scanf("%d%d%d",&n,&m,&q);
    vector<pair<int,int>>ops(m+1);
    for(int i=1;i<=m;++i) {
        scanf("%d%d",&ops[i].first,&ops[i].second);
    }
    vector<vector<pair<int,int>>>q1(m+1);
    for(int i=0,l,r;i<q;++i) {
        scanf("%d%d",&l,&r);
        q1[r].push_back({l,i});
    }
    vector<int>bit(m+1),ans(q);
    auto add=[&](int i,int x) {
        for(;i<=m;i+=i&-i) {
            bit[i]+=x;
        }
    };
    auto sum=[&](int i) {
        int r=0;
        for(;i;i-=i&-i) {
            r+=bit[i];
        }
        return r;
    };
    deque<Segment>d;
    for(int i=1;i<=m;++i) {
        auto [type,x]=ops[i];
        if(type==0) {
            while(!d.empty() && d.front().r<=x) {
                add(d.front().id,-1);
                d.pop_front();
            }
            if(!d.empty() && d.front().l<=x) {
                d.front().l=x+1;
            }
            d.push_front({1,x,i});
        }
        else {
            while(!d.empty() && d.back().l>=x) {
                add(d.back().id,-1);
                d.pop_back();
            }
            if(!d.empty() && d.back().r>=x) {
                d.back().r=x-1;
            }
            d.push_back({x,n,i});
        }
        add(i,1);
        for(auto [l,j]:q1[i]) {
            ans[j]=sum(i)-sum(l-1);
        }
    }
    for(int x:ans) {
        printf("%d\n",x);
    }
}
