#include<bits/stdc++.h>
using namespace std;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

struct Arm {
    int c;
    int tip;
};

struct Bag {
    int val=0;
    map<int,Arm>states;
};

static void ia(Bag*bag,int d,const Arm&arm) {
    auto&st=bag->states;
    auto it=st.lower_bound(d);
    if(it!=st.end() && it->first==d) {
        if(it->second.c>=arm.c) {
            return;
        }
        it=st.erase(it);
    }
    if(it!=st.begin()) {
        auto p=prev(it);
        if(p->second.c>=arm.c) {
            return;
        }
    }
    while(it!=st.end() && it->second.c<=arm.c) {
        it=st.erase(it);
    }
    st.emplace_hint(it,d,arm);
}

static bool fp(const Bag*bag,int d,const Arm&arm,int h,int&od,Arm&oa) {
    const auto&st=bag->states;
    int ud=arm.c+2*h-1;
    auto it=st.upper_bound(ud);
    if(it==st.begin()) {
        return false;
    }
    --it;
    int lc=d-2*h+1;
    if(it->second.c<lc) {
        return false;
    }
    od=it->first;
    oa=it->second;
    return true;
}

int main() {

    constexpr int LOG=20;
    constexpr int INF=1000000000;

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        string s;
        scanf("%d",&n),read(s);
        s=" "+s;

        vector<vector<int>>graph(n+1);
        for(int i=1;i<n;++i) {
            int u,v;
            scanf("%d%d",&u,&v);
            graph[u].push_back(v);
            graph[v].push_back(u);
        }

        vector<int>fa(n+1),dep(n+1);
        vector<array<int,LOG>>up(n+1);
        vector<int>order;
        order.reserve(n);
        fa[1]=1;
        up[1].fill(1);
        order.push_back(1);
        for(int i=0;i<(int)order.size();++i) {
            int u=order[i];
            for(int v:graph[u]) {
                if(v==fa[u]) {
                    continue;
                }
                fa[v]=u;
                dep[v]=dep[u]+1;
                up[v][0]=u;
                for(int j=1;j<LOG;++j) {
                    up[v][j]=up[up[v][j-1]][j-1];
                }
                order.push_back(v);
            }
        }

        auto jump=[&](int u,int steps) {
            for(int j=0;j<LOG;++j) {
                if((steps>>j)&1) {
                    u=up[u][j];
                }
            }
            return u;
        };

        auto cbt=[&](int d,const Arm&arm,int len) {
            int td=d+len;
            return jump(arm.tip,dep[arm.tip]-td);
        };

        vector<int>height(n+1,0),bt(n+1,0);
        vector<int>need(n+1,INF),he(n+1,0);
        vector<Bag*>bags(n+1,nullptr);
        vector<pair<int,int>>ans;
        ans.reserve(n/3);

        for(int oi=n-1;oi>=0;--oi) {
            int u=order[oi];
            if(s[u]=='B') {
                int bh=0;
                int bht=u;
                int bn=INF;
                int bhe=0;
                bool removed=false;

                for(int v:graph[u]) {
                    if(fa[v]!=u) {
                        continue;
                    }
                    if(removed) {
                        if(s[v]=='W') {
                            delete bags[v];
                            bags[v]=nullptr;
                        }
                        continue;
                    }

                    int bh1=0;
                    int bt1=0;
                    int bn1=INF;
                    int be=0;

                    if(s[v]=='B') {
                        if(height[v]>0) {
                            bh1=height[v];
                            bt1=bt[v];
                            if(need[v]!=INF) {
                                bn1=need[v]-1;
                                be=he[v];
                            }
                        }
                    }
                    else {
                        Bag*child=bags[v];
                        bags[v]=nullptr;
                        if(child!=nullptr && !child->states.empty()) {
                            auto it=child->states.begin();
                            int k=it->first-dep[u];
                            bn1=k-1;
                            be=cbt(it->first,it->second,k);
                        }
                        delete child;
                    }

                    if(bn1!=INF && bn1<=bh) {
                        int start=jump(bht,dep[bht]-dep[u]-bn1);
                        ans.emplace_back(start,be);
                        removed=true;
                        continue;
                    }
                    if(bn!=INF && bn<=bh1) {
                        int start=jump(bt1,dep[bt1]-dep[u]-bn);
                        ans.emplace_back(start,bhe);
                        removed=true;
                        continue;
                    }

                    if(bh1>bh) {
                        bh=bh1;
                        bht=bt1;
                    }
                    if(bn1<bn) {
                        bn=bn1;
                        bhe=be;
                    }
                }

                if(!removed) {
                    height[u]=bh+1;
                    bt[u]=bht;
                    need[u]=bn;
                    he[u]=bhe;
                }
            }
            else {
                Bag*acc=nullptr;
                int heavy=-1;
                for(int v:graph[u]) {
                    if(fa[v]!=u || s[v]!='W' || bags[v]==nullptr) {
                        continue;
                    }
                    if(acc==nullptr || bags[v]->val>acc->val) {
                        acc=bags[v];
                        heavy=v;
                    }
                }
                if(acc==nullptr) {
                    acc=new Bag();
                }
                else {
                    bags[heavy]=nullptr;
                }

                int threshold=1-dep[u];
                while(!acc->states.empty() &&
                      acc->states.begin()->second.c<threshold) {
                    acc->states.erase(acc->states.begin());
                }

                auto ta=[&](int d,const Arm&arm) {
                    int od=0;
                    Arm oa{};
                    if(!fp(acc,d,arm,dep[u],od,oa)) {
                        return false;
                    }
                    int k=d+od-2*dep[u]+1;
                    int a=cbt(d,arm,k);
                    int b=cbt(od,oa,k);
                    ans.emplace_back(a,b);
                    return true;
                };

                bool removed=false;
                for(int v:graph[u]) {
                    if(fa[v]!=u) {
                        continue;
                    }
                    if(s[v]=='W') {
                        Bag*child=bags[v];
                        bags[v]=nullptr;
                        if(child==nullptr) {
                            continue;
                        }
                        if(!removed) {
                            // Query the whole branch before inserting any of
                            // it.
                            for(const auto&entry:child->states) {
                                if(entry.second.c<threshold) {
                                    continue;
                                }
                                if(ta(entry.first,entry.second)) {
                                    removed=true;
                                    break;
                                }
                            }
                            if(!removed) {
                                acc->val+=child->val;
                                for(const auto&entry:child->states) {
                                    if(entry.second.c<threshold) {
                                        continue;
                                    }
                                    ia(acc,entry.first,entry.second);
                                }
                            }
                        }
                        delete child;
                    }
                    else {
                        if(removed || height[v]==0) {
                            continue;
                        }
                        int d=dep[u];
                        Arm arm{height[v]-d,bt[v]};
                        if(ta(d,arm)) {
                            removed=true;
                        }
                        else {
                            ia(acc,d,arm);
                            ++acc->val;
                        }
                    }
                }

                if(removed) {
                    delete acc;
                }
                else {
                    bags[u]=acc;
                }
            }
        }

        printf("%d\n",(int)(ans.size()));
        for(auto [u,v]:ans) {
            printf("%d %d\n",u,v);
        }
        for(Bag*bag:bags) {
            delete bag;
        }
    }
    return 0;
}
