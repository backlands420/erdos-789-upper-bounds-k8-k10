// Enumerate admissible k-subsets of [-N,N]\{0}. B is admissible iff there is no
// eps in {-1,0,1}^B, eps != 0, with sum eps_i b_i = 0 and sum eps_i != 0.
// Convention (matches erdosproblemaday/coleski): only NONEMPTY subset sums are compared, so the
// single relation 'the whole set sums to 0' is allowed; every other relation is a violation.
// Prints each admissible k-subset (one per line) if argv[3]=="p", else counts.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int N,K,PR; static int el[256],ne; static int cur[16];
static int S; // sum offset
static uint32_t *M[17]; // M[d][s+S]: bitmask of counts (c+K) reachable with signed sum s using first d chosen
static long long cnt=0;
static void dfs(int d,int start){
  if(d==K){ cnt++; if(PR){ for(int i=0;i<K;i++) printf("%d%c",cur[i],i==K-1?'\n':' ');} return; }
  uint32_t *o=M[d], *nw=M[d+1]; int L=2*S+1;
  for(int i=start;i<=ne-(K-d);i++){ int x=el[i];
    // relation with eps_x=+1: old (s=-x, c) with c != -1  -> bits except bit (K-1)
    uint32_t m=o[-x+S]; uint32_t allow=(1u<<(K-1)); if(d==K-1) allow|=(1u<<(2*K-1)); if(m & ~allow) continue;
    // build new
    for(int s=0;s<L;s++){ uint32_t v=o[s]; if(s-x>=0) v|=o[s-x]<<1; if(s+x<L) v|=o[s+x]>>1; nw[s]=v; }
    cur[d]=x; dfs(d+1,i+1);
  }
}
int main(int argc,char**argv){ N=atoi(argv[1]); K=atoi(argv[2]); PR=argc>3&&argv[3][0]=='p';
  ne=0; for(int v=-N;v<=N;v++) if(v) el[ne++]=v;
  S=K*N+1; for(int d=0;d<=K;d++){ M[d]=calloc(2*S+1,4);} M[0][S]=1u<<K; // sum 0, count 0
  dfs(0,0); fprintf(stderr,"N=%d K=%d admissible=%lld\n",N,K,cnt); return 0; }
