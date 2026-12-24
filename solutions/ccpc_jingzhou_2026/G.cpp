#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int Q=2e6+10;
char buf[Q];
bool read(string&s) {
    if(scanf("%2000000s",buf)!=1) {
        return false;
    }
    s=buf;
    return true;
}

using int64=ll;

struct Game {
    int64 start=1;
    int64 pre=0;
    int64 l=0;
    int64 r=0;
    int64 middle=0;
    int64 known=0;

    int64 val(int64 rank) const {
        if(rank<pre) {
            return rank+1;
        }
        return start+rank-pre;
    }
};

static void pl(const vector<int64>&values) {
    for(size_t i=0;i<values.size();++i) {
        if(i) {
            printf(" ");
        }
        printf("%lld",values[i]);
    }
    printf("\n");
    fflush(stdout);
}

int main() {

    int64 N;
    int K,B,S;
    if(!((scanf("%lld%d%d%d",&N,&K,&B,&S)==4))) {
        return 0;
    }

    const int64 capacity=(1LL<<(K+1))-1;
    const int64 M=min(N,capacity);

    random_device rs;
    uniform_int_distribution<int64>cs(1,N);

    vector<Game>games(S);
    vector<int64>output(S);

    for(int round=0;round<B;++round) {
        for(int i=0;i<S;++i) {
            Game&g=games[i];
            g.start=cs(rs);
            g.pre=max(0LL,g.start+M-1-N);
            g.l=0;
            g.r=M-1;
            g.middle=0;
            g.known=0;
        }

        for(int step=0;step<K;++step) {
            for(int i=0;i<S;++i) {
                Game&g=games[i];
                if(g.known!=0) {
                    output[i]=g.known;
                }
                else if(g.l<=g.r) {
                    g.middle=g.l+(g.r-g.l)/2;
                    output[i]=g.val(g.middle);
                }
                else {
                    output[i]=g.val(0);
                }
            }

            pl(output);

            string response;
            if(!((read(response)))) {
                return 0;
            }
            if(response.size()!=static_cast<size_t>(S)) {
                return 0;
            }

            for(int i=0;i<S;++i) {
                const char c=response[i];
                if(c!='<' && c!='>' && c!='=') {
                    return 0;
                }

                Game&g=games[i];
                if(g.known!=0 || g.l>g.r) {
                    continue;
                }

                if(c=='=') {
                    g.known=output[i];
                }
                else if(c=='<') {
                    g.r=g.middle-1;
                }
                else {
                    g.l=g.middle+1;
                }
            }
        }

        for(int i=0;i<S;++i) {
            const Game&g=games[i];
            if(g.known!=0) {
                output[i]=g.known;
            }
            else if(g.l<=g.r) {
                output[i]=g.val(g.l);
            }
            else {
                output[i]=g.val(0);
            }
        }

        pl(output);
        // The interactor sends no response to the final guesses.
    }

    return 0;
}
