#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int ri() {
    int x;
    if(!((scanf("%d",&x)==1)) || x==-1) {
        exit(0);
    }
    return x;
}

void pm(const vector<int>&move) {
    for(int i=0;i<(int)move.size();++i) {
        if(i) {
            printf(" ");
        }
        printf("%d",move[i]);
    }
    (printf("\n"),fflush(stdout));
}

int main() {

    int T=ri();
    while(T--) {
        int n=ri();
        int k=ri();
        vector<ll>a(n);
        for(auto&x:a) {
            x=ri();
        }

        int t=(n-1)/(2*(k-1));
        ll g=0;
        for(ll x:a) {
            g=std::gcd(g,llabs(x-a[0]));
        }

        int cp=0;
        int cd=0;

        if(g!=0) {
            auto consider=[&](int p,int e) {
                ll x=g;
                int d=0;
                while(x%p==0) {
                    x/=p;
                    ++d;
                }
                if(cp==0 && 1LL*d<1LL*(t+1)*e) {
                    cp=p;
                    cd=d;
                }
            };

            int rem=k;
            for(int p=2;1LL*p*p<=rem;++p) {
                if(rem%p!=0) {
                    continue;
                }
                int e=0;
                while(rem%p==0) {
                    rem/=p;
                    ++e;
                }
                consider(p,e);
            }
            if(rem>1) {
                consider(rem,1);
            }
        }

        if(cp==0) {
            (printf("Bob\n"),fflush(stdout));

            vector<int>move(k);
            iota(move.begin(),move.end(),1);

            for(int round=0;round<t;++round) {
                for(int i=0;i<k;++i) {
                    ri();
                }
                pm(move);
            }
        }
        else {
            ll scale=1;
            for(int i=0;i<cd;++i) {
                scale*=cp;
            }

            vector<int>residue(n);
            int sum=0;
            for(int i=0;i<n;++i) {
                ll r=((a[i]-a[0])/scale)%cp;
                if(r<0) {
                    r+=cp;
                }
                residue[i]=(int)r;
                if(i<k) {
                    sum=(sum+residue[i])%cp;
                }
            }

            int removed=-1;
            int added=-1;
            if(sum==0) {
                for(int j=k;j<n;++j) {
                    if(residue[j]!=0) {
                        removed=0;
                        added=j;
                        break;
                    }
                }
                if(added==-1) {
                    for(int i=0;i<k;++i) {
                        if(residue[i]!=0) {
                            removed=i;
                            added=k;
                            break;
                        }
                    }
                }
            }

            vector<int>move;
            move.reserve(k);
            for(int i=0;i<k;++i) {
                if(i!=removed) {
                    move.push_back(i+1);
                }
            }
            if(added!=-1) {
                move.push_back(added+1);
            }

            (printf("Alice\n"),fflush(stdout));

            int m=n;
            int special=-1;
            for(int round=0;round<t;++round) {
                if(round>0) {
                    for(int i=0;i<k-1;++i) {
                        move[i]=i+1;
                    }
                    move[k-1]=special;
                }

                pm(move);
                m-=k-1;

                // The marked element is now the last element, at index m.
                bool us=false;
                for(int i=0;i<k;++i) {
                    int index=ri();
                    if(index==m) {
                        us=true;
                    }
                }
                m-=k-1;

                special=us?m:m-1;
            }
        }

        int verdict=ri();
        if(verdict!=1) {
            return 0;
        }
    }

    return 0;
}
