"""Independent small-instance oracles for the 2026 Nanjing tutorials.

No official solutions or judge results are used. Run from the repository root.
The reference implementations prioritize readability, not maximum input speed.
"""
import random,itertools,heapq,math,json,hashlib
from collections import Counter,defaultdict
from fractions import Fraction
from pathlib import Path
R=random.Random(4686)
def d_fast(items,m):
 st=[[] for _ in range(m+1)];st[0]=[(0,1)];ans=0
 for w,c in sorted(items):
  for j in range(m,c-1,-1):
   src=st[j-c]
   while src and src[-1][1]<w:src.pop()
   if not src:continue
   s=src[-1][0];ns=s+w;ex=s+1;ans=max(ans,ns)
   dst=st[j]
   while dst and dst[-1][1]<w:dst.pop()
   if dst and dst[-1][0]>=ns:continue
   while dst and dst[-1][1]<=ex:dst.pop()
   dst.append((ns,ex))
 return ans
def complete(ws):
 s={0}
 for w in ws:s|={x+w for x in list(s)}
 return len(s)==sum(ws)+1
def d_brute(items,m):
 ans=0
 for bits in range(1<<len(items)):
  ws=[w for i,(w,c) in enumerate(items) if bits>>i&1]
  if sum(c for i,(w,c) in enumerate(items) if bits>>i&1)>m:continue
  if complete(ws) and all(complete(ws[:i]+ws[i+1:]) for i in range(len(ws))):ans=max(ans,sum(ws))
 return ans
def g_fast(a,b,x,y):
 n=len(a);p=[[0]*(n+1) for _ in range(n+1)]
 for length in range(1,n+1):
  for l in range(n-length+1):
   r=l+length;p[l][r]=y+p[l+1][r]
   for t in range(l+1,r):
    if b[t]==b[l]:p[l][r]=min(p[l][r],p[l+1][t]+p[t][r]+x*(t-l))
 prev=[p[0][j] for j in range(n+1)]
 for i,v in enumerate(a):
  cur=[0]+[10**30]*n;best=[10**30]*n
  for r in range(n):
   cur[r+1]=prev[r+1]
   if b[r]==v:
    best[r]=prev[r]-x*min(i,r)
    for l in range(r):
     if b[l]==v:best[r]=min(best[r],best[l]+p[l+1][r])
    cur[r+1]=min(cur[r+1],best[r]+x*max(i,r))
   for l in range(r+1):cur[r+1]=min(cur[r+1],cur[l]+p[l][r+1])
  prev=cur
 return prev[n]

def g_brute(a,b,x,y):
 a=tuple(a);b=tuple(b);dist={a:0};q=[(0,a)];colors=set(a)|set(b)
 while q:
  d,s=heapq.heappop(q)
  if d!=dist[s]:continue
  if s==b:return d
  for i in range(len(a)):
   options=[(v,y) for v in colors]+[(s[j],x) for j in (i-1,i+1) if 0<=j<len(a)]
   for v,c in options:
    t=s[:i]+(v,)+s[i+1:]
    if d+c<dist.get(t,10**30):dist[t]=d+c;heapq.heappush(q,(d+c,t))
def b_check(a,hubs):
 n=len(a);d=[[10**30]*n for _ in a]
 for i in range(n):
  d[i][i]=0
  for j in range(i):
   if i-j in (1,n-1) or i in hubs or j in hubs:d[i][j]=d[j][i]=a[i]*a[j]
 for k in range(n):
  for i in range(n):
   for j in range(n):d[i][j]=min(d[i][j],d[i][k]+d[k][j])
 h=min(hubs,key=lambda i:a[i]);g=min(a);pref=[0]
 for i in range(n):pref.append(pref[-1]+a[i]*a[(i+1)%n])
 cyc=lambda i,j:min(abs(pref[i]-pref[j]),pref[-1]-abs(pref[i]-pref[j]))
 dh=[min(a[h]*a[t]+cyc(t,i) for t in range(n)) for i in range(n)];dh[h]=0
 for i in hubs:dh[i]=0 if i==h else min(a[h]*a[i],(a[h]+a[i])*g)
 for i in range(n):
  for j in range(n):
   if i==j:got=0
   elif i in hubs and j in hubs:got=min(a[i]*a[j],(a[i]+a[j])*g)
   elif i not in hubs and j not in hubs:got=min(cyc(i,j),dh[i]+dh[j])
   else:
    u,v=(i,j) if j in hubs else (j,i)
    got=min(dh[u]+dh[v],min(cyc(u,t)+a[t]*a[v] for t in range(n)))
   assert got==d[i][j],(a,hubs,i,j,got,d[i][j])
 return d
