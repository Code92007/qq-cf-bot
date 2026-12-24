#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

using int64=ll;
using i128=__int128_t;

struct Point {
    int64 x,y;
};

static int64 cross(const Point&a,const Point&b) {
    return static_cast<int64>((i128)a.x*b.y-(i128)a.y*b.x);
}

struct Token {
    int64 a,b,c;

    bool operator==(const Token&other) const noexcept {
        return a==other.a && b==other.b && c==other.c;
    }

    bool operator<(const Token&other) const noexcept {
        if(a!=other.a) {
            return a<other.a;
        }
        if(b!=other.b) {
            return b<other.b;
        }
        return c<other.c;
    }
};

using Word=vector<Token>;

struct WordLess {
    bool operator()(const Word&a,const Word&b) const {
        if(a.size()!=b.size()) {
            return a.size()<b.size();
        }
        return lexicographical_compare(a.begin(),a.end(),b.begin(),b.end());
    }
};

static int64 abs64(int64 x) {
    return x<0?-x:x;
}

static vector<Point>rp() {
    int s;
    scanf("%d",&s);
    vector<Point>p(s);
    for(auto&pt:p) {
        scanf("%lld",&pt.x);
        scanf("%lld",&pt.y);
    }
    return p;
}

static Word encode(const vector<Point>&p) {
    int s=static_cast<int>(p.size());
    vector<Point>edge(s);
    for(int i=0;i<s;++i) {
        int j=(i+1==s?0:i+1);
        edge[i]={p[j].x-p[i].x,p[j].y-p[i].y};
    }

    Word w(s);
    for(int i=0;i<s;++i) {
        const Point&u=edge[i];
        const Point&v=edge[(i+1)%s];
        const Point&z=edge[(i+2)%s];
        int64 a=-cross(v,z);
        int64 b=cross(u,z);
        int64 c=cross(u,v);
        if(c<0) {
            a=-a;
            b=-b;
            c=-c;
        }
        int64 g=std::gcd(std::gcd(abs64(a),abs64(b)),c);
        w[i]={a/g,b/g,c/g};
    }
    return w;
}

static int mr(const Word&w) {
    int s=static_cast<int>(w.size());
    int i=0,j=1,k=0;
    while(i<s && j<s && k<s) {
        const Token&a=w[(i+k)%s];
        const Token&b=w[(j+k)%s];
        if(a==b) {
            ++k;
            continue;
        }
        if(b<a) {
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

static void can(Word&w) {
    int start=mr(w);
    rotate(w.begin(),w.begin()+start,w.end());
}

static int64 rc(const Word&w) {
    int s=static_cast<int>(w.size());
    vector<int>pi(s,0);
    for(int i=1;i<s;++i) {
        int j=pi[i-1];
        while(j>0 && !(w[i]==w[j])) {
            j=pi[j-1];
        }
        if(w[i]==w[j]) {
            ++j;
        }
        pi[i]=j;
    }
    int per=s-pi[s-1];
    if(s%per!=0) {
        per=s;
    }
    return s/per;
}

int main() {
        int T;
    if(!(scanf("%d",&T)==1)) {
        return 0;
    }
    string output;
    output.reserve(2000000);

    while(T--) {
        int n,m;
        scanf("%d",&n);
        scanf("%d",&m);
        map<Word,int64,WordLess>table;

        for(int i=0;i<n;++i) {
            vector<Point>p=rp();
            Word w=encode(p);
            can(w);
            int64 ways=rc(w);
            auto res=table.try_emplace(std::move(w),ways);
            if(!res.second) {
                res.first->second+=ways;
            }
        }

        for(int i=0;i<m;++i) {
            vector<Point>p=rp();
            Word w=encode(p);
            can(w);
            int64 ans=0;
            auto it=table.find(w);
            if(it!=table.end()) {
                ans+=it->second;
            }

            reverse(p.begin(),p.end());
            w=encode(p);
            can(w);
            it=table.find(w);
            if(it!=table.end()) {
                ans+=it->second;
            }

            output+=to_string(ans);
            output.push_back('\n');
        }
    }

    fwrite(output.data(),1,output.size(),stdout);
    return 0;
}
