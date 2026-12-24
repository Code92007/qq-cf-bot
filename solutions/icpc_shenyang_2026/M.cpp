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

static uint64_t mix64(uint64_t x) {
    x+=0x9e3779b97f4a7c15ULL;
    x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;
    x=(x^(x>>27))*0x94d049bb133111ebULL;
    return x^(x>>31);
}

struct Level {
    static constexpr int BITS=19;
    static constexpr uint64_t km=(1ULL<<(2*BITS))-1;

    int len1;
    uint64_t salt;
    uint32_t S;
    uint32_t used;

    // The entry for a block ending at i is indexed by i - length.
    vector<uint32_t>ids;
    vector<uint32_t>pre;
    vector<uint32_t>table;

    // Low 38 bits: the pair of half-block IDs.
    // Higher bits: the most recent active ending position.
    vector<uint64_t>node;

    Level(int bl,int n,uint64_t rs):len1(bl),salt(rs),S(0),used(0) {
        int pos=n-len1+1;
        ids.assign(pos,0);
        pre.assign(pos,0);

        int mn=pos;
        if(len1==2) {
            mn=min(mn,26*26);
        }
        node.assign(mn+1,0);

        uint32_t capacity=1;
        while(uint64_t(capacity)*7<uint64_t(mn)*10) {
            capacity<<=1;
        }
        table.assign(capacity,0);
        S=capacity-1;
    }

    uint32_t gi(int ep) const {
        return ids[ep-len1];
    }

    uint32_t last(uint32_t id) const {
        return uint32_t(node[id]>>(2*BITS));
    }

    void sl(uint32_t id,uint32_t p1) {
        node[id]=(node[id]&km)|(uint64_t(p1)<<(2*BITS));
    }

    uint32_t intern(uint32_t l,uint32_t r) {
        uint64_t key=uint64_t(l)|(uint64_t(r)<<BITS);
        uint32_t slot=uint32_t(mix64(key+salt))&S;

        while(table[slot]!=0) {
            uint32_t id=table[slot];
            if((node[id]&km)==key) {
                return id;
            }
            slot=(slot+1)&S;
        }

        uint32_t id=++used;
        node[id]=key;
        table[slot]=id;
        return id;
    }
};

static void solve(uint64_t seed) {
    string ope;
    read(ope);
    int n=int(ope.size());

    vector<Level>levels;
    levels.reserve(18);
    for(int len1=2;2*(len1+1)<=n;len1<<=1) {
        levels.emplace_back(len1,n,mix64(seed+uint64_t(len1)));
    }

    // All positions of the current string are one-based.
    vector<uint32_t>s(n+1,0);
    vector<uint32_t>pc(n+1,0);
    array<uint32_t,27>lc{};
    int len=0;

    for(char operation:ope) {
        if(operation=='-') {
            if(len==0) {
                continue;
            }

            for(Level&level:levels) {
                if(level.len1>len) {
                    break;
                }
                int index=len-level.len1;
                level.sl(level.ids[index],level.pre[index]);
            }
            lc[s[len]]=pc[len];
            --len;
            continue;
        }

        uint32_t c=uint32_t(operation-'a'+1);
        int m=len+1;
        bool forbidden=(len>0 && s[len]==c);

        // A scale L covers half-lengths L < p <= 2L.
        for(int k=0,len1=1;!forbidden && 2*(len1+1)<=m;
            ++k,len1<<=1) {

            uint32_t op;
            if(k==0) {
                op=pc[len];
            }
            else {
                op=levels[k-1].pre[len-len1];
            }
            if(op==0) {
                continue;
            }

            int p=len-int(op);
            if(p<=len1 || p>2*len1 || 2*p>m) {
                continue;
            }
            if(s[m-p]!=c) {
                continue;
            }

            int fe=m-2*p+len1;
            int se=m-p+len1;
            uint32_t fi,si;

            if(k==0) {
                fi=s[fe];
                si=s[se];
            }
            else {
                const Level&level=levels[k-1];
                fi=level.gi(fe);
                si=level.gi(se);
            }

            if(fi==si) {
                forbidden=true;
            }
        }

        if(forbidden) {
            continue;
        }

        // The append is accepted. Only now modify the maintained data.
        s[m]=c;
        pc[m]=lc[c];
        lc[c]=uint32_t(m);

        for(int k=0;k<int(levels.size());++k) {
            Level&level=levels[k];
            if(level.len1>m) {
                break;
            }

            uint32_t l,r;
            if(k==0) {
                l=s[m-1];
                r=s[m];
            }
            else {
                const Level&smaller=levels[k-1];
                int half=level.len1/2;
                l=smaller.gi(m-half);
                r=smaller.gi(m);
            }

            uint32_t id=level.intern(l,r);
            int index=m-level.len1;
            level.ids[index]=id;
            level.pre[index]=level.last(id);
            level.sl(id,uint32_t(m));
        }
        len=m;
    }

    if(len==0) {
        printf("-\n");
    }
    else {
        string ans;
        ans.reserve(len);
        for(int i=1;i<=len;++i) {
            ans.push_back(char('a'+s[i]-1));
        }
        printf("%s\n",(ans).c_str());
    }
}

int main() {

    int T;
    scanf("%d",&T);
    uint64_t seed=
        uint64_t(chrono::steady_clock::now().time_since_epoch().count());

    while(T--) {
        seed=mix64(seed);
        solve(seed);
    }
    return 0;
}
