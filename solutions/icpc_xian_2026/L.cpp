#include<bits/stdc++.h>
using namespace std;

int ask(int x,int y,initializer_list<int>removed) {
    printf("? %d %d %d",x+1,y+1,(int)(removed.size()));
    for(int v:removed) {
        printf(" %d",v+1);
    }
    (printf("\n"),fflush(stdout));

    int ans;
    if(!((scanf("%d",&ans)==1))) {
        exit(0);
    }
    if(ans!=0 && ans!=1) {
        exit(0);
    }
    return ans;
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

        // component[deleted][u]: component ID of u in G-deleted.
        vector<vector<int>>bel(n,vector<int>(n,-1));
        for(int deleted=0;deleted<n;++deleted) {
            vector<int>rep;
            for(int u=0;u<n;++u) {
                if(u==deleted) {
                    continue;
                }

                int id=-1;
                for(int j=0;j<(int)rep.size();++j) {
                    if(ask(u,rep[j],{deleted})==1) {
                        id=j;
                        break;
                    }
                }
                if(id==-1) {
                    id=(int)rep.size();
                    rep.push_back(u);
                }
                bel[deleted][u]=id;
            }
        }

        // same[x][y] is true iff x and y belong to a common block.
        vector<vector<unsigned char>>same(n,vector<unsigned char>(n,1));
        for(int x=0;x<n;++x) {
            for(int y=x+1;y<n;++y) {
                bool ok=true;
                for(int deleted=0;deleted<n;++deleted) {
                    if(deleted==x || deleted==y) {
                        continue;
                    }
                    if(bel[deleted][x]!=bel[deleted][y]) {
                        ok=false;
                        break;
                    }
                }
                same[x][y]=same[y][x]=ok;
            }
        }

        vector<vector<unsigned char>>covered(n,vector<unsigned char>(n,0));
        vector<vector<int>>blocks;
        for(int x=0;x<n;++x) {
            for(int y=x+1;y<n;++y) {
                if(!same[x][y] || covered[x][y]) {
                    continue;
                }

                vector<int>block;
                for(int z=0;z<n;++z) {
                    if(z==x || z==y || (same[x][z] && same[y][z])) {
                        block.push_back(z);
                    }
                }
                for(int i=0;i<(int)block.size();++i) {
                    for(int j=i+1;j<(int)block.size();++j) {
                        int u=block[i],v=block[j];
                        covered[u][v]=covered[v][u]=1;
                    }
                }
                blocks.push_back(move(block));
            }
        }

        vector<pair<int,int>>edges;
        auto ae=[&](int u,int v) {
            if(u>v) {
                swap(u,v);
            }
            edges.emplace_back(u,v);
        };

        for(const vector<int>&block:blocks) {
            int k=(int)block.size();
            if(k==2) {
                ae(block[0],block[1]);
                continue;
            }

            const int anchor=block[0];
            const int reference=block[1];
            int endpoint=block[2];

            // Find an endpoint of the path obtained by deleting anchor.
            for(int i=3;i<k;++i) {
                int x=block[i];
                if(ask(reference,x,{anchor,endpoint})==0) {
                    endpoint=x;
                }
            }

            vector<int>order;
            for(int v:block) {
                if(v!=anchor && v!=endpoint) {
                    order.push_back(v);
                }
            }
            vector<int>temporary(order.size());

            // Sort by distance from endpoint along the remaining path.
            auto ms=[&](auto && self,int l,int r) -> void {
                if(r-l<=1) {
                    return;
                }
                int middle=(l+r)/2;
                self(self,l,middle);
                self(self,middle,r);

                int i=l,j=middle,pos=l;
                while(i<middle && j<r) {
                    if(ask(endpoint,order[i],{anchor,order[j]})==1) {
                        temporary[pos++]=order[i++];
                    }
                    else {
                        temporary[pos++]=order[j++];
                    }
                }
                while(i<middle) {
                    temporary[pos++]=order[i++];
                }
                while(j<r) {
                    temporary[pos++]=order[j++];
                }
                for(int t=l;t<r;++t) {
                    order[t]=temporary[t];
                }
            };
            ms(ms,0,(int)order.size());

            ae(anchor,endpoint);
            int pre=endpoint;
            for(int v:order) {
                ae(pre,v);
                pre=v;
            }
            ae(pre,anchor);
        }

        sort(edges.begin(),edges.end());
        printf("! %d\n",(int)(edges.size()));
        for(auto [u,v]:edges) {
            printf("%d %d\n",u+1,v+1);
        }
        fflush(stdout);
        // No acknowledgement is read after the final report.
    }
    return 0;
}
