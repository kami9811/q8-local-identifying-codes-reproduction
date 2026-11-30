// Enumerate all 0..k multiplicities on folded odd vertices with sum k on each Hamming block.
#include <array>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <algorithm>
using U=uint64_t; constexpr U one=1;
int K; U rows[240];using Profile=std::array<U,7>;
unsigned long long nodes=0,solutions=0;
int pop(U v){return __builtin_popcountll(v);}
long long options(int n,int s){long long b=1;for(int j=1;j<=s;j++)b=b*(n+j-1)/j;return b;}
void search(U known,Profile v);
void split(U known,U mask,Profile v,int left){
 if(!left){search(known,v);return;}
 while(mask){U bit=mask&-mask;mask^=bit;
  for(int w=1;w<=left;w++){v[w]|=bit;split(known,mask,v,left-w);v[w]^=bit;}
 }
}
void search(U known,Profile v){
 ++nodes;U best=0;int target=0;long long score;
 while(true){
  Profile force{};score=1LL<<50;
  for(U row:rows){U free=row&~known;int f=pop(free),need=K;
   for(int w=1;w<=K;w++)need-=w*pop(row&v[w]);
   if(need<0 || K*f<need)return;
   if(!f)continue;
   if(!need){force[0]|=free;continue;}
   if(f==1){force[need]|=free;continue;}
   long long s=options(f,need);if(s<score){score=s;best=free;target=need;}
  }
  U assign=0;for(int w=0;w<=K;w++){if(assign&force[w])return;assign|=force[w];v[w]|=force[w];}
  if(!assign)break;known|=assign;
 }
 if(score==1LL<<50){++solutions;for(int i=1;i<=K;i++)printf("%016llx%c",(unsigned long long)v[i],i==K?'\n':' ');return;}
 split(known|best,best,v,target);
}
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");if(!f)return 2;K=atoi(argv[2]);if(K<1||K>6)return 3;
 for(U &row:rows)for(int j=0;j<8;++j){int k;if(fscanf(f,"%d",&k)!=1)return 4;row|=one<<k;}
 if(argc>3){FILE*patterns=fopen(argv[3],"r");if(!patterns)return 5;int w;while(fscanf(patterns,"%d",&w)==1){Profile p{};U bits=rows[0];for(int j=0;j<8;j++){if(j&&fscanf(patterns,"%d",&w)!=1)return 6;U bit=bits&-bits;bits^=bit;p[w]|=bit;}search(rows[0],p);}}else search(0,{});fprintf(stderr,"K=%d profiles %llu nodes %llu\n",K,solutions,nodes);
}
