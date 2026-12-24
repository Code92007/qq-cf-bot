#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

class Solver {
    using U64=uint64_t;
    static constexpr U64 SCALE=1ULL<<20;

    struct Data {
        vector<U64>pre;
        vector<U64>suf;
        ll ways=0;
    };

    map<int,Data>memo;

    static void rs(vector<U64>&values) {
        if(values.size()<=2048) {
            sort(values.begin(),values.end());
            return;
        }

        constexpr int BITS=14;
        constexpr int BUCKETS=1<<BITS;
        constexpr U64 MASK=BUCKETS-1;
        array<int,BUCKETS>count;
        vector<U64>buffer(values.size());

        for(int shift=0;shift<42;shift+=BITS) {
            count.fill(0);
            for(U64 val:values) {
                ++count[(val>>shift)&MASK];
            }

            int sum=0;
            for(int&c:count) {
                int frequency=c;
                c=sum;
                sum+=frequency;
            }

            for(U64 val:values) {
                buffer[count[(val>>shift)&MASK]++]=val;
            }
            values.swap(buffer);
        }
    }

    static ll cc(const Data&l,const Data&r) {
        int a=static_cast<int>(l.pre.size());
        int b=static_cast<int>(r.pre.size());
        vector<U64>keys(a+b);

        for(int i=0;i<a;++i) {
            U64 error=l.suf[i]-U64(i+1)*SCALE;
            keys[i]=error<<1;
        }
        for(int i=0;i<b;++i) {
            U64 error=U64(i+1)*SCALE-r.pre[i];
            keys[a+i]=(error<<1)|1ULL;
        }

        rs(keys);

        ll res=0;
        size_t i=0;
        while(i<keys.size()) {
            U64 error=keys[i]>>1;
            ll cl=0;
            ll cr=0;
            do {
                if(keys[i]&1ULL) {
                    ++cr;
                }
                else {
                    ++cl;
                }
                ++i;
            } while(i<keys.size() && (keys[i]>>1)==error);
            res+=cl*cr;
        }
        return res;
    }

    Data&build(int n) {
        auto found=memo.find(n);
        if(found!=memo.end()) {
            return found->second;
        }

        Data now;
        if(n==1) {
            now.pre={SCALE};
            now.suf={SCALE};
            now.ways=1;
        }
        else {
            int a=(n+1)/2;
            int b=n/2;
            const Data&l=build(a);
            const Data&r=build(b);

            // Temporary sorting buffers are released before allocating arrays.
            now.ways=l.ways+r.ways+cc(l,r);
            now.pre.resize(n);
            now.suf.resize(n);

            U64 offset=U64(a)*SCALE;
            U64 lv=l.pre.back();
            U64 rv=r.pre.back();

            for(int i=0;i<a;++i) {
                now.pre[i]=l.pre[i];
                now.suf[i]=(l.suf[i]+offset+rv)/2;
            }
            for(int i=0;i<b;++i) {
                now.pre[a+i]=(lv+offset+r.pre[i])/2;
                now.suf[a+i]=offset+r.suf[i];
            }
        }

        return memo.emplace(n,move(now)).first->second;
    }

  public:
    ll solve(int n) {
        if(n==1) {
            return 1;
        }
        const Data&l=build((n+1)/2);
        const Data&r=build(n/2);
        return l.ways+r.ways+cc(l,r);
    }
};

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        Solver solver;
        printf("%lld\n",solver.solve(n));
    }
    return 0;
}
