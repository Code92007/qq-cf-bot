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

int main() {

    int T;
    if(!((scanf("%d",&T)==1))) {
        return 0;
    }
    while(T--) {
        int n;
        scanf("%d",&n);
        vector<array<int,3>>points(n);
        for(auto&p:points) {
            scanf("%d%d%d",&p[0],&p[1],&p[2]);
        }
        vector<int>can(n);
        iota(can.begin(),can.end(),0);
        while(can.size()>1) {
            sort(can.begin(),can.end(),
                 [&](int i,int j) { return points[i][0]<points[j][0];});
            int mid=int(can.size())/2;
            vector<int>l(can.begin(),can.begin()+mid);
            vector<int>r(can.begin()+mid,can.end());
            sort(l.begin(),l.end(),
                 [&](int i,int j) { return points[i][1]<points[j][1];});
            sort(r.begin(),r.end(),
                 [&](int i,int j) { return points[i][2]<points[j][2];});
            array<int,3>query={points[can[mid]][0],
                                  points[l[l.size()/2]][1],
                                  points[r[r.size()/2]][2]};
            (printf("? %d %d %d\n",query[0],query[1],query[2]),
             fflush(stdout));
            string reply;
            if(!((read(reply))) || reply.size()!=3) {
                return 0;
            }
            vector<int>next;
            for(int i:can) {
                bool ok=true;
                for(int d=0;d<3;++d) {
                    if((query[d]>points[i][d])!=(reply[d]=='1')) {
                        ok=false;
                    }
                }
                if(ok) {
                    next.push_back(i);
                }
            }
            can.swap(next);
            if(can.empty()) {
                return 0;
            }
        }
        auto ans=points[can[0]];
        (printf("! %d %d %d\n",ans[0],ans[1],ans[2]),fflush(stdout));
    }
}
