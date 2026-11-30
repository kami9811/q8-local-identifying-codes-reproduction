#include <algorithm>
#include <array>
#include <bitset>
#include <iostream>
#include <vector>
using namespace std;
int main() {
  vector<int> code(40);
  bitset<256> membership;
  for(int &v : code) {if (!(cin >> v) || v<0 || v>=256 || membership[v]) return 1; membership[v]=true;}
  array<bitset<256>,256> signatures;
  unsigned int covered=0,edges=0,isolates=0;
  for(int v=0;v<256;v++) {
    signatures[v][v]=membership[v];
    for(int k=0;k<8;k++){int u=v^(1<<k); signatures[v][u]=membership[u];}
    covered+=signatures[v].any();isolates+=membership[v] && signatures[v].count()==1;
  }
  for(int v=0;v<256;v++)for(int k=0;k<8;k++){int u=v^(1<<k);if(u>v && signatures[u]!=signatures[v])edges++;}
  array<int,8> pi={0,1,2,3,4,5,6,7}; unsigned int stabilizer=0;
  do {
    vector<int> image;
    for(int v: code){int u=0;for(int k=0;k<8;k++)if((v>>k)&1)u|=1<<pi[k];image.push_back(u);}
    for(int anchor: code){
      int t=anchor^image.front();
      if(all_of(image.begin(),image.end(),[&](int y){return membership[y^t];}))stabilizer++;
    }
  } while(next_permutation(pi.begin(),pi.end()));
  cout << covered << ' ' << edges << ' ' << isolates << ' ' << stabilizer << '\n';
  return covered!=256||edges!=1024;
}

