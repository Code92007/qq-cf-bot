"""Compare Leshan A with an explicit product-graph oracle, then stress n=400.

Usage: python3 scripts/validate_leshan_2026_a.py /path/to/A [report.json]
"""
import random,subprocess,time,heapq,json,sys,hashlib
from pathlib import Path
r=random.Random(4685);binary=Path(sys.argv[1]).resolve();results={}
def run(n,edges,s1,s2):
 text=f'{n} {len(edges)}\n'+''.join(f'{u+1} {v+1} {w}\n' for u,v,w in edges)+f'{s1+1} {s2+1}\n';t=time.monotonic();output=subprocess.run([str(binary)],input=text,text=True,capture_output=True,check=True,timeout=20).stdout;return list(map(int,output.split())),time.monotonic()-t,text
for trial in range(300):
 n=r.randint(2,8);edges=[(i,r.randrange(i),r.randint(1,30)) for i in range(1,n)];used={tuple(sorted((u,v))) for u,v,w in edges};edges += [(u,v,r.randint(1,30)) for u in range(n) for v in range(u+1,n) if (u,v) not in used and r.randrange(2)];a=r.randrange(n);b=r.randrange(n);INF=10**9;d=[[INF]*n for _ in range(n)]
 for i in range(n):d[i][i]=0
 for u,v,w in edges:d[u][v]=d[v][u]=w
 for k in range(n):
  for i in range(n):
   for j in range(n):d[i][j]=min(d[i][j],d[i][k]+d[k][j])
 c=[[INF]*n for _ in range(n)]
 for i in range(n):
  c[i][i]=0
  for u,v,w in edges:c[i][v]=min(c[i][v],2*d[i][u]+w);c[i][u]=min(c[i][u],2*d[i][v]+w)
 ans=[INF]*(n*n);ans[a*n+b]=0;heap=[(0,a,b)]
 while heap:
  t,u,v=heapq.heappop(heap)
  if t!=ans[u*n+v]:continue
  for x in range(n):
   for y in range(n):
    z=t+max(c[u][x],c[v][y])
    if z<ans[x*n+y]:ans[x*n+y]=z;heapq.heappush(heap,(z,x,y))
 got,_,_=run(n,edges,a,b);assert got==ans
print('300 brute cases PASS',flush=True)
n=400
for kind in ['chain','star','random_sparse','complete','equal_complete']:
 if kind=='chain':edges=[(i-1,i,10**6) for i in range(1,n)]
 elif kind=='star':edges=[(0,i,r.randint(1,10**6)) for i in range(1,n)]
 elif kind=='random_sparse':edges=[(r.randrange(i),i,r.randint(1,10**6)) for i in range(1,n)]
 else:edges=[(i,j,1 if kind=='equal_complete' else r.randint(1,10**6)) for i in range(n) for j in range(i+1,n)]
 got,seconds,data=run(n,edges,0,n-1);assert len(got)==n*n;results[kind]=round(seconds,3);print(kind,seconds,flush=True)
# Complete metric graphs certify every answer by an independent closed form.
for kind in ['difference','sum','maximum']:
 def weight(i,j):
  if i==j:return 0
  if kind=='difference':return abs(i-j)*1024+511
  if kind=='sum':return (i+j)*1024+511
  return max(i,j)*1024+511
 edges=[(i,j,weight(i,j)) for i in range(n) for j in range(i+1,n)]
 got,seconds,_=run(n,edges,199,299)
 expected=[max(weight(199,i),weight(299,j)) for i in range(n) for j in range(n)]
 assert got==expected
 results['complete_metric_'+kind]=round(seconds,3);print(kind,seconds,flush=True)
source=Path(__file__).resolve().parents[1]/'solutions/ccpc_leshan_2026/A.cpp'
report={'passed':True,'brute_cases':300,'performance_seconds':results,'source_sha256':hashlib.sha256(source.read_bytes()).hexdigest()}
print(json.dumps(report,indent=2))
if len(sys.argv)>2:Path(sys.argv[2]).write_text(json.dumps(report,indent=2)+'\n')
