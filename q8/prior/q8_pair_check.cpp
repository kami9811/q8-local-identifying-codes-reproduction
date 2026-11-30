// Exhaust all coordinate permutations and admissible odd translations of a candidate half.
// First class E consists of even words. The input template for O also uses even words.
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <algorithm>
#include <array>
#include <vector>
using U=uint64_t;
struct Mask{U a=0,b=0;void put(int k){if(k<64)a|=U(1)<<k;else b|=U(1)<<(k-64);}bool meets(Mask m)const{return (a&m.a)||(b&m.b);}};
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"r");if(!f)return 2;
 std::vector<std::vector<int>> units;std::vector<Mask> cs;
 int k,m;while(fscanf(f,"%d%d",&k,&m)==2){std::vector<int>E(k),O(m);for(int&x:E)if(fscanf(f,"%d",&x)!=1)return 2;
 for(int&x:O)if(fscanf(f,"%d",&x)!=1)return 2;
 int ed[256]={},od[256]={};bool sel[256]={};for(int e:E){sel[e]=true;for(int i=0;i<8;i++)ed[e^(1<<i)]++;}
 for(int o:O)for(int i=0;i<8;i++)od[o^(1<<i)]++;
 std::vector<int> defects;for(int y=0;y<256;y++)if(__builtin_parity(y)&&!od[y])defects.push_back(y);
 std::vector<int> required;for(int y=0;y<256;y++)if(__builtin_parity(y)&&!ed[y])required.push_back(y);
 std::array<int,8> p={0,1,2,3,4,5,6,7};cs.clear();for(int y:required){Mask s;s.put(y/2);cs.push_back(s);}
 for(int x=0;x<256;x++)if(!__builtin_parity(x)){
  bool drop[8]={};bool cover=!sel[x];
  for(int i=0;i<8;i++){int y=x^(1<<i);if(ed[y]==0 ||(sel[x]&&ed[y]==1))drop[i]=true;}
  if(cover&&std::none_of(drop,drop+8,[](bool z){return z;})){Mask s;for(int i=0;i<8;i++)s.put((x^(1<<i))/2);cs.push_back(s);}
  for(int j=0;j<8;j++)if(drop[j]){Mask s;for(int i=0;i<8;i++)if(i!=j)s.put((x^(1<<i))/2);cs.push_back(s);}
 }
 unsigned long long passed=0;bool done=false;
 do{
  int lut[256]={};for(int i=0;i<8;i++)for(int x=0;x<(1<<i);x++)lut[x+(1<<i)]=lut[x]^(1<<p[i]);
  // Conditional rows are already enforced by cs. This cheap hole condition removes many translations early.
  std::vector<int> translations;
  if(defects.empty()){for(int t=1;t<256;t++)if(__builtin_parity(t))translations.push_back(t);}
  else{for(int e:E){int sh=lut[defects[0]]^e;if(!__builtin_parity(sh))return 3;translations.push_back(sh);}}
  for(int t:translations){
   bool ok=true;for(int v:defects)if(!sel[lut[v]^t]){ok=false;break;}if(!ok)continue;
   Mask R;for(int x:O)R.put((lut[x]^t)/2);
   for(Mask S:cs)if(!S.meets(R)){ok=false;break;}if(!ok)continue;
   ++passed;printf("witness");for(int v:E)printf(" %d",v);for(int v:O)printf(" %d",lut[v]^t);printf("\n");done=true;break;
  }
  if(done)break;
 }while(std::next_permutation(p.begin(),p.end()));
 printf("pair %d %d %llu\n",k,m,passed);fflush(stdout);
 }
}
