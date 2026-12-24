// Independent referee checker for Erdos #789 witnesses.
// Definition (most permissive "nonempty subsets" reading):
//   B (|B|=K) is admissible iff for all subsets X != Y of B with sum(X)=sum(Y) we have |X|=|Y|,
//   except the single pair {empty, B} when sum(B)=0.
// Modes:
//   brute K v1 v2 ...  : every K-subset, all 2^K subset sums computed, no pruning at all (OpenMP).
//   dfs   K v1 v2 ...  : DFS over K-subsets, prefix pruned by: every proper subset of an admissible
//                        set has NO equal-sum/unequal-size pair at all (incl. empty set). Each leaf is
//                        re-checked by enumerating all 3^K sign vectors.
//   window: pass "w N" instead of values to use [-N,N] (0 included).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <omp.h>

static int K, n; static long long vals[512];
#define MAXSUM 20000
#define OFF 10000

// ---- check by 3^K sign vectors (completely separate definition form) ----
// admissible iff only eps with sum(eps*b)=0 and sum(eps)!=0 are +-(1,..,1) [which is the {empty,B} pair]
static int adm_signs(const long long *b){
  int e[16]; for(int i=0;i<K;i++) e[i]=-1;
  while(1){
    long long s=0; int c=0, nz=0, allsame=1;
    for(int i=0;i<K;i++){ s+=e[i]*b[i]; c+=e[i]; if(e[i]) nz=1; if(e[i]!=e[0]||e[i]==0) allsame=0; }
    if(nz && s==0 && c!=0 && !allsame) return 0;
    int i=0; while(i<K && e[i]==1){ e[i]=-1; i++; } if(i==K) break; e[i]++;
  }
  return 1;
}

// ---- brute: subset sums of one K-set ----
typedef struct { uint32_t gen; uint32_t stamp[MAXSUM]; int8_t sz[MAXSUM]; long long sums[1<<12]; } ws_t;
static int adm_subsets(const long long *b, ws_t *w){
  if(++w->gen==0){ memset(w->stamp,0,sizeof w->stamp); w->gen=1; }
  uint32_t g=w->gen; int full=(1<<K)-1;
  w->sums[0]=0; w->stamp[OFF]=g; w->sz[OFF]=0;
  for(int m=1;m<=full;m++){
    long long s=w->sums[m&(m-1)]+b[__builtin_ctz(m)]; w->sums[m]=s; int c=__builtin_popcount(m);
    int idx=(int)(s+OFF);
    if(w->stamp[idx]==g){ if(w->sz[idx]!=c){ if(!(m==full && s==0 && w->sz[idx]==0)) return 0; } }
    else { w->stamp[idx]=g; w->sz[idx]=(int8_t)c; }
  }
  return 1;
}

static long long brute(void){
  long long total=0, mism=0, shown=0;
  #pragma omp parallel reduction(+:total,mism)
  { ws_t *w=calloc(1,sizeof(ws_t));
    #pragma omp for schedule(dynamic,1) collapse(2)
    for(int i0=0;i0<n;i0++) for(int i1=0;i1<n;i1++){ if(i1<=i0) continue;
      if(n-i1-1 < K-2) continue;
      int idx[16]; long long b[16]; idx[0]=i0; idx[1]=i1; int r=K-2;
      for(int j=0;j<r;j++) idx[2+j]=i1+1+j;
      while(1){
        for(int j=0;j<K;j++) b[j]=vals[idx[j]];
        if(adm_subsets(b,w)){ total++; if(!adm_signs(b)) mism++;
          #pragma omp critical
          { if(shown<5){ shown++; printf("ADMISSIBLE:"); for(int j=0;j<K;j++) printf(" %lld",b[j]); printf("\n"); } } }
        // next combination of positions 2..K-1 within (i1, n)
        int j=K-1; while(j>=2 && idx[j]==n-(K-j)) j--; if(j<2) break;
        idx[j]++; for(int t=j+1;t<K;t++) idx[t]=idx[t-1]+1;
      }
    }
    free(w); }
  if(mism) printf("!! %lld leaves where subset-sum and sign-vector checks disagree\n",mism);
  return total;
}

