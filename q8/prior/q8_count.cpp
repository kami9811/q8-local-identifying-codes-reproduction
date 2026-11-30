// Integer completion of parity coverings after the folded and antisymmetric steps.
#include <array>
#include <vector>
#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include <algorithm>
using U=uint64_t;using P=std::array<int,64>;using M=std::array<U,8>;
int pp(U r){return __builtin_popcountll(r);}
int K,even[64],odd[64],indexrep;U D[64];U pos,neg;unsigned long long count,bad;FILE*exout;
bool drop(const int* edges,int m,unsigned pool,int k){
 for(int j=0;j<m;j++)if((pool&edges[j])==(unsigned)edges[j]){
  if(!k)return false;unsigned pair=edges[j];return drop(edges,m,pool^(pair&-pair),k-1)||drop(edges,m,pool^(pair&(pair-1)),k-1);
 }return true;
}
void completed(U y){
 ++count;if(!exout)return;int e[24]={},z=0;for(int i=0;i<64;i++){
  U b=U(1)<<i;if((y|pos)&b)e[z++]=even[i];if((y|neg)&b)e[z++]=255^even[i];
 }if(z!=16+K)abort();
 int edges[270],m=0;for(int i=0;i<z;i++)for(int j=0;j<i;j++)if(__builtin_popcount(e[i]^e[j])==2)edges[m++]=(1<<i)|(1<<j);
 if(drop(edges,m,(1U<<z)-1,K))return;
 ++bad;fprintf(exout,"%d %016llx %016llx %016llx\n",indexrep,(unsigned long long)pos,(unsigned long long)neg,(unsigned long long)y);
}
void solve(U free,U yes,const P&q){
 U best=0;
 while(true){U zeros=0,ones=0;int score=999;best=0;
  for(int i=0;i<64;i++){U r=D[i]&free;int f=pp(r),t=q[i]-pp(D[i]&yes);if(t<0||t>f)return;
   if(!f)continue;if(t==0)zeros|=r;else if(t==f)ones|=r;else if(f<score){score=f;best=r;}
  }if(ones&zeros)return;if(!(ones|zeros))break;
  free&=~(ones|zeros);yes|=ones;
 }
 if(!best){completed(yes);return;}U b=best&-best;
 solve(free^b,yes,q);solve(free^b,yes|b,q);
}
int main(int argc,char**argv){
 K=atoi(argv[1]);FILE*f=fopen(argv[2],"r"),*o=fopen(argv[3],"r");if(!f||!o)return 2;
 exout=argc>4?fopen(argv[4],"w"):nullptr;
 int e=0,h=0;for(int x=0;x<128;x++){if(__builtin_parity(x))odd[h++]=x;else even[e++]=x;}
 for(int i=0;i<64;i++)for(int j=0;j<64;j++){int d=__builtin_popcount(odd[i]^even[j]);if(d==1||d==7)D[i]|=U(1)<<j;}
 std::vector<P> profiles;std::vector<unsigned long long> mass,counts,bads;unsigned long long n,b;
 while(fscanf(f,"%llx",&n)==1){P v{};for(int k=1;k<=K;k++){if(k>1&&fscanf(f,"%llx",&n)!=1)return 3;for(int j=0;j<64;j++)if((n>>j)&1)v[j]=k;}
  if(fscanf(f,"%llu",&n)!=1)return 4;profiles.push_back(v);mass.push_back(n);counts.push_back(0);bads.push_back(0);}
 while(fscanf(o,"%d %llx %llx",&indexrep,&n,&b)==3){pos=n;neg=b;P q{};bool ok=true;
  for(int i=0;i<64;i++){int a=2+profiles.at(indexrep)[i]-pp(D[i]&(pos|neg));if(a<0 || a%2)ok=false;q[i]=a/2;}
  if(ok){count=bad=0;solve(~(pos|neg),0,q);counts[indexrep]+=count;bads[indexrep]+=bad;}
 }
 unsigned long long ct=0,ex=0;for(int i=0;i<(int)mass.size();i++){ct+=counts[i]*mass[i];ex+=bads[i]*mass[i];}
 printf("k %d total %llu exceptional %llu\n",K,ct,ex);
}