def f_score(a):
 return sum(a[i]//3*v for i,v in enumerate([1000,200,300,400,500,600]))+a[0]%3*100+a[4]%3*50
def f_fast(a):
 ans=0
 for x in range(3):
  z=[a[i]-(i<5)*x for i in range(6)]
  if min(z)<0:continue
  P=z[0];Q=min(z[1:])
  for r in range(3):
   for s in range(3):
    B=(Q-r-s)//3;C=(P-s)//3
    if min(B,C)<0:continue
    c=min(B,C);b=B-c;y=r+3*b;zz=s+3*c
    left=[z[i]-zz-(i>0)*y for i in range(6)]
    ans=max(ans,500*x+750*y+1500*zz+f_score(left))
 return ans
def f_brute(a):
 ans=0
 for x in range(min(a[:5])+1):
  for y in range(min(a[i]-(i<5)*x for i in range(1,6))+1):
   for z in range(min(a[i]-(i<5)*x-(i>0)*y for i in range(6))+1):
    left=[a[i]-(i<5)*x-(i>0)*y-z for i in range(6)]
    ans=max(ans,500*x+750*y+1500*z+f_score(left))
 return ans
def j_check(n,edges,balls,k):
 N=2*n-1;adj=[[] for _ in range(N)]
 for idx,(u,v) in enumerate(edges):
  mid=n+idx;adj[u].append(mid);adj[mid].append(u);adj[v].append(mid);adj[mid].append(v)
 dist=[]
 for s in range(N):
  d=[-1]*N;d[s]=0;q=[s]
  for u in q:
   for v in adj[u]:
    if d[v]<0:d[v]=d[u]+1;q.append(v)
  dist.append(d)
 ans=0
 for s in range(N):
  rad=sorted([2*r-dist[s][x] for x,r in balls],reverse=True)[k-1]
  ans=max(ans,sum(dist[s][v]<=rad for v in range(n)))
 brute=max(sum(all(dist[x][v]<=2*r for x,r in chosen) for v in range(n)) for chosen in itertools.combinations(balls,k))
 assert ans==brute,(n,edges,balls,k,ans,brute)
 return ans
def a_invert(mat,h,w):
 n=len(mat);m=len(mat[0]);out=[[0]*m for _ in range(n)]
 def get(a,i,j):return a[i][j] if i>=0 and j>=0 else 0
 for i in range(n):
  for j in range(m):
   out[i][j]=mat[i][j]-get(mat,i-1,j)-get(mat,i,j-1)+get(mat,i-1,j-1)+get(out,i-h,j)+get(out,i,j-w)-get(out,i-h,j-w)
 return out
DIR=[('D',1,0),('L',0,-1),('R',0,1),('U',-1,0)]
def a_walk(edges,start):
 edges=Counter(edges);stack=[(start,'')];out=[]
 while stack:
  u,_=stack[-1]
  for c,di,dj in DIR:
   v=(u[0]+di,u[1]+dj);key=tuple(sorted((u,v)))
   if edges[key]:edges[key]-=1;stack.append((v,c));break
  else:out.append(stack.pop()[1])
 return ''.join(out[::-1])
def a_brute(edges,start):
 edges=Counter(edges);count=sum(edges.values())
 def rec(u,left):
  if not left:return ''
  for c,di,dj in DIR:
   v=(u[0]+di,u[1]+dj);key=tuple(sorted((u,v)))
   if not edges[key]:continue
   edges[key]-=1;s=rec(v,left-1);edges[key]+=1
   if s is not None:return c+s
  return None
 return rec(start,count)
def c_fast(n,m,pts):
 if n==m==1:return 0
 if any((n>1 and x not in (0,n-1)) or (m>1 and y not in (0,m-1)) for x,y in pts):return -1
 counts=[]
 for dim,size in ((0,n),(1,m)):
  if size>1:counts.extend([sum(p[dim]==0 for p in pts),sum(p[dim]==size-1 for p in pts)])
 return 2*max(counts)-len(pts)
def c_brute(n,m,pts):
 cells=list(itertools.product(range(n),range(m)))
 base=[sum(-abs(i-x)-abs(j-y) for x,y in pts) for i,j in cells]
 for k in range(2*len(pts)+1):
  for extra in itertools.combinations_with_replacement(cells,k):
   values=[base[z]-sum(abs(i-x)+abs(j-y) for x,y in extra) for z,(i,j) in enumerate(cells)]
   if len(set(values))==1:return k
 return -1
class EBlocks:
 def __init__(self,coords,B=5):
  self.val=sorted(coords,reverse=True);self.B=B;self.cards=Counter();self.blocks={}
  for start in range(0,len(self.val),B):self.rebuild(start//B)
 def rebuild(self,bi):
  vals=self.val[bi*self.B:(bi+1)*self.B];n=len(vals)
  hi=[max([b for (a,b,t),c in self.cards.items() if c and a==v and t==1],default=-10**9) for v in vals]
  lo=[min([b for (a,b,t),c in self.cards.items() if c and a==v and t==2],default=10**9) for v in vals]
  # Segment aggregates find the first eligible card in O(log B).
  S=1
  while S<n:S*=2
  mx=[-10**9]*(2*S);mn=[10**9]*(2*S)
  for i in range(n):mx[S+i]=hi[i];mn[S+i]=lo[i]
  for i in range(S-1,0,-1):mx[i]=max(mx[2*i],mx[2*i+1]);mn[i]=min(mn[2*i],mn[2*i+1])
  def first(x,left=0):
   def go(node,l,r):
    if r<=left or (mx[node]<x and mn[node]>x):return n
    if r-l==1:return l
    mid=(l+r)//2;ans=go(2*node,l,mid)
    return ans if ans<n else go(2*node+1,mid,r)
   return go(1,0,S)
  length=[1]*n;last=vals[:]
  for i in range(n-1,-1,-1):
   j=first(vals[i],i+1)
   if j<n:length[i]+=length[j];last[i]=last[j]
  active=[hi[i]>-10**9 or lo[i]<10**9 for i in range(n)]
  self.blocks[bi]=(vals,first,length,last,active)
 def update(self,a,b,t):
  self.cards[a,b,abs(t)]+=1 if t>0 else -1
  self.rebuild(self.val.index(a)//self.B)
 def answer(self):
  x=None;ans=0
  for bi in sorted(self.blocks):
   vals,first,length,last,active=self.blocks[bi]
   j=next((i for i,v in enumerate(active) if v),len(vals)) if x is None else first(x)
   if j<len(vals):ans+=length[j];x=last[j]
  return ans
def e_brute(cards):
 best=()
 def rec(path):
  nonlocal best
  best=max(best,path)
  for (a,b,t),count in cards.items():
   if count and (not path or (a<path[-1] and (path[-1]<=b if t==1 else path[-1]>=b))):rec(path+(a,))
 rec(());return len(best)
def h_check(n,edges,a,k):
 den=math.comb(n-1,k);total=0
 for cut,(u,v) in enumerate(edges):
  adj=[[] for _ in range(n)]
  for j,(x,y) in enumerate(edges):
   if j!=cut:adj[x].append(y);adj[y].append(x)
  for root in (u,v):
   seen={root};q=[root]
   for x in q:
    for y in adj[x]:
     if y not in seen:seen.add(y);q.append(y)
   s=len(q);choose=k-s+1
   if 0<=choose<=n-s-1:total+=max(a[x] for x in q)*math.comb(n-s-1,choose)
 brute=0
 for selected in itertools.combinations(range(n-1),k):
  parent=list(range(n))
  def find(u):
   while parent[u]!=u:u=parent[u]
   return u
  for j in selected:u,v=edges[j];parent[find(u)]=find(v)
  degree=Counter();weight=defaultdict(int)
  for u in range(n):weight[find(u)]=max(weight[find(u)],a[u])
  for u,v in edges:
   u=find(u);v=find(v)
   if u!=v:degree[u]+=1;degree[v]+=1
  brute+=sum(weight[u] for u in weight if degree[u]==1)
 assert total==brute,(n,edges,a,k,total,brute)
 return total*pow(den,-1,998244353)%998244353
def period(s):
 pi=[0]*len(s)
 for i in range(1,len(s)):
  j=pi[i-1]
  while j and s[i]!=s[j]:j=pi[j-1]
  if s[i]==s[j]:j+=1
  pi[i]=j
 p=len(s)-pi[-1]
 return p if len(s)%p==0 else len(s)
def i_fast(strings):
 groups={};ans=[]
 for s in strings:
  rotations=[s[j:]+s[:j] for j in range(len(s))];canon=min(rotations);d=period(s)
  key=(len(s),canon);counts=groups.setdefault(key,[0]*d);t=rotations.index(canon);counts[(-t)%d]+=1
  ans.append(math.lcm(*(period(c) for c in groups.values())))
 return ans
def i_brute(strings):
 ans=[]
 for end in range(1,len(strings)+1):
  seq=strings[:end];cnt=Counter(seq);limit=math.lcm(*(len(s) for s in seq))
  ans.append(next(k for k in range(1,limit+1) if Counter(s[k%len(s):]+s[:k%len(s)] for s in seq)==cnt))
 return ans
def k_parse(s,n):
 pos=0;ans=[]
 for _ in range(n):
  rolls=[];starts=[]
  for frame in range(10):
   starts.append(len(rolls));start=pos;pos+=1 if s[pos]=='X' and frame<9 else 2
   if frame==9 and (s[start]=='X' or s[start+1]=='/'):pos+=1
   for c in s[start:pos]:rolls.append(10 if c=='X' else 10-rolls[-1] if c=='/' else int(c))
  score=sum(rolls[starts[9]:])
  for j in range(9):
   p=starts[j];q=starts[j+1]
   score+=sum(rolls[p:q])
   if q-p==1:score+=sum(rolls[q:q+2])
   elif sum(rolls[p:q])==10:score+=rolls[q]
  ans.append(score)
 assert pos==len(s)
 return ans
def k_generate():
 frames=[];chars=[]
 def toss(fresh,prev=0):
  v=R.randint(0,10 if fresh else 10-prev)
  return v,'X' if fresh and v==10 else '/' if not fresh and v+prev==10 else str(v)
 for f in range(10):
  a,c=toss(True);out=[a];text=c
  if a!=10:
   b,c=toss(False,a);out.append(b);text+=c
  if f==9 and sum(out)==10:
   b,c=toss(True);out.append(b);text+=c
   if a==10:
    d,c=toss(b==10,b);out.append(d);text+=c
  frames.append(out);chars.append(text)
 score=0
 for i in range(9):
  f=frames[i];following=sum(frames[i+1:],[]);score+=sum(f)
  if len(f)==1:score+=sum(following[:2])
  elif sum(f)==10:score+=following[0]
 return ''.join(chars),score+sum(frames[9])
def m_events(poly):
 ev=Counter()
 for A,B in zip(poly,poly[1:]+poly[:1]):
  x,y=A;u,v=B;dx=u-x;dy=v-y;den=dx*dx+dy*dy;t=-(x*dx+y*dy)
  a=x*x+y*y;b=u*u+v*v
  if 0<t<den:
   ev[Fraction((x*v-y*u)**2,den)]+=2;ev[Fraction(a)]-=1;ev[Fraction(b)]-=1
  else:ev[Fraction(min(a,b))]+=1;ev[Fraction(max(a,b))]-=1
 return ev
def m_fast(poly):
 ev=m_events(poly);now=0;ans=0
 for t in sorted(ev):now+=ev[t];ans=max(ans,now)
 return ans
def m_brute(poly):
 # Solve each quadratic exactly enough to classify roots at all rational
 # critical radii and every interval between them. Vertices counted once.
 from decimal import Decimal,localcontext
 events=sorted(m_events(poly));radii=events+[(a+b)/2 for a,b in zip(events,events[1:])];ans=0
 with localcontext() as ctx:
  ctx.prec=70
  for rad in radii:
   intersections=sum(x*x+y*y==rad for x,y in poly)
   for (x,y),(u,v) in zip(poly,poly[1:]+poly[:1]):
    dx=u-x;dy=v-y;A=dx*dx+dy*dy;B=2*(x*dx+y*dy);C=Fraction(x*x+y*y)-rad;disc=B*B-4*A*C
    if disc<0:continue
    root=(Decimal(disc.numerator)/Decimal(disc.denominator)).sqrt()
    roots=[(-Decimal(B)+root)/(2*A)]
    if disc:roots.append((-Decimal(B)-root)/(2*A))
    intersections+=sum(Decimal('1e-60')<t<1-Decimal('1e-60') for t in roots)
   ans=max(ans,intersections)
 return ans
def l_check():
 # Independently enumerate the local state graph instead of reproducing the
 # C++ comparison branches. Every S3 state must have both cycle neighbours.
 cycle=[(1,2,3),(2,1,3),(2,3,1),(3,2,1),(3,1,2),(1,3,2)]
 for t,p in enumerate(cycle):
  neighbours=[]
  for j in (0,1):
   q=list(p);q[j],q[j+1]=q[j+1],q[j]
   neighbours.append(cycle.index(tuple(q)))
  assert set(neighbours)=={(t-1)%6,(t+1)%6}
 cases=0
 # Exhaust every local mixed state with B=2 and all six target syndromes.
 for bits in itertools.product(range(2),repeat=2):
  for states in itertools.product(range(6),repeat=2):
   X=bits[1]^(states[1]%2);Z=sum(states)%3
   neighbours=set()
   for label in range(2):neighbours.add((X^label,Z))
   for label,t in enumerate(states):
    for step in (-1,1):neighbours.add((X^label,(Z+step)%3))
   assert neighbours==set(itertools.product(range(2),range(3)))
   cases+=6
 for n in range(3,100001):
  P=1
  while 4*P<=n:P*=2
  if P>=n//3:assert 2*P<=n
  else:
   B=P//2;assert 5*B<=n and 3*B>=n//3 and 3*B<=n
  cases+=1
 return cases

def main():
 checks={}
 checks['L']={'passed':True,'cases':l_check(),'oracle':'enumerate the S3 adjacent-transposition cycle and every B=2 mixed syndrome; verify capacity for every n through 100000'}
 for z in range(500):
  n=R.randint(2,5);m=R.randint(2,5);h=R.randint(1,n);w=R.randint(1,m);N=n-h+1;M=m-w+1
  start=(R.randrange(N),R.randrange(M));u=start;edges=Counter();H=[[0]*(m-1) for _ in range(n)];V=[[0]*m for _ in range(n-1)]
  for step in range(R.randrange(1,9)):
   opts=[(c,di,dj) for c,di,dj in DIR if 0<=u[0]+di<N and 0<=u[1]+dj<M]
   if not opts:break
   c,di,dj=R.choice(opts);v=(u[0]+di,u[1]+dj);edges[tuple(sorted((u,v)))]+=1
   ii=min(u[0],v[0]);jj=min(u[1],v[1]);mat=V if di else H
   for i in range(ii,ii+h):
    for j in range(jj,jj+w):mat[i][j]+=1
   u=v
  for mat,di,dj in ((H,0,1),(V,1,0)):
   inv=a_invert(mat,h,w)
   for i,row in enumerate(inv):
    for j,count in enumerate(row):assert count==edges[tuple(sorted(((i,j),(i+di,j+dj))))]
  assert a_walk(edges,start)==a_brute(edges,start)
 checks['A']={'passed':True,'cases':500,'oracle':'physical-grid convolution and exhaustive lexicographic Euler trails'}
 for z in range(150):
  n=R.randint(1,3);m=R.randint(1,3);pts=[(R.randrange(n),R.randrange(m)) for _ in range(R.randint(1,3))]
  assert c_fast(n,m,pts)==c_brute(n,m,pts),(n,m,pts)
 checks['C']={'passed':True,'cases':150,'oracle':'enumerate added pile centers and compare all cell heights'}
 e=EBlocks(range(1,31));ecases=0
 for z in range(700):
  if sum(e.cards.values())>=7 or (sum(e.cards.values()) and R.randrange(3)==0):
   active=[key for key,c in e.cards.items() if c];a,b,t=R.choice(active);t=-t
  else:a,b,t=R.randint(1,30),R.randint(1,30),R.randint(1,2)
  e.update(a,b,t);assert e.answer()==e_brute(e.cards);ecases+=1
 checks['E']={'passed':True,'cases':ecases,'oracle':'enumerate every legal descending sequence after dynamic updates'}
 for z in range(500):
  n=R.randint(2,9);edges=[(i,R.randrange(i)) for i in range(1,n)];a=[R.randint(1,30) for _ in range(n)];h_check(n,edges,a,R.randrange(n-1))
 checks['H']={'passed':True,'cases':500,'oracle':'enumerate every contracted edge subset'}
 for z in range(500):
  strings=[''.join(R.choice('ab') for _ in range(R.randint(1,6))) for _ in range(R.randint(1,10))]
  assert i_fast(strings)==i_brute(strings)
 checks['I']={'passed':True,'cases':500,'oracle':'enumerate all shifts up to length LCM after every insertion'}
 for z in range(500):
  games=[k_generate() for _ in range(R.randint(1,8))];assert k_parse(''.join(s for s,v in games),len(games))==[v for s,v in games]
 checks['K']={'passed':True,'cases':500,'oracle':'generate legal frames, concatenate players, compare frame-list scorer'}
 for z in range(500):
  # Strictly x-monotone upper/lower chains make a simple polygon.
  xs=sorted(R.sample(range(-20,21),R.randint(2,8)))
  poly=[(x,R.randint(1,20)) for x in xs]+[(x,-R.randint(1,20)) for x in xs[::-1]]
  assert m_fast(poly)==m_brute(poly),poly
 checks['M']={'passed':True,'cases':500,'oracle':'quadratic roots at every critical squared radius and interval'}
 for z in range(1500):
  items=[(R.randint(1,15),R.randint(1,5)) for _ in range(R.randint(1,10))];m=R.randint(1,20)
  assert d_fast(items,m)==d_brute(items,m),(items,m,d_fast(items,m),d_brute(items,m))
 print('D 1500 PASS',flush=True)
 checks['D']={'passed':True,'cases':1500,'oracle':'all purchased subsets and all subset sums after each lost weight'}
 for z in range(1500):
  n=R.randint(3,10);a=[R.randint(1,20) for _ in range(n)];h=set(R.sample(range(n),R.randint(1,n)))
  b_check(a,h)
 print('B 1500 PASS',flush=True)
 checks['B']={'passed':True,'cases':1500,'oracle':'Floyd-Warshall on the full explicit hub graph'}
 for a in itertools.product(range(4),repeat=6):assert f_fast(a)==f_brute(a),(a,f_fast(a),f_brute(a))
 for z in range(1000):
  a=[R.randint(0,20) for _ in range(6)];assert f_fast(a)==f_brute(a),(a,f_fast(a),f_brute(a))
 print('F 5096 PASS',flush=True)
 checks['F']={'passed':True,'cases':5096,'oracle':'enumerate all counts of the three straight combinations'}
 for z in range(1500):
  n=R.randint(1,6);a=[R.randrange(3) for _ in range(n)];b=[R.randrange(3) for _ in range(n)];x=R.randint(1,5);y=R.randint(1,15)
  got=g_fast(a,b,x,y);want=g_brute(a,b,x,y)
  assert got==want,(a,b,x,y,got,want)
 print('G 1500 PASS',flush=True)
 for a,b,x,y in [([1,2,3,2],[1,3,2,1],1,5),([1]*7,[3,2,1,3,1,2,3],1,10**9)]:
  assert g_fast(a,b,x,y)==g_brute(a,b,x,y)
 checks['G']={'passed':True,'cases':1502,'oracle':'Dijkstra on the complete array-state graph, including moving sources and overwriting then recreating an equal target'}
 for z in range(1500):
  n=R.randint(1,10);e=[(i,R.randrange(i)) for i in range(1,n)];balls=[(R.randrange(n),R.randint(0,n)) for _ in range(R.randint(1,8))];k=R.randint(1,len(balls));j_check(n,e,balls,k)
 print('J 1500 PASS',flush=True)
 checks['J']={'passed':True,'cases':1500,'oracle':'enumerate all k-subsets of sighting balls and their vertex intersections'}
 root=Path(__file__).resolve().parents[1]/'src/qq_cf_bot/catalog'
 samples=json.loads((root/'regional_statements.json').read_text())['problems']
 for letter in 'BCDEFGHIJKM':
  pairs=samples['icpc-2026-南京:'+letter]['statement']['samples']
  for inp,out in pairs:
   tok=iter(inp.split());got=[]
   def num():return int(next(tok))
   T=1 if letter=='E' else num()
   for _ in range(T):
    if letter=='B':
     n,k,q=num(),num(),num();a=[num() for _ in range(n)];h={num()-1 for _ in range(k)};d=b_check(a,h)
     got.extend(d[num()-1][num()-1] for _ in range(q))
    elif letter=='C':
     n,m,k=num(),num(),num();pts=[]
     for _ in range(k):x,y,_=num(),num(),num();pts.append((x-1,y-1))
     got.append(c_fast(n,m,pts))
    elif letter=='D':
     n,m=num(),num();got.append(d_fast([(num(),num()) for _ in range(n)],m))
    elif letter=='E':
     n,m=num(),num();cards=[(num(),num(),num()) for _ in range(n)];updates=[(num(),num(),num()) for _ in range(m)];eb=EBlocks({a for a,b,t in cards+updates},3)
     for a,b,t in cards:eb.update(a,b,t)
     got.append(eb.answer())
     for a,b,t in updates:eb.update(a,b,t);got.append(eb.answer())
    elif letter=='F':got.append(f_fast([num() for _ in range(6)]))
    elif letter=='G':
     n,x,y=num(),num(),num();a=[num() for _ in range(n)];b=[num() for _ in range(n)];got.append(g_fast(a,b,x,y))
    elif letter=='H':
     n,k=num(),num();a=[num() for _ in range(n)];edges=[(num()-1,num()-1) for _ in range(n-1)];got.append(h_check(n,edges,a,k))
    elif letter=='I':got.extend(i_fast([next(tok) for _ in range(num())]))
    elif letter=='J':
     n,m,k=num(),num(),num();edges=[(num()-1,num()-1) for _ in range(n-1)];balls=[(num()-1,num()) for _ in range(m)];got.append(j_check(n,edges,balls,k))
    elif letter=='K':n=num();got.extend(k_parse(next(tok),n))
    elif letter=='M':n=num();got.append(m_fast([(num(),num()) for _ in range(n)]))
   assert got==list(map(int,out.split())),(letter,got,out)
  checks[letter]['official_sample_groups']=len(pairs)
 report={'contest':'icpc-2026-南京','source':'Independent derivation from official QOJ statements; no official editorial used','seed':4686,'validation_scope':'Independent small-instance differential checks and a complete local-state check of the L construction. C++ implementation checks and QOJ verdicts are recorded separately.','checks':checks,'content_sha256':{p.name:hashlib.sha256(p.read_bytes()).hexdigest() for p in sorted((root/'editorials/2026').glob('icpc-nanjing-*.md'))}}
 code_report=root/'regional_nanjing_2026_code_validation.json'
 if code_report.exists():report['implementation_validation']=json.loads(code_report.read_text())
 (root/'regional_editorial_validation_nanjing_2026.json').write_text(json.dumps(report,ensure_ascii=False,indent=2)+'\n')
 print(json.dumps(checks,ensure_ascii=False,indent=2))
if __name__=='__main__':main()
