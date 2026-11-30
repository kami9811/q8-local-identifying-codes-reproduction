// Independent Hamming-isometry canonicalization. No graph libraries.
#include <array>
#include <algorithm>
#include <cstdint>
#include <vector>
#include <map>
#include <string>
#include <cstring>
using namespace std;
struct Root{
 int n,k;vector<int>V,M,order,groups;vector<int>fingerprint;
 Root(int nn,int kk,const int* vals,int anchor):n(nn),k(kk){
  for(int j=0;j<k;j++)V.push_back(vals[j]^anchor);
  vector<pair<vector<int>,int>>cols;for(int i=0;i<n;i++){
   vector<int>h(n+1);
   for(int v:V)if(v>>i&1)h[__builtin_popcount((unsigned)v)]++;
   cols.push_back({h,i});
  }sort(cols.begin(),cols.end());groups.push_back(0);
  for(int i=0;i<n;i++){
   order.push_back(cols[i].second);
   fingerprint.insert(fingerprint.end(),cols[i].first.begin(),cols[i].first.end());
   if(i>0&&cols[i].first!=cols[i-1].first)groups.push_back(i);
  }groups.push_back(n);
 }
 void visit(int k0,vector<int>&best,long long &hits,long long&tot){
  if(k0+1==(int)groups.size()){
   tot++;int trans[10];for(int i=0;i<n;i++)trans[order[i]]=1<<i;
   vector<int>w;w.reserve(k);
   for(int v:V){int z=0;for(int x=v;x;x&=x-1)z|=trans[__builtin_ctz((unsigned)x)];w.push_back(z);}
   sort(w.begin(),w.end());
   if(best.empty()||w<best){best=w;hits=1;}else if(w==best)hits++;
   return;
  }
  auto l=order.begin()+groups[k0],r=order.begin()+groups[k0+1];
  do{visit(k0+1,best,hits,tot);}while(next_permutation(l,r));
 }
};
extern "C" long long slowcanon(int n,int k,const int* vals,int*out,long long*tot){
 vector<Root>S;vector<int>fp;
 for(int j=0;j<k;j++){Root r(n,k,vals,vals[j]);if(fp.empty()||r.fingerprint<fp)fp=r.fingerprint;S.push_back(r);}
 vector<int>best;*tot=0;long long count=0;
 for(auto&r:S)if(r.fingerprint==fp)r.visit(0,best,count,*tot);
 copy(best.begin(),best.end(),out);return count;
}

