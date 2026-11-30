#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <set>
#include <tuple>
#include <vector>
using namespace std;
using U=uint64_t;
using Pair=array<U,2>;
using Bits=vector<U>;
int main(int argc,char**argv){
    bool all=(argc>=3);
    ifstream in(argv[1]);
    int ne,no;in>>ne>>no;
    vector<vector<int>> E(ne),O(no);
    for(auto *group:{&E,&O})for(auto& D:*group){int k;in>>k;D.resize(k);for(auto&v:D)in>>v;}
    int blocks=(no+63)/64;
    vector<vector<Bits>> allow(128,vector<Bits>(256,Bits(blocks)));
    for(int i=0;i<128;i++){
        int x=(i<<1)|__builtin_parity(i); // even lift of seven bits
        for(int l=0;l<no;l++){
          int dir=0,count=0;for(int b:O[l]){int d=x^b^1;if(__builtin_popcount(d)==1){dir=d;count++;}}
          for(int m=0;m<256;m++)if(count!=1||!(dir&m))allow[i][m][l>>6]|=U(1)<<(l&63);
        }
    }
    array<int,8> p={0,1,2,3,4,5,6,7};long long scanned=0;
    for(int h=0;h<ne;h++){
      const auto&A=E[h];vector<int>deg(256);for(int x:A)for(int j=0;j<8;j++)deg[x^(1<<j)]++;
      vector<int>M;vector<array<int,9>> H;
      for(int x:A){int m=0;array<int,9> sig={};for(int y:A)sig[__builtin_popcount(x^y)]++;
        for(int j=0;j<8;j++)if(deg[x^(1<<j)]==1)m|=1<<j;M.push_back(m);H.push_back(sig);}
      vector<int> anchors;int freq=1000;array<int,9> target={};
      for(auto q:H){int f=count(H.begin(),H.end(),q);if(make_pair(f,q)<make_pair(freq,target)){freq=f;target=q;}}
      for(int j=0;j<(int)A.size();j++)if(H[j]==target)anchors.push_back(j);
      set<Pair> seen;int hit=0;
      do{
        int lut[256]={};for(int i=0;i<8;i++)for(int t=0;t<(1<<i);t++)lut[t+(1<<i)]=lut[t]^(1<<p[i]);
        Pair key={~U(0),~U(0)};for(int a:anchors){Pair cur={};for(int v:A){int pos=lut[A[a]^v]>>1;cur[pos>>6]|=U(1)<<(pos&63);}key=min(key,cur);}
        if(!seen.insert(key).second)continue;
        vector<pair<int,int>> rows;
        for(int j=0;j<(int)A.size();j++)rows.emplace_back(lut[A[j]]>>1,lut[M[j]]);
        sort(rows.begin(),rows.end(),[](auto a,auto b){return __builtin_popcount(a.second)>__builtin_popcount(b.second);});
        scanned+=128;
        for(int shift=0;shift<128;shift++){
          for(int z=0;z<blocks;z++){
            U alive=~U(0);
            for(auto [x,m]:rows){alive &= allow[x^shift][m][z];if(!alive)break;}
            while(alive){
              int id=z*64+__builtin_ctzll(alive),t=(shift<<1)|__builtin_parity(shift);
              cout<<"FOUND E ";for(int x:A)cout<<(lut[x]^t)<<' ';cout<<" O ";for(int x:O[id])cout<<(x^1)<<' ';cout<<'\n'; if(!all)return 0; hit++;alive&=alive-1;
            }
          }
        }
      }while(next_permutation(p.begin(),p.end()));
      printf("completed half %d/%d orientation classes %zu cumulative transformed sets %lld\n",h+1,ne,seen.size(),scanned);fflush(stdout);
    }
    printf("COMPLETE %d x %d across %lld half transformations.\n",ne,no,scanned);
}
