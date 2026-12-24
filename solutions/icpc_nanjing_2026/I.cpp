#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e6+10;
char buf[N];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

const int mod=998244353,LIMIT=1000000;
ll power(ll a,int b) {
    ll r=1;
    for(;b;b>>=1,a=a*a%mod) {
        if(b&1) {
            r=r*a%mod;
        }
    }
    return r;
}
template<class S>int period(const S&s) {
    int n=s.size();
    vector<int>pi(n);
    for(int i=1;i<n;++i) {
        int j=pi[i-1];
        while(j && s[i]!=s[j]) {
            j=pi[j-1];
        }
        if(s[i]==s[j]) {
            ++j;
        }
        pi[i]=j;
    }
    int d=n-pi[n-1];
    return n%d==0?d:n;
}
int booth(const string&s) {
    int n=s.size(),i=0,j=1,k=0;
    while(i<n && j<n && k<n) {
        char a=s[(i+k)%n],b=s[(j+k)%n];
        if(a==b) {
            ++k;
            continue;
        }
        if(a>b) {
            i+=k+1;
            if(i==j) {
                ++i;
            }
        }
        else {
            j+=k+1;
            if(i==j) {
                ++j;
            }
        }
        k=0;
    }
    return min(i,j);
}
struct Group {
    vector<int>cnt;
    int p=1;
};
int main() {

    vector<int>spf(LIMIT+1);
    for(int i=2;i<=LIMIT;++i) {
        if(!spf[i]) {
            spf[i]=i;
            if(ll(i)*i<=LIMIT) {
                for(int j=i*i;j<=LIMIT;j+=i) {
                    if(!spf[j]) {
                        spf[j]=i;
                    }
                }
            }
        }
    }
    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        unordered_map<string,int>id;
        vector<Group>groups;
        unordered_map<int,array<int,21>>freq;
        unordered_map<int,int>mx;
        ll ans=1;
        auto change=[&](int val,int delta) {
            while(val>1) {
                int q=spf[val],e=0;
                while(val%q==0) {
                    val/=q;
                    ++e;
                }
                auto&f=freq[q];
                int old=mx[q];
                f[e]+=delta;
                int now=old;
                if(delta>0) {
                    now=max(now,e);
                }
                else {
                    while(now && !f[now]) {
                        --now;
                    }
                }
                if(now>old) {
                    ans=ans*power(q,now-old)%mod;
                }
                if(now<old) {
                    ans=ans*power(power(q,old-now),mod-2)%mod;
                }
                mx[q]=now;
            }
        };
        for(int z=0;z<n;++z) {
            string s;
            read(s);
            int d=period(s),t=booth(s);
            string key=s.substr(t)+s.substr(0,t);
            auto it=id.find(key);
            int idx;
            if(it==id.end()) {
                idx=groups.size();
                id.emplace(move(key),idx);
                groups.push_back({vector<int>(d),1});
            }
            else {
                idx=it->second;
            }
            auto&group=groups[idx];
            change(group.p,-1);
            ++group.cnt[(d-t%d)%d];
            group.p=period(group.cnt);
            change(group.p,1);
            if(z) {
                printf(" ");
            }
            printf("%lld",ans);
        }
        printf("\n");
    }
}
