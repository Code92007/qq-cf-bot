#include<bits/stdc++.h>
using namespace std;
int main() {

    int T;
    scanf("%d",&T);
    while(T--) {
        int n;
        scanf("%d",&n);
        int limit=n*n;
        vector<vector<int>>A(n,vector<int>(n)),B=A;
        vector<bool>free(limit+1,true);
        free[0]=false;
        for(int j=0;j<n;++j) {
            scanf("%d",&(A[0][j]));
            B[0][j]=A[0][j];
            free[A[0][j]]=false;
        }
        vector<int>delta(2*n-1);
        if(n==4) {
            vector<array<int,3>>chosen;
            int step=0;
            for(int d=1;d<=7 && chosen.empty();++d) {
                vector<array<int,3>>triples;
                for(int v=1;v+2*d<=limit;++v) {
                    if(free[v] && free[v+d] && free[v+2*d]) {
                        triples.push_back({v,v+d,v+2*d});
                    }
                }
                for(int i=0;i<int(triples.size()) && chosen.empty();++i) {
                    for(int j=i+1;j<int(triples.size());++j) {
                        bool disjoint=true;
                        for(int x:triples[i]) {
                            for(int y:triples[j]) {
                                if(x==y) {
                                    disjoint=false;
                                }
                            }
                        }
                        if(disjoint) {
                            chosen={triples[i],triples[j]};
                            step=d;
                            break;
                        }
                    }
                }
            }
            assert(chosen.size()==2);
            delta[4]=step;
            delta[5]=-2*step;
            delta[6]=step;
            vector<pair<int,int>>pos,neg;
            for(int i=1;i<n;++i) {
                for(int j=0;j<n;++j) {
                    if(delta[i+j]==step) {
                        pos.emplace_back(i,j);
                    }
                    else if(delta[i+j]==-2*step) {
                        neg.emplace_back(i,j);
                    }
                }
            }
            int p=0,q=0;
            for(auto triple:chosen) {
                for(int t=0;t<2;++t) {
                    auto [i,j]=pos[p++];
                    A[i][j]=triple[t];
                    B[i][j]=triple[t+1];
                }
                auto [i,j]=neg[q++];
                A[i][j]=triple[2];
                B[i][j]=triple[0];
                for(int v:triple) {
                    free[v]=false;
                }
            }
        }
        else {
            if(n==6) {
                array<int,5>pattern={1,-2,2,-2,1};
                for(int t=0;t<5;++t) {
                    delta[n+t]=pattern[t];
                }
            }
            else {
                int remain=n-1,at=n;
                int fours=remain%3==1?1:remain%3==2?2:0;
                for(int block=0;block<fours;++block) {
                    for(int v:{1,-1,-1,1}) {
                        delta[at++]=v;
                    }
                    remain-=4;
                }
                while(remain) {
                    for(int v:{1,-2,1}) {
                        delta[at++]=v;
                    }
                    remain-=3;
                }
            }
            vector<pair<int,int>>positive1,negative1,positive2,negative2;
            for(int i=1;i<n;++i) {
                for(int j=0;j<n;++j) {
                    int d=delta[i+j];
                    if(d==1) {
                        positive1.emplace_back(i,j);
                    }
                    if(d==-1) {
                        negative1.emplace_back(i,j);
                    }
                    if(d==2) {
                        positive2.emplace_back(i,j);
                    }
                    if(d==-2) {
                        negative2.emplace_back(i,j);
                    }
                }
            }
            auto assign=[&](pair<int,int>cell,int a,int b) {
                auto [i,j]=cell;
                A[i][j]=a;
                B[i][j]=b;
            };
            int p1=0,m1=0,p2=0,m2=0;
            int triples=n==6?3:int(negative2.size());
            for(int v=1,used=0;used<triples;++v) {
                if(v+2>limit) {
                    assert(false);
                    return 0;
                }
                if(free[v] && free[v+1] && free[v+2]) {
                    assign(positive1[p1++],v,v+1);
                    assign(positive1[p1++],v+1,v+2);
                    assign(negative2[m2++],v+2,v);
                    free[v]=free[v+1]=free[v+2]=false;
                    ++used;
                    v+=2;
                }
            }
            if(n==6) {
                for(int parity=1;parity<=2 && p2<int(positive2.size());
                    ++parity) {
                    for(int v=parity;
                        v+2<=limit && p2<int(positive2.size());v+=2) {
                        if(free[v] && free[v+2]) {
                            assign(positive2[p2++],v,v+2);
                            assign(negative2[m2++],v+2,v);
                            free[v]=free[v+2]=false;
                            v+=2;
                        }
                    }
                }
            }
            else {
                for(int v=1;p1<int(positive1.size());++v) {
                    if(v+1>limit) {
                        assert(false);
                        return 0;
                    }
                    if(free[v] && free[v+1]) {
                        assign(positive1[p1++],v,v+1);
                        assign(negative1[m1++],v+1,v);
                        free[v]=free[v+1]=false;
                        ++v;
                    }
                }
            }
            assert(p1==int(positive1.size()) && m1==int(negative1.size()));
            assert(p2==int(positive2.size()) && m2==int(negative2.size()));
        }
        int next=1;
        for(int i=1;i<n;++i) {
            for(int j=0;j<n;++j) {
                if(A[i][j]==0) {
                    while(!free[next]) {
                        ++next;
                    }
                    A[i][j]=B[i][j]=next;
                    free[next]=false;
                }
            }
        }
        for(const auto&matrix:{A,B}) {
            for(const auto&row:matrix) {
                for(int j=0;j<n;++j) {
                    printf("%d%c",row[j],(j+1==n?'\n':' '));
                }
            }
        }
    }
}
