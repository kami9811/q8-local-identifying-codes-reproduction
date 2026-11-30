// Search every minimal completion E subset of a full cover of size at most M.
// The disjoint Hamming bins give exact integer lower certificates on the size of O.
#include <array>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
using U=uint64_t;using V=__uint128_t;
int pc(V x){return __builtin_popcountll((U)x)+__builtin_popcountll((U)(x>>64));}
int bit(V x){return (U)x?__builtin_ctzll((U)x):64+__builtin_ctzll((U)(x>>64));}
int weight(int x){return __builtin_popcount(x);}
V masks[256],packing[240],tablo[1024],tabhi[4096];
int own[256][8],S[24],M,n,limitm,source,full,privatebase;V active_scope,parentH;
unsigned sig[128],near[24],nonred,all;unsigned long long scanned=0,out=0;FILE*dump;
int fbound[]={0,0,2,4,8,11,16,22,32,32};
void evaluate(unsigned del){
 int removed=weight(del),k=M-removed;if(k>limitm||k<15 ||(full&&!(del&65535)))return;
 unsigned kept=all^del;V missing=~(tablo[kept&1023]|tabhi[kept>>10]);int t=pc(missing);
 if(t>9)return;++scanned;
 V only=0,red=0,site=0;
 unsigned s=kept;while(s){int j=__builtin_ctz(s);s&=s-1;V mark=V(1)<<(S[j]/2);site|=mark;
  if(!(near[j]&kept)){only|=mark;continue;}
  bool hasprivate=false;for(int l=0;l<8;l++)if(!(sig[own[S[j]][l]] & (kept^(1U<<j)))){hasprivate=true;break;}
  if(!hasprivate)red|=mark;
 }
 int r=pc(red);V unionholes=0,doubleholes=0,z=missing;
 while(z){int j=bit(z);z&=z-1;int y=(2*j)|(!__builtin_parity(unsigned(2*j)));V b=masks[y];doubleholes|=unionholes&b;unionholes|=b;}
 int f=pc(doubleholes);bool possible=false;
 for(int a=0;a<=std::min(9,r);a++){int s=a+t;if(s>12)continue;
  if(6*(n-s)+4*((n-s)/3)+s+f+fbound[a]>=256 &&6*(n-s)+4*((n-s)/3)+5*s>=256)possible=true;}
 if(!possible)return;
 int budget=n-k,base=16+t;
 auto value=[&](V h){return base+pc(h&only)-pc(h&red)-pc(h&doubleholes);};
 if(full&&value(parentH)>budget)return;
 int best=0;for(V H:packing){int b=value(H);if(b>budget)return;best=std::max(best,b);}
 ++out;fprintf(dump,"%d %d %016llx %016llx %d %d %d\n",source,k,(unsigned long long)site,(unsigned long long)(site>>64),t,r,best);
}
void visit(unsigned del,unsigned choices,int removed){
 evaluate(del);
 if(removed>=M-15)return;
 while(choices){unsigned b=choices&-choices;choices^=b;visit(del|b,choices,removed+1);}
}
void table(V*start,int m,int offset){
 start[0]=0;for(int j=0;j<m;j++)for(int a=0;a<(1<<j);a++)start[(1<<j)+a]=start[a]|masks[S[offset+j]];
}
int main(int argc,char**argv){
 n=atoi(argv[1]);limitm=atoi(argv[2]);FILE*p=fopen(argv[3],"r"),*g=fopen(argv[4],"r");dump=fopen(argv[5],"w");if(!p||!g||!dump)return 2;
 for(auto&h:packing)for(int i=0;i<16;i++){int x;if(fscanf(p,"%d",&x)!=1)return 3;h|=V(1)<<(x/2);}
 for(int x=0;x<256;x++)for(int j=0;j<8;j++){own[x][j]=(x^(1<<j))/2;masks[x]|=V(1)<<own[x][j];}
 for(source=0;fscanf(g,"%d%d",&M,&full)==2;source++){
  for(int j=0;j<M;j++)if(fscanf(g,"%d",&S[j])!=1)return 4;
  if(M>limitm)continue;
  all=(1U<<M)-1;nonred=0;std::fill(sig,sig+128,0);parentH=0;
  for(int j=0;j<M;j++){near[j]=0;for(int l=0;l<8;l++)sig[own[S[j]][l]]|=1U<<j;if(j<16)parentH|=V(1)<<(S[j]/2);}
  for(int j=0;j<M;j++){for(int l=0;l<8;l++)if(sig[own[S[j]][l]]==(1U<<j))nonred|=1U<<j;
   for(int a=0;a<M;a++)if(weight(S[j]^S[a])==2)near[j]|=1U<<a;}
  table(tablo,10,0);table(tabhi,M-10,10);visit(0,nonred,0);
 }
 fprintf(stderr,"faces with <=9 holes %llu unexcluded %llu\n",scanned,out);
}
