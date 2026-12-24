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

struct Event {
    int x,y,delta;
};
int main() {
    int T;
    scanf("%d",&T);
    while(T--) {
        int d;
        scanf("%d",&d);
        vector<string>input(d);
        int L=0;
        for(auto&s:input) {
            read(s);
            L=max(L,(int)s.size());
        }
        vector<int>self(L);
        vector<vector<Event>>events(L+1);
        for(auto&s:input) {
            int len=s.size(),q=0;
            for(int i=0;i<len;++i) {
                q=min(d+2,q*2+s[i]-'0');
                int k=len-1-i;
                self[k]=min(d+1,self[k]+q-1);
            }
            int lower=-1;
            for(int k=0;k<len;++k) {
                char bit=s[len-1-k];
                if(lower>=0) {
                    events[k].push_back({k,lower,1});
                    if(bit=='0') {
                        events[k+1].push_back({k,lower,-1});
                    }
                }
                if(bit=='1') {
                    lower=k;
                }
            }
        }
        map<pair<int,int>,int>count;
        set<tuple<int,int,int>>best;
        bool found=false;
        for(int k=0;k<L;++k) {
            for(auto e:events[k]) {
                auto key=make_pair(e.x,e.y);
                int old=count[key];
                if(old) {
                    best.erase({-old,e.x,e.y});
                }
                int now=old+e.delta;
                if(now) {
                    count[key]=now;
                    best.insert({-now,e.x,e.y});
                }
                else {
                    count.erase(key);
                }
            }
            if(!best.empty()) {
                auto [negative,x,y]=*best.begin();
                int f=-negative;
                if(f>=self[k]) {
                    printf("%d %d %d %d\n",k,x,y,f);
                    found=true;
                    break;
                }
            }
        }
        if(!found) {
            printf("%d\n",-1);
        }
    }
}
