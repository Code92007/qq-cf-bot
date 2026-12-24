"""Compile all thirteen C++17 solutions and check independent brute-force oracles.

The L check exhausts permutations through n=9, restarts the decoder, and shuffles
second-run test order. No network requests or online submissions are made.
"""
import sys,random,subprocess,json,time,hashlib,tempfile,shutil,itertools,heapq
from pathlib import Path
from collections import Counter
sys.path.insert(0,str(Path(__file__).resolve().parent))
import validate_nanjing_2026_editorials as v
R=random.Random(3452201)
root=Path(__file__).resolve().parents[1]
work=tempfile.TemporaryDirectory(prefix='nanjing-cpp-')
bin_dir=Path(work.name)
compiler=shutil.which('clang++') or shutil.which('g++')
assert compiler, 'A C++17 compiler is required'
for letter in 'ABCDEFGHIJKLM':
    subprocess.run([compiler,'-std=c++17','-O2',str(root/'solutions/icpc_nanjing_2026'/f'{letter}.cpp'),'-o',str(bin_dir/letter)],check=True)
results={}
def run(letter,cases,wants):
    data=str(len(cases))+'\n'+'\n'.join(cases)+'\n'
    p=subprocess.run([str(bin_dir/letter)],input=data,text=True,capture_output=True,check=True,timeout=60)
    got=p.stdout.splitlines()
    assert len(got)==len(wants),(letter,len(got),len(wants),p.stderr)
    for i,(a,b) in enumerate(zip(got,wants)):
        assert a.split()==str(b).split(),(letter,i,cases[i],a,b)
    results[letter]={'cases':len(cases),'passed':True,'sha256':hashlib.sha256((root/'solutions/icpc_nanjing_2026'/f'{letter}.cpp').read_bytes()).hexdigest()}
    print(letter,len(cases),'PASS',flush=True)
