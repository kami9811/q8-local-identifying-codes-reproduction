// Meet in the middle on sixteen residues modulo 24, then verify all 64 inverse equations.
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
using U=uint64_t;using S=std::array<int,16>;using Entry=std::pair<U,int>;
int W[64][64],v[64],K,idx,pr[16]={0,14,27,39,52,62,7,21,35,48,58,3,17,24,32,44};
std::vector<int> js[2];std::vector<Entry> lefts;int solutions;
U hashkey(const S&r,int sign){U key=0;for(int i=0;i<16;i++){int a=(sign*r[i]+240)%24;key=(key<<4)|(a/2);}return key;}
void check(int li,int ri){
 std::array<int,64> residual{};int code[2]={li,ri};
 for(int h=0;h<2;h++)for(int j:js[h]){
  int z=2*(code[h]%(v[j]+1))-v[j];code[h]/=v[j]+1;
  if(z)for(int i=0;i<64;i++)residual[i]+=z*W[i][j];
 }
 U pos=0,neg=0;int cnt=0;
 for(int i=0;i<64;i++){int a=residual[i];if(a==24)pos|=U(1)<<i;else if(a==-24)neg|=U(1)<<i;else if(a)return;cnt+=(a!=0);}
 if(cnt>16+K||(cnt%2)!=(K%2))return;
 printf("%d %016llx %016llx\n",idx,(unsigned long long)pos,(unsigned long long)neg);++solutions;
}
void list(int h,int at,int code,const S&r){
 if(at<0){U key=hashkey(r,h?-1:1);if(!h){lefts.emplace_back(key,code);return;}
  auto lower=std::lower_bound(lefts.begin(),lefts.end(),Entry(key,-1));for(;lower!=lefts.end()&&lower->first==key;lower++)check(lower->second,code);return;
 }
 int j=js[h][at];S z=r;
 for(int n=0;n<=v[j];n++){
  for(int i=0;i<16;i++)z[i]=r[i]+(2*n-v[j])*W[pr[i]][j];
  list(h,at-1,code*(v[j]+1)+n,z);
 }
}
int main(int argc,char**argv){
 K=atoi(argv[1]);FILE*f=fopen(argv[2],"r");if(!f)return 2;
 int even[64],odd[64],i=0,j=0;for(int x=0;x<128;x++){if(__builtin_parity(x))odd[j++]=x;else even[i++]=x;}
 int vals[8]={0,3,0,-1,0,1,0,-3};for(int a=0;a<64;a++)for(int b=0;b<64;b++)W[a][b]=vals[__builtin_popcount(even[a]^odd[b])];
 unsigned long long n;
 for(idx=0;fscanf(f,"%llx",&n)==1;idx++){
  std::fill(v,v+64,0);for(int k=1;k<=K;k++){if(k>1&&fscanf(f,"%llx",&n)!=1)return 3;
   for(int b=0;b<64;b++)if((n>>b)&1)v[b]=k;}
  long long orbit;if(fscanf(f,"%lld",&orbit)!=1)return 4;
  if(argc>3&&idx<atoi(argv[3]))continue;
  std::array<int,64> ord{};for(int j=0;j<64;j++)ord[j]=j;std::stable_sort(ord.begin(),ord.end(),[](int a,int b){return v[a]>v[b];});
  js[0].clear();js[1].clear();int mass[2]={1,1};for(int j:ord)if(v[j]){int h=mass[0]>mass[1];js[h].push_back(j);mass[h]*=(v[j]+1);}
  lefts.clear();lefts.reserve(mass[0]);solutions=0;
  list(0,int(js[0].size())-1,0,{});std::sort(lefts.begin(),lefts.end());list(1,int(js[1].size())-1,0,{});
  fprintf(stderr,"profile %d full orientations %d\n",idx,solutions);fflush(stdout);
 }
}
