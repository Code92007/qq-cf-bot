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

using int64=ll;

int64 calculate(const string&s,int64 y) {
    const int n=static_cast<int>(s.size());
    const int m=static_cast<int>(count(s.begin(),s.end(),'E'));
    if(y==0) {
        return 0;
    }

    if(m<=1) {
        const int64 first=3LL*(n-1);
        if(y<=first) {
            return 0;
        }
        const int64 z=y-first;
        const int64 per=3LL*n;
        return 3LL*(z/per)+min(3LL,z%per);
    }

    // Players are 0..n-1; n is the linked-list sentinel.
    const int sentinel=n;
    vector<int>nxt(n+1),prv(n+1);
    for(int i=0;i<n;++i) {
        prv[i]=(i==0?sentinel:i-1);
        nxt[i]=i+1;
    }
    nxt[sentinel]=0;
    prv[sentinel]=n-1;

    vector<int>ext;
    for(int i=0;i<n;++i) {
        if(s[i]=='E') {
            ext.push_back(i);
        }
    }
    vector<int>ne(n,-1);
    for(int i=0;i<m;++i) {
        ne[ext[i]]=ext[(i+1)%m];
    }

    auto en=[&](int x) {
        nxt[prv[x]]=nxt[x];
        prv[nxt[x]]=prv[x];
    };
    auto an1=[&](int x) {
        const int last=prv[sentinel];
        nxt[last]=x;
        prv[x]=last;
        nxt[x]=sentinel;
        prv[sentinel]=x;
    };

    int64 now=0;
    int64 gained=0;

    // Execute one game, clipping its contribution at y.
    // Return false exactly when the time horizon has been reached.
    auto play=[&]() -> bool {
        if(now==y) {
            return false;
        }
        const int a=nxt[sentinel];
        int b=-1;
        int64 duration=3;
        if(s[a]=='E') {
            b=ne[a];
            duration=4;
        }

        const int64 used=min(duration,y-now);
        if(a==n-1 || b==n-1) {
            gained+=used;
        }
        now+=used;

        if(used==duration) {
            en(a);
            if(b!=-1) {
                en(b);
            }
            an1(a);
            if(b!=-1) {
                an1(b);
            }
        }
        return now<y;
    };

    // Reach a boundary at which an E player is at the front.
    while(s[nxt[sentinel]]=='I') {
        if(!play()) {
            return gained;
        }
    }

    // Warm up with floor(m/2) complete macro-operations.
    for(int i=0;i<m/2;++i) {
        if(!play()) {
            return gained;
        }
        while(s[nxt[sentinel]]=='I') {
            if(!play()) {
                return gained;
            }
        }
    }

    const int64 k=n-m;
    int64 per,personal;
    if(m%2==0) {
        per=2LL*m+3LL*k;
        personal=(s[n-1]=='E'?4LL:3LL);
    }
    else {
        per=1LL*m*(2LL*(m+1)+3LL*k);
        personal=(s[n-1]=='E'?4LL*(m+1):3LL*m);
    }

    const int64 rep=(y-now)/per;
    now+=rep*per;
    gained+=rep*personal;

    while(now<y) {
        play();
    }
    return gained;
}

int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        int64 y;
        string s;
        scanf("%d%lld",&n,&y),read(s);

        s.back()='E';
        const int64 et=calculate(s,y);
        s.back()='I';
        const int64 it=calculate(s,y);

        if(et>it) {
            printf("E\n");
        }
        else if(et<it) {
            printf("I\n");
        }
        else {
            printf("Same\n");
        }
    }
    return 0;
}