def line(x):return ' '.join(map(str,x))
for letter in 'ADFGHIJKMBC':
    cases=[];wants=[]
    for _ in range(150 if letter in 'AGM' else 300):
        if letter=='A':
            n=R.randint(2,5);m=R.randint(2,5);h=R.randint(1,n);w=R.randint(1,m);N=n-h+1;M=m-w+1
            if N*M==1:continue
            start=(R.randrange(N),R.randrange(M));u=start;edges=Counter();H=[[0]*(m-1) for _ in range(n)];V=[[0]*m for _ in range(n-1)]
            for step in range(R.randrange(1,9)):
                opts=[(c,di,dj) for c,di,dj in v.DIR if 0<=u[0]+di<N and 0<=u[1]+dj<M]
                c,di,dj=R.choice(opts);z=(u[0]+di,u[1]+dj);edges[tuple(sorted((u,z)))]+=1
                ii=min(u[0],z[0]);jj=min(u[1],z[1]);mat=V if di else H
                for i in range(ii,ii+h):
                    for j in range(jj,jj+w):mat[i][j]+=1
                u=z
            cases.append(line([n,m,start[0]+1,start[1]+1,start[0]+h,start[1]+w])+'\n'+'\n'.join(line(row) for row in H+V));wants.append(v.a_brute(edges,start))
        elif letter=='B':
            n=R.randint(3,10);a=[R.randint(1,100) for _ in range(n)];h=set(R.sample(range(n),R.randint(1,n)));d=v.b_check(a,h)
            for i in range(n):
                cases.append(line([n,len(h),n])+'\n'+line(a)+'\n'+line(x+1 for x in h)+'\n'+'\n'.join(f'{i+1} {j+1}' for j in range(n)));wants.append('\n'.join(map(str,d[i])))
        elif letter=='C':
            n=R.randint(1,3);m=R.randint(1,3);pts=[(R.randrange(n),R.randrange(m)) for _ in range(R.randint(1,3))]
            cases.append(line([n,m,len(pts)])+'\n'+'\n'.join(f'{x+1} {y+1} {n+m+10}' for x,y in pts));wants.append(v.c_brute(n,m,pts))
        elif letter=='D':
            items=[(R.randint(1,20),R.randint(1,5)) for _ in range(R.randint(1,10))];m=R.randint(1,20)
            cases.append(f'{len(items)} {m}\n'+'\n'.join(line(x) for x in items));wants.append(v.d_brute(items,m))
        elif letter=='F':
            a=[R.randint(0,30) for _ in range(6)];cases.append(line(a));wants.append(v.f_brute(a))
        elif letter=='G':
            n=R.randint(2,6);a=[R.randint(1,3) for _ in range(n)];b=[R.randint(1,3) for _ in range(n)];x=R.randint(1,5);y=R.randint(1,15)
            cases.append(line([n,x,y])+'\n'+line(a)+'\n'+line(b));wants.append(v.g_brute(a,b,x,y))
        elif letter=='H':
            n=R.randint(2,9);edges=[(i,R.randrange(i)) for i in range(1,n)];a=[R.randint(1,10**9) for _ in range(n)];k=R.randrange(n-1)
            cases.append(f'{n} {k}\n'+line(a)+'\n'+'\n'.join(f'{x+1} {y+1}' for x,y in edges));wants.append(v.h_check(n,edges,a,k))
        elif letter=='I':
            strings=[''.join(R.choice('ab') for _ in range(R.randint(1,6))) for _ in range(R.randint(1,10))]
            cases.append(str(len(strings))+'\n'+'\n'.join(strings));wants.append(line(v.i_brute(strings)))
        elif letter=='J':
            n=R.randint(1,12);edges=[(i,R.randrange(i)) for i in range(1,n)];balls=[(R.randrange(n),R.randint(0,n)) for _ in range(R.randint(1,8))];k=R.randint(1,len(balls))
            cases.append(line([n,len(balls),k])+'\n'+'\n'.join(f'{x+1} {y+1}' for x,y in edges)+'\n'+'\n'.join(f'{x+1} {r}' for x,r in balls));wants.append(v.j_check(n,edges,balls,k))
        elif letter=='K':
            games=[v.k_generate() for _ in range(R.randint(1,8))];cases.append(str(len(games))+'\n'+''.join(s for s,val in games));wants.append(line(val for s,val in games))
        elif letter=='M':
            xs=sorted(R.sample(range(-20,21),R.randint(2,8)));poly=[(x,R.randint(1,20)) for x in xs]+[(x,-R.randint(1,20)) for x in xs[::-1]]
            cases.append(str(len(poly))+'\n'+'\n'.join(line(x) for x in poly));wants.append(v.m_brute(poly))
    if letter=='G':
        # Enumerate all ternary targets from a monochrome initial array. This
        # systematically exercises nested repainting, which random arrays miss.
        for n in (7,8):
            powers=[3**i for i in range(n)];N=3**n
            for y in (3,10**9):
                d=[10**30]*N;d[0]=0;queue=[(0,0)]
                while queue:
                    cost,s=heapq.heappop(queue)
                    if cost!=d[s]:continue
                    a=[s//w%3 for w in powers]
                    for i,w in enumerate(powers):
                        for z in range(3):
                            if z==a[i]:continue
                            c=1 if (i and a[i-1]==z) or (i+1<n and a[i+1]==z) else y
                            t=s+(z-a[i])*w
                            if cost+c<d[t]:d[t]=cost+c;heapq.heappush(queue,(d[t],t))
                for s in range(N):
                    b=[s//w%3+1 for w in powers]
                    cases.append(f'{n} 1 {y}\n'+line([1]*n)+'\n'+line(b));wants.append(d[s])
    if letter=='B':
        # B has one output line per query, unlike the remaining batched tasks.
        data=str(len(cases))+'\n'+'\n'.join(cases)+'\n'
        p=subprocess.run([str(bin_dir/'B')],input=data,text=True,capture_output=True,check=True)
        assert p.stdout.split()==' '.join(wants).split()
        results['B']={'cases':len(cases),'passed':True,'sha256':hashlib.sha256((root/'solutions/icpc_nanjing_2026/B.cpp').read_bytes()).hexdigest()};print('B',len(cases),'PASS',flush=True)
    else:run(letter,cases,wants)
cards=Counter({(15,22,1):1});initial=list(cards);updates=[];wants=[v.e_brute(cards)]
for _ in range(3000):
    if sum(cards.values())>=8 or (cards and R.randrange(3)==0):
        a,b,t=R.choice(list(cards));cards[a,b,t]-=1
        if not cards[a,b,t]:del cards[a,b,t]
        updates.append((a,b,-t))
    else:
        c=(R.randint(1,80),R.randint(1,80),R.randint(1,2));cards[c]+=1;updates.append(c)
    wants.append(v.e_brute(cards))
data=f'{len(initial)} {len(updates)}\n'+'\n'.join(line(x) for x in initial+updates)+'\n'
p=subprocess.run([str(bin_dir/'E')],input=data,text=True,capture_output=True,check=True)
assert list(map(int,p.stdout.split()))==wants
results['E']={'cases':len(wants),'passed':True,'sha256':hashlib.sha256((root/'solutions/icpc_nanjing_2026/E.cpp').read_bytes()).hexdigest()};print('E',len(wants),'PASS',flush=True)
exe=str(bin_dir/'L')
R=random.Random(24865)
total=0
def verify(cases):
 global total
 data='1 '+str(len(cases))+'\n'+''.join(f'{len(p)} {k}\n'+ ' '.join(map(str,p))+'\n' for p,k in cases)
 out=subprocess.run([exe],input=data,text=True,capture_output=True,check=True,timeout=30).stdout.splitlines()
 assert len(out)==len(cases)
 second=[]
 for (p,k),s in zip(cases,out):
  q=list(map(int,s.split()));assert len(q)==len(p)
  diff=[i for i in range(len(p)) if p[i]!=q[i]]
  assert len(diff)==2 and diff[1]==diff[0]+1 and q[diff[0]]==p[diff[1]] and q[diff[1]]==p[diff[0]],(p,k,q)
  second.append((q,k))
 R.shuffle(second)
 data='2 '+str(len(second))+'\n'+''.join(f'{len(q)}\n'+ ' '.join(map(str,q))+'\n' for q,k in second)
 got=subprocess.run([exe],input=data,text=True,capture_output=True,check=True,timeout=30).stdout.split()
 assert list(map(int,got))==[k for q,k in second]
 total+=len(cases)
for n in range(3,10):
 batch=[]
 for p in itertools.permutations(range(1,n+1)):
  for k in range(1,n//3+1):
   batch.append((p,k))
   if len(batch)==10000:verify(batch);batch=[]
 if batch:verify(batch)
 print('exhaustive',n,'PASS',total,flush=True)
batch=[]
for n in list(range(10,150))+[255,256,257,300,511,512,513,1000,4095,4096,4097,99999,100000]:
 B=1
 while 4*B<=n:B*=2
 if B>=n//3:assert 2*B<=n
 else:assert 5*(B//2)<=n and 3*(B//2)>=n//3
 for z in range(12 if n<1000 else 3):
  p=list(range(1,n+1));R.shuffle(p)
  ks=range(1,n//3+1) if n<150 else [1,n//3,R.randint(1,n//3)]
  for k in ks:
   batch.append((p,k))
   if sum(len(q) for q,k in batch)>=100000:verify(batch);batch=[]
if batch:verify(batch)
report={'passed':True,'cases':total,'oracle':'exhaustive permutations through n=9 and every target, plus random mixed-group cases through n=100000; restart decoder with shuffled test order; exact adjacent-swap check','sha256':hashlib.sha256((root/'solutions/icpc_nanjing_2026/L.cpp').read_bytes()).hexdigest()}
results['L']=report
print('L',total,'PASS',flush=True)
print(json.dumps(results,indent=2))
