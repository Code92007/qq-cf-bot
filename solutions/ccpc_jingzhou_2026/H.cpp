#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;

using u64=ull;
using u128=unsigned __int128;

struct Event {
    u128 p;
    int exponent;
    int delta;
};

string td(u128 val) {
    if(val==0) {
        return "0";
    }
    string res;
    while(val>0) {
        res.push_back(char('0'+static_cast<int>(val%10)));
        val/=10;
    }
    reverse(res.begin(),res.end());
    return res;
}

u128 ca(vector<Event>&events,int k,int me) {
    sort(events.begin(),events.end(),
         [](const Event&a,const Event&b) { return a.p<b.p;});

    vector<Event>buffer;
    buffer.reserve(events.size());
    u128 ans=0;

    for(int h=1;h<=me && !events.empty();++h) {
        const u64 bit=1ULL<<(h-1);
        size_t ac=0;
        size_t zc=0;

        for(const Event&event:events) {
            if(event.exponent<h) {
                continue;
            }
            ++ac;
            if((static_cast<u64>(event.p)&bit)==0) {
                ++zc;
            }
        }

        buffer.resize(ac);
        size_t nz=0;
        size_t no=zc;

        // Stable partition by the next coordinate bit, filtering expired
        // events.
        for(const Event&event:events) {
            if(event.exponent<h) {
                continue;
            }
            if((static_cast<u64>(event.p)&bit)==0) {
                buffer[nz++]=event;
            }
            else {
                buffer[no++]=event;
            }
        }
        events.swap(buffer);

        const u64 S=(1ULL<<h)-1;
        bool hp=false;
        u64 pr=0;
        u128 pp=0;
        int coverage=0;
        size_t index=0;

        while(index<events.size()) {
            const u128 p=events[index].p;
            const u64 residue=static_cast<u64>(p)&S;

            if(!hp || residue!=pr) {
                coverage=0;
            }
            else {
                const u128 nc=(p-pp)>>h;
                const int calc=min(coverage,k-coverage);
                ans+=nc*static_cast<u128>(calc);
            }

            // Equal coordinates necessarily have equal residues.
            int change=0;
            while(index<events.size() && events[index].p==p) {
                change+=events[index].delta;
                ++index;
            }
            coverage+=change;

            pp=p;
            pr=residue;
            hp=true;
        }
    }

    return ans;
}

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int k;
        scanf("%d",&k);

        vector<int>lengths(k);
        int tl=0;
        for(int&len:lengths) {
            scanf("%d",&len);
            tl+=len;
        }

        vector<Event>events;
        events.reserve(static_cast<size_t>(tl)*2);
        int me=0;

        for(int i=0;i<k;++i) {
            u128 pre=0;
            for(int j=0;j<lengths[i];++j) {
                u64 val;
                scanf("%llu",&val);
                const int exponent=__builtin_ctzll(val);
                const u128 r=pre+static_cast<u128>(val);

                if(exponent>0) {
                    events.push_back({pre,exponent,+1});
                    events.push_back({r,exponent,-1});
                    me=max(me,exponent);
                }
                pre=r;
            }
        }

        if(k==1) {
            printf("%d\n",0);
        }
        else {
            printf("%s\n",(td(ca(events,k,me))).c_str());
        }
    }
    return 0;
}
