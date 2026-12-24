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
