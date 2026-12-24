#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Group {
    ll val;
    int count;
};

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);

        vector<ll>a(n),b(n);
        for(auto&x:a) {
            scanf("%lld",&x);
        }
        for(auto&x:b) {
            scanf("%lld",&x);
        }

        sort(a.begin(),a.end());
        sort(b.begin(),b.end());

        vector<Group>groups;
        groups.reserve(n);
        for(int i=0;i<n;) {
            int j=i+1;
            while(j<n && b[j]==b[i]) {
                ++j;
            }
            groups.push_back({b[i],j-i});
            i=j;
        }

        int m=static_cast<int>(groups.size());
        vector<int>order(m);
        iota(order.begin(),order.end(),0);
        sort(order.begin(),order.end(),[&](int x,int y) {
            ll dx=groups[x].val-groups[x].count;
            ll dy=groups[y].val-groups[y].count;
            return dx<dy;
        });

        vector<char>unlocked(m,false);
        ll fc=0;
        for(int id:order) {
            ll threshold=groups[id].val-groups[id].count;
            if(threshold>fc) {
                break;
            }
            unlocked[id]=true;
            fc+=groups[id].count;
        }

        bool possible=true;
        int ptr=0;
        for(int i=0;i<m;++i) {
            ll val=groups[i].val;
            while(ptr<n && a[ptr]<val) {
                ++ptr;
            }
            int start=ptr;
            while(ptr<n && a[ptr]==val) {
                ++ptr;
            }
            int have=ptr-start;

            if(!unlocked[i] && have<groups[i].count) {
                possible=false;
                break;
            }
        }

        printf("%s\n",(possible?"YES":"NO"));
    }

    return 0;
}