// ---- dfs with hereditary pruning ----
typedef struct { int8_t tsz[MAXSUM]; long long cur[16]; long long sums[1<<12]; int8_t sz[1<<12]; long long found, nodes, mism; } dws_t;
static void dfs(dws_t *w,int d,int start){
  w->nodes++;
  int cnt=1<<d;
  for(int i=start;i<=n-(K-d);i++){ long long x=vals[i]; int last=(d+1==K); int ok=1;
    for(int j=0;j<cnt;j++){ long long t=w->sums[j]+x; int c=w->sz[j]+1; int8_t o=w->tsz[t+OFF];
      if(o>=0 && o!=c){ if(!(last && t==0 && o==0 && c==K)){ ok=0; break; } } }
    if(!ok) continue;
    w->cur[d]=x;
    if(last){ if(adm_signs(w->cur)){ w->found++; if(w->found<=5){ printf("ADMISSIBLE:"); for(int j=0;j<K;j++) printf(" %lld",w->cur[j]); printf("\n"); } } else w->mism++; continue; }
    // extend: insert new subset sums (record which table cells we newly set, to undo)
    int newcells[1<<12]; int nn=0;
    for(int j=0;j<cnt;j++){ long long t=w->sums[j]+x; int c=w->sz[j]+1; w->sums[cnt+j]=t; w->sz[cnt+j]=(int8_t)c;
      if(w->tsz[t+OFF]<0){ w->tsz[t+OFF]=(int8_t)c; newcells[nn++]=(int)(t+OFF); } }
    dfs(w,d+1,i+1);
    for(int j=0;j<nn;j++) w->tsz[newcells[j]]=-1;
  }
}
static long long dfs_all(long long *nodes_out){
  long long tot=0, nodes=0, mism=0;
  #pragma omp parallel for schedule(dynamic,1) reduction(+:tot,nodes,mism)
  for(int i0=0;i0<=n-K;i0++){
    dws_t *w=malloc(sizeof(dws_t)); memset(w->tsz,-1,sizeof w->tsz); w->found=w->nodes=w->mism=0;
    w->sums[0]=0; w->sz[0]=0; w->tsz[OFF]=0;
    // place first element i0 then recurse (same insert logic as in dfs with d=0)
    long long x=vals[i0]; w->cur[0]=x;
    if(x==0 && K>1){ free(w); continue; } // {0}: subset {0} vs empty, sizes 1 vs 0 -> not strictly admissible
    w->sums[1]=x; w->sz[1]=1; w->tsz[x+OFF]=1;
    if(K==1){ tot++; free(w); continue; }
    dfs(w,1,i0+1);
    tot+=w->found; nodes+=w->nodes; mism+=w->mism; free(w);
  }
  if(mism) printf("!! %lld leaves passed subset test but failed sign test\n",mism);
  *nodes_out=nodes; return tot;
}

int main(int argc,char**argv){
  if(argc<4){ fprintf(stderr,"usage: chk brute|dfs K (v...|w N)\n"); return 2; }
  K=atoi(argv[2]); n=0;
  if(!strcmp(argv[3],"w")){ int N=atoi(argv[4]); for(int v=-N;v<=N;v++) vals[n++]=v; }
  else for(int i=3;i<argc;i++) vals[n++]=atoll(argv[i]);
  // sort + distinctness check
  for(int i=0;i<n;i++) for(int j=i+1;j<n;j++){ if(vals[j]<vals[i]){ long long t=vals[i]; vals[i]=vals[j]; vals[j]=t; } }
  for(int i=1;i<n;i++) if(vals[i]==vals[i-1]){ fprintf(stderr,"repeated value %lld\n",vals[i]); return 2; }
  long long mx=0; for(int i=0;i<n;i++){ long long a=vals[i]<0?-vals[i]:vals[i]; if(a>mx) mx=a; }
  if(mx*K>=OFF-1 || K>12 || K<1){ fprintf(stderr,"range too large\n"); return 2; }
  // self-test of the sign-vector routine against the definition on tiny cases
  if(!strcmp(argv[1],"signs")){ // every K-subset tested only by the 3^K sign-vector form (slow; small cases)
    long long c=0; int idx[16]; long long b[16]; for(int j=0;j<K;j++) idx[j]=j;
    while(1){ for(int j=0;j<K;j++) b[j]=vals[idx[j]]; if(adm_signs(b)) c++;
      int j=K-1; while(j>=0 && idx[j]==n-(K-j)) j--; if(j<0) break; idx[j]++; for(int t=j+1;t<K;t++) idx[t]=idx[t-1]+1; }
    printf("mode=signs K=%d |S|=%d admissible K-subsets: %lld\n",K,n,c); return 0; }
  if(!strcmp(argv[1],"brute")){ long long c=brute(); printf("mode=brute K=%d |S|=%d admissible K-subsets: %lld\n",K,n,c); }
  else { long long nodes; long long c=dfs_all(&nodes); printf("mode=dfs K=%d |S|=%d admissible K-subsets: %lld (nodes %lld)\n",K,n,c,nodes); }
  return 0;
}
