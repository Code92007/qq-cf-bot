#include<bits/stdc++.h>
using namespace std;

int ask(int i,int j) {
    (printf("? %d %d\n",i,j),fflush(stdout));
    int response;
    if(!((scanf("%d",&response)==1))) {
        exit(0);
    }
    if(response!=0 && response!=1) {
        exit(0);
    }
    return response;
}

void ans(const vector<int>&order) {
    printf("%c",'!');
    for(int index:order) {
        printf(" %d",index);
    }
    (printf("\n"),fflush(stdout));
}

int main() {

    int T;
    if(!((scanf("%d",&T)==1))) {
        return 0;
    }

    while(T--) {
        int n;
        if(!((scanf("%d",&n)==1))) {
            return 0;
        }

        vector<int>pre;
        pre.reserve(n);
        pre.push_back(1);

        int fd=n+1;
        for(int x=2;x<=n;++x) {
            if(ask(pre.back(),x)==0) {
                pre.push_back(x);
            }
            else {
                fd=x;
                break;
            }
        }

        if(fd==n+1) {
            ans(pre);
            continue;
        }

        int x=fd;
        int m=static_cast<int>(pre.size());

        // prefix[m - 1] > x is already known.
        int cut=m-1;
        while(cut>0) {
            if(ask(pre[cut-1],x)==0) {
                break;
            }
            --cut;
        }

        deque<int>lo,hi;
        for(int i=0;i<cut;++i) {
            lo.push_back(pre[i]);
        }
        lo.push_back(x);
        for(int i=cut;i<m;++i) {
            hi.push_back(pre[i]);
        }

        for(int id=fd+1;id<=n;++id) {
            if(ask(hi.front(),id)==1) {
                // id < min(high)
                if(ask(lo.back(),id)==1) {
                    // id < max(low) < min(high), so a[id] = 0.
                    lo.push_front(id);
                }
                else {
                    lo.push_back(id);
                }
            }
            else {
                // min(high) <= id
                if(hi.size()==1) {
                    // The maximum is also the minimum; no second query needed.
                    hi.push_back(id);
                }
                else if(ask(hi.back(),id)==0) {
                    hi.push_back(id);
                }
                else {
                    // max(low) < min(high) <= id < max(high).
                    // Both id and the previous minimum of high have value 1.
                    hi.push_front(id);
                }
            }
        }

        vector<int>order;
        order.reserve(n);
        for(int index:lo) {
            order.push_back(index);
        }
        for(int index:hi) {
            order.push_back(index);
        }
        ans(order);
    }

    return 0;
}
