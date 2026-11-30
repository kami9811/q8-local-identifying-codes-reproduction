// Enumerate all rooted parity halves with an inclusion-minimal completion of size <=21.
// invocations: face_cases catalog partitions output min_iso max_iso
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
using U=__uint128_t;
U one(int x){return U(1)<<x;}
int count(U x){return __builtin_popcountll(uint64_t(x))+__builtin_popcountll(uint64_t(x>>64));}
int low(U x){return uint64_t(x)?__builtin_ctzll(uint64_t(x)):64+__builtin_ctzll(uint64_t(x>>64));}
U N[128],H[240],good[128],full,holes,red;
int lo,hi,idx=0,source=0,cap=21,old=0;
std::ofstream out;
unsigned long long faces=0,rooted=0,passed=0;
bool cancover(U S,int k){
 if(k<0)return false;if(!S)return true;if(!k)return false;if(count(S)<=k)return true;
 U ns=N[low(S)];
 while(ns){int z=low(ns);ns&=ns-1;if(cancover(S&~N[z],k-1))return true;}
 return false;
}
void consider(U p,U s,int k){
 ++rooted;
 if(old && (cancover(holes,old-k) || cancover(s,old-(40-k))))return;
 U ban=0,ss=s;
 while(ss){int x=low(ss);ss&=ss-1;ban|=N[x];}
 if(ban&holes)return;
 U min1=0,min2=0;
 for(int x=0;x<128;++x){
    if(s&one(x))continue;
    U f=N[x]&holes,a=N[x]&~(ban|holes);
    if(count(f)>=2||(f&good[x]))continue;
    if(!a)return;
    min1|=one(x);
    if(f || (a&good[x]))continue;
    if(count(a)==1)return;
    min2|=one(x);
 }
 for(U h:H)if(count(holes)+count(h&min1)+count(h&min2)>40-k)return;
 ++passed;
 out<<idx++<<" "<<k<<" "<<count(s)<<" "<<count(holes);
 for(U v=p;v;v&=v-1){int i=low(v);out<<" "<<2*i+__builtin_parity((unsigned)i);}
 for(U v=s;v;v&=v-1){int i=low(v);out<<" "<<2*i+__builtin_parity((unsigned)i);}
 for(U v=holes;v;v&=v-1){int i=low(v);out<<" "<<2*i+1-__builtin_parity((unsigned)i);}
 out<<" "<<int(cancover(s,cap-(40-k)))<<" "<<source<<"\n";
}
void face(U p,U dels,int k){
 holes=~U(0);red=p;
 for(U g=p;g;g&=g-1)holes&=~N[low(g)];
 if(count(holes)>hi||8*k<128-hi)return;
 ++faces;
 for(int i=0;i<128;++i)good[i]=N[i];
 for(int j=0;j<128;++j){
    U h=N[j]&p;
    if(count(h)>=2)continue;
    if(h){int x=low(h);red&=~h;good[x]&=~one(j);}
    else{U g=N[j];while(g){int x=low(g);g&=g-1;good[x]&=~one(j);}}
 }
 U r=red,z=r;
 for(;;){
   if(count(z)+count(holes)>=lo && count(z)+count(holes)<=hi)consider(p,z,k);
   if(!z)break;
   z=(z-1)&r;
 }
 // Each deleted word had its own private site in the parent. Descendants only
 // acquire more holes and a minimum completion never removes a redundant word.
 if(count(holes)==hi||8*(k-1)<128-hi)return;
 while(dels){U b=dels&-dels;dels^=b;face(p^b,dels,k-1);}
}
int main(int argc,char**argv){
 if(argc!=6 && argc!=8)return 2;
 std::ifstream cat(argv[1]),parts(argv[2]);out.open(argv[3]);lo=std::atoi(argv[4]);hi=std::atoi(argv[5]);
 if(!cat||!parts||!out)return 2;
 if(argc==8){cap=std::atoi(argv[6]);old=std::atoi(argv[7]);}
 for(int i=0;i<128;++i){int x=2*i+__builtin_parity((unsigned)i);for(int j=0;j<8;++j)N[i]|=one((x^(1<<j))/2);}
 for(auto &h:H)for(int j=0,x;j<16;++j){if(!(parts>>x))return 3;h|=one(x);}
 int k,flag,x;
 while(cat>>k>>flag){
    U p=0,dels=0;
    for(int j=0;j<k;++j){if(!(cat>>x))return 4;p|=one(x/2);}
    for(int y=0;y<128;++y){U v=N[y]&p;if(count(v)==1)dels|=v;}
    face(p,dels,k);++source;
 }
 std::cerr<<"source "<<source<<" faces "<<faces<<" rooted "<<rooted<<" passed "<<passed<<"\n";
}
