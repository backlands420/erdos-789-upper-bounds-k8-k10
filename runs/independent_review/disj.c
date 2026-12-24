// Count K-subsets admissible under the DISJOINT reading: no a_1+..+a_r = b_1+..+b_s with the a's and b's
// distinct, r,s>=1, {a}∩{b}=∅, r!=s.  <=> no eps in {-1,0,1}^B with both signs present, sum eps*b=0, sum eps!=0.
// Hereditary, so DFS with prefix pruning. Leaves re-checked by 3^K sign enumeration.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
static int K,n; static int v[256]; static int S; static uint32_t *R0[17],*R1[17]; static int cur[16]; static long long found=0;
static int signs_ok(void){ int e[16]; for(int i=0;i<K;i++) e[i]=-1;
  while(1){ long s=0; int c=0,p=0,m=0; for(int i=0;i<K;i++){ s+=e[i]*cur[i]; c+=e[i]; if(e[i]>0)p=1; if(e[i]<0)m=1; }
    if(p&&m&&s==0&&c!=0) return 0;
    int i=0; while(i<K&&e[i]==1){e[i]=-1;i++;} if(i==K) break; e[i]++; } return 1; }
static void dfs(int d,int st){
  if(d==K){ if(signs_ok()){ found++; if(found<=3){ for(int i=0;i<K;i++) printf("%d ",cur[i]); printf("\n");} } else printf("MISMATCH\n"); return; }
  int L=2*S+1; uint32_t *a0=R0[d],*a1=R1[d],*b0=R0[d+1],*b1=R1[d+1];
  for(int i=st;i<=n-(K-d);i++){ int x=v[i];
    // eps_x=+1 with eps' containing a -1: (sum -x, count c) in R1 with c != -1  (bit c+K)
    if(a1[S-x] & ~(1u<<(K-1))) continue;
    // also eps_x=+1 alone relation with eps' all in {0,+1}: needs a negative somewhere -> not a violation here.
    for(int s=0;s<L;s++){ uint32_t z0=a0[s], z1=a1[s];
      if(s-x>=0 && s-x<L){ z0|=a0[s-x]<<1; z1|=a1[s-x]<<1; }
      if(s+x>=0 && s+x<L){ z1|=(a0[s+x]|a1[s+x])>>1; }
      b0[s]=z0; b1[s]=z1; }
    cur[d]=x; dfs(d+1,i+1); }
}
int main(int argc,char**argv){ K=atoi(argv[1]); n=0; for(int i=2;i<argc;i++) v[n++]=atoi(argv[i]);
  int mx=0; for(int i=0;i<n;i++) if(abs(v[i])>mx) mx=abs(v[i]); S=K*mx+2;
  for(int d=0;d<=K;d++){ R0[d]=calloc(2*S+1,4); R1[d]=calloc(2*S+1,4); } R0[0][S]=1u<<K;
  dfs(0,0); printf("disjoint-reading admissible %d-subsets of %d-set: %lld\n",K,n,found); return 0; }
