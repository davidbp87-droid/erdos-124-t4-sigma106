// Exact T_k(D) for Erdős #124 (BEGL), sigma(D)>1, via subset-sum bitset
// + Graham tail induction. See README for proof.
// Usage: solver k Xinit d1 d2 ... dr
// Prints one JSON line on success.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned long long u64;
typedef __int128 i128;
static u64 ugcd(u64 a,u64 b){while(b){u64 t=a%b;a=b;b=t;}return a;}
static int cmp_u64(const void*x,const void*y){u64 a=*(u64*)x,b=*(u64*)y;return (a>b)-(a<b);}

// all powers d^e, e>=k, d in D, value<=cap, sorted, with multiplicity
static int gen_powers(int k,int nd,int*d,u64 cap,u64*out,int maxout){
  int n=0;
  for(int i=0;i<nd;i++){
    i128 p=1; for(int e=0;e<k;e++)p*=d[i];
    while(p<=cap){
      if(n>=maxout){fprintf(stderr,"too many powers\n");exit(9);}
      out[n++]=(u64)p;
      if(p>cap/d[i])break;
      p*=d[i];
    }
  }
  qsort(out,n,sizeof(u64),cmp_u64);
  return n;
}

// bitset subset sums of pw[0..np) truncated to [0,X]; returns malloc'd words
static uint64_t* subset_bitset(u64*pw,int np,u64 X){
  u64 W=X/64+1;
  uint64_t*B=calloc(W,8);
  if(!B){fprintf(stderr,"OOM W=%llu\n",(unsigned long long)W);exit(8);}
  B[0]=1;
  for(int i=0;i<np;i++){
    u64 a=pw[i]; if(a>X)continue;
    u64 ws=a/64; int bs=a%64;
    for(u64 w=W;w-- >0;){
      uint64_t v=0;
      if(w>=ws){
        v=B[w-ws]<<bs;
        if(bs&&w>ws)v|=B[w-ws-1]>>(64-bs);
      }
      B[w]|=v;
    }
  }
  return B;
}
static int bit(uint64_t*B,u64 n){return (B[n/64]>>(n%64))&1;}

int main(int argc,char**argv){
  if(argc<5){fprintf(stderr,"usage: solver k Xinit d...\n");return 2;}
  int k=atoi(argv[1]); u64 X=strtoull(argv[2],0,10);
  int nd=argc-3; int d[16];
  for(int i=0;i<nd;i++)d[i]=atoi(argv[3+i]);
  // sigma = P/Q, Ck = CP/CQ exact
  u64 P=0,Q=1,CP=0,CQ=1;
  for(int i=0;i<nd;i++){
    u64 den=d[i]-1; P=P*den+Q; Q*=den; u64 g=ugcd(P,Q);P/=g;Q/=g;
    u64 dk=1; for(int e=0;e<k;e++)dk*=d[i];
    CP=CP*den+dk*CQ; CQ*=den; g=ugcd(CP,CQ);CP/=g;CQ/=g;
  }
  if(P<=Q){printf("{\"error\":\"sigma<=1 rejected\",\"sigma\":\"%llu/%llu\"}\n",
    (unsigned long long)P,(unsigned long long)Q);return 3;}
  static u64 pw[8192];
  for(int iter=0;iter<40;iter++){
    int np=gen_powers(k,nd,d,X,pw,8192);
    uint64_t*B=subset_bitset(pw,np,X);
    u64 g=0; for(u64 n=1;n<=X;n++) if(!bit(B,n)) g=n;
    free(B);
    fprintf(stderr,"iter %d X=%llu np=%d lastgap=%llu\n",iter,
      (unsigned long long)X,np,(unsigned long long)g);
    if(g>X/2){ if(X> (u64)4e10){fprintf(stderr,"too big\n");return 4;} X*=4; continue; }
    u64 M=g+1;
    // A0 = ceil((Ck+2M-1)/(sigma-1))
    i128 num=((i128)CP+(i128)(2*M-1)*CQ)*Q;
    i128 den=(i128)CQ*(P-Q);
    u64 A0=(u64)((num+den-1)/den);
    static u64 ap[8192];
    int na=gen_powers(k,nd,d,A0,ap,8192);
    // prefix sums (i128), last tail failure r (0-indexed: S_r = sum first r, next a=ap[r])
    // tail condition for r>=m: ap[r] <= S_r - 2M + 1
    i128 S=0; long lastfail=-1; long first_ge=-1; long cnt_lt_M=0;
    // we need S_r for all r up to na; store in static array
    static i128 pref[8193]; pref[0]=0;
    for(int i=0;i<na;i++){pref[i+1]=pref[i]+ap[i];}
    for(int r=0;r<na;r++){
      if(ap[r]<M)cnt_lt_M=r+1;
      if((i128)ap[r] > pref[r]-2*(i128)M+1) lastfail=r;
    }
    for(int r=0;r<=na;r++) if(pref[r]>=2*(i128)M){first_ge=r;break;}
    long m=lastfail+1;
    if(m<first_ge)m=first_ge;
    if(m<cnt_lt_M)m=cnt_lt_M;
    if(m>na){fprintf(stderr,"m beyond A0 powers\n");return 5;}
    // Phase B: first m powers, coverage [M, floor(Sm/2)] (+symmetry), g not
    // representable. If coverage fails, increase m (tail condition is
    // preserved for larger m) and retry; ap[] may need extension beyond A0.
    i128 Sm=0; u64 Xneed=0; int covered=0;
    for(int extra=0;extra<16;extra++){
      if(m>na){ // extend power list beyond A0
        u64 cap=ap[na-1]*4+16;
        na=gen_powers(k,nd,d,cap,ap,8192);
        for(int i=0;i<na;i++)pref[i+1]=pref[i]+ap[i];
      }
      Sm=pref[m]; Xneed=(u64)(Sm/2);
      fprintf(stderr,"M=%llu A0=%llu na=%d lastfail=%ld m=%ld Sm=%llu Xneed=%llu\n",
        (unsigned long long)M,(unsigned long long)A0,na,lastfail,m,
        (unsigned long long)Sm,(unsigned long long)Xneed);
      uint64_t*B2=subset_bitset(ap,(int)m,Xneed);
      if(bit(B2,g)){fprintf(stderr,"g representable by first m?! inconsistency\n");return 6;}
      u64 gap2=0;
      for(u64 n=M;n<=Xneed;n++) if(!bit(B2,n)){gap2=n;break;}
      free(B2);
      if(!gap2){covered=1;break;}
      fprintf(stderr,"phaseB gap at %llu, m++\n",(unsigned long long)gap2);
      m++;
    }
    if(!covered){fprintf(stderr,"coverage never achieved\n");return 6;}
    // success: T=g
    printf("{\"D\":[");
    for(int i=0;i<nd;i++)printf("%s%d",i?",":"",d[i]);
    printf("],\"k\":%d,\"T\":%llu,\"M\":%llu,\"m\":%ld,\"Sm\":%llu,\"A0\":%llu,"
           "\"sigma\":\"%llu/%llu\",\"Ck\":\"%llu/%llu\",\"lastfail\":%ld,\"Xneed\":%llu}\n",
      k,(unsigned long long)g,(unsigned long long)M,m,(unsigned long long)Sm,
      (unsigned long long)A0,(unsigned long long)P,(unsigned long long)Q,
      (unsigned long long)CP,(unsigned long long)CQ,lastfail,(unsigned long long)Xneed);
    return 0;
  }
  return 7;
}
