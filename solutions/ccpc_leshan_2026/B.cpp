#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Event {
    ll time;
    int type,l,r,version;
    bool operator>(const Event&other) const {
        return time>other.time;
    }
};
int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        ll L,K;
        scanf("%d%lld%lld",&n,&L,&K);
        vector<ll>p1(n),last(n),ans(n,-1);
        vector<int>direction(n),velocity(n),blockers(n),ev(n),cs(n,-1);
        vector<unsigned char>alive(n,1),active(size_t(n)*n);
        int rem=n;
        for(int i=0;i<n;++i) {
            ll a;
            char d;
            scanf("%lld %c",&a,&d);
            p1[i]=2*a;
            direction[i]=d=='E'?1:-1;
            if((direction[i]==1 && a==L) ||
               (direction[i]==-1 && a==0)) {
                alive[i]=0;
                ans[i]=0;
                --rem;
            }
        }
        for(int i=0;i<n;++i) {
            if(alive[i]) {
                for(int j=i+1;j<n;++j) {
                    if(alive[j] && direction[i]!=direction[j]) {
                        ll gap=
                            direction[i]==1?p1[j]-p1[i]:p1[i]-p1[j];
                        if(gap>0 && gap<=2*K) {
                            active[size_t(i)*n+j]=1;
                            ++blockers[i];
                        }
                    }
                }
            }
        }
        for(int i=0;i<n;++i) {
            velocity[i]=alive[i] && blockers[i]==0?direction[i]:0;
        }
        vector<vector<int>>pre(2,vector<int>(n,-1)),
            next(2,vector<int>(n,-1));
        vector<vector<int>>version(2,vector<int>(n)),
            ds(2,vector<int>(n,-1)),seen(2,vector<int>(n,-1));
        auto tl=[&](int i,int j) {
            if(direction[i]!=direction[j]) {
                return direction[i]==-1;
            }
            return direction[i]==1?i<j:i>j;
        };
        auto x1=[&](int list,int i,ll time) {
            return p1[i]+velocity[i]*(time-last[i])+
                   (list==1 && direction[i]==1?2*K:0);
        };
        priority_queue<Event,vector<Event>,greater<Event>>heap;
        auto se=[&](int list,int i,ll time) {
            if(i<0 || !alive[i]) {
                return;
            }
            int j=next[list][i];
            if(j<0 || !alive[j] || velocity[i]<=velocity[j] || !tl(j,i)) {
                return;
            }
            ll gap=x1(list,j,time)-x1(list,i,time);
            assert(gap>=0 && gap%(velocity[i]-velocity[j])==0);
            ll when=time+gap/(velocity[i]-velocity[j]);
            assert(when>time);
            heap.push({when,list,i,j,version[list][i]});
        };
        auto se1=[&](int i,ll time) {
            if(!alive[i] || velocity[i]==0) {
                return;
            }
            ll p=x1(0,i,time);
            ll when=time+(velocity[i]==1?2*L-p:p);
            assert(when>time);
            heap.push({when,2,i,-1,ev[i]});
        };
        for(int list=0;list<2;++list) {
            vector<int>order;
            for(int i=0;i<n;++i) {
                if(alive[i]) {
                    order.push_back(i);
                }
            }
            sort(order.begin(),order.end(),[&](int i,int j) {
                ll x=x1(list,i,0),y=x1(list,j,0);
                return x!=y?x<y:tl(i,j);
            });
            for(int p=0;p<int(order.size());++p) {
                int i=order[p];
                pre[list][i]=p?order[p-1]:-1;
                next[list][i]=p+1<int(order.size())?order[p+1]:-1;
            }
            for(int i:order) {
                se(list,i,0);
            }
        }
        for(int i=0;i<n;++i) {
            se1(i,0);
        }
        int epoch=0;
        auto valid=[&](const Event&e) {
            if(!alive[e.l]) {
                return false;
            }
            if(e.type==2) {
                return ev[e.l]==e.version && velocity[e.l]!=0;
            }
            return alive[e.r] && next[e.type][e.l]==e.r &&
                   version[e.type][e.l]==e.version;
        };
        while(rem) {
            while(!heap.empty() && !valid(heap.top())) {
                heap.pop();
            }
            assert(!heap.empty());
            ll time=heap.top().time;
            ++epoch;
            vector<pair<int,int>>dirty;
            vector<int>changed,exits;
            auto md=[&](int list,int i) {
                if(i>=0 && ds[list][i]!=epoch) {
                    ds[list][i]=epoch;
                    ++version[list][i];
                    dirty.emplace_back(list,i);
                }
            };
            auto mc=[&](int i) {
                if(cs[i]!=epoch) {
                    cs[i]=epoch;
                    changed.push_back(i);
                }
            };
            auto cp=[&](int i,int j,bool to) {
                if(i>j) {
                    swap(i,j);
                }
                auto&flag=active[size_t(i)*n+j];
                if(bool(flag)!=to) {
                    flag=to;
                    blockers[i]+=to?1:-1;
                    mc(i);
                }
            };
            while(!heap.empty() && heap.top().time==time) {
                Event e=heap.top();
                heap.pop();
                if(!valid(e)) {
                    continue;
                }
                if(e.type==2) {
                    exits.push_back(e.l);
                    continue;
                }
                int list=e.type;
                if(seen[list][e.l]==epoch) {
                    continue;
                }
                ll val=x1(list,e.l,time);
                int first=e.l;
                while(pre[list][first]>=0 &&
                      x1(list,pre[list][first],time)==val) {
                    first=pre[list][first];
                }
                vector<int>group,east,west;
                int after=first;
                while(after>=0 && x1(list,after,time)==val) {
                    group.push_back(after);
                    seen[list][after]=epoch;
                    (direction[after]==1?east:west).push_back(after);
                    after=next[list][after];
                }
                for(int i:east) {
                    for(int j:west) {
                        cp(i,j,list==1);
                    }
                }
                int before=pre[list][first];
                md(list,before);
                for(int i:group) {
                    md(list,i);
                }
                sort(group.begin(),group.end(),tl);
                if(before>=0) {
                    next[list][before]=group.front();
                }
                if(after>=0) {
                    pre[list][after]=group.back();
                }
                for(int p=0;p<int(group.size());++p) {
                    int i=group[p];
                    pre[list][i]=p?group[p-1]:before;
                    next[list][i]=
                        p+1<int(group.size())?group[p+1]:after;
                }
            }
            for(int i:exits) {
                if(alive[i]) {
                    p1[i]=x1(0,i,time);
                    last[i]=time;
                    alive[i]=0;
                    --rem;
                    assert(time%2==0);
                    ans[i]=time/2;
                    ++ev[i];
                    for(int list=0;list<2;++list) {
                        int before=pre[list][i],after=next[list][i];
                        if(before>=0) {
                            next[list][before]=after;
                        }
                        if(after>=0) {
                            pre[list][after]=before;
                        }
                        md(list,before);
                        md(list,i);
                        pre[list][i]=next[list][i]=-1;
                    }
                    for(int j=0;j<n;++j) {
                        if(j!=i && direction[i]!=direction[j]) {
                            cp(i,j,false);
                        }
                    }
                }
            }
            for(int i:changed) {
                if(alive[i]) {
                    int v=blockers[i]?0:direction[i];
                    if(velocity[i]!=v) {
                        p1[i]=x1(0,i,time);
                        last[i]=time;
                        velocity[i]=v;
                        ++ev[i];
                        for(int list=0;list<2;++list) {
                            md(list,pre[list][i]);
                            md(list,i);
                        }
                        se1(i,time);
                    }
                }
            }
            for(auto [list,i]:dirty) {
                se(list,i,time);
            }
        }
        for(int i=0;i<n;++i) {
            printf("%lld%c",ans[i],(i+1==n?'\n':' '));
        }
    }
}
