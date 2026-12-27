// 3D Chomp: every P-position in an A x B x C block. A position is A layers, each a staircase inside B x C, each fitting inside the one before.
// The positions are numbered so that every bite leads to a smaller number, so one pass in order is enough, with one bit each to remember the answers.
// Memory: one bit per position. OUTPUT.bin gets A*B bytes per P-position: the height of each column.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
using namespace std;typedef unsigned long long u;typedef unsigned char b;
int A,B,C,N;vector<vector<int>> S;            // staircases, smallest first
int main(int n,char**v){if(n<4){fprintf(stderr,"usage: %s A B C [OUTPUT.bin]\n",v[0]);return 2;}A=atoi(v[1]);B=atoi(v[2]);C=atoi(v[3]);
  if(A<1||B<1||C<1||A*B>64||C>255){fprintf(stderr,"that block is too big\n");return 2;}
  {vector<int> r(B,0);auto rec=[&](auto&&f,int i,int m)->void{if(i==B){S.push_back(r);return;}for(int x=0;x<=m;x++){r[i]=x;f(f,i+1,x);}};rec(rec,0,C);}
  auto sz=[](const vector<int>&a){int s=0;for(int x:a)s+=x;return s;};
  stable_sort(S.begin(),S.end(),[&](auto&x,auto&y){int a=sz(x),c=sz(y);return a!=c?a<c:x<y;});N=S.size();
  auto id=[&](const vector<int>&a){for(int i=0;i<N;i++)if(S[i]==a)return i;return -1;};
  // cut[q][m]: staircase q after biting m=(j,k); off[l][p][q]: how many chains come before q when the layer above is p and l layers are left
  vector<vector<int>> cut(N,vector<int>(B*C));for(int q=0;q<N;q++)for(int j=0;j<B;j++)for(int k=0;k<C;k++){auto a=S[q];for(int y=j;y<B;y++)a[y]=min(a[y],k);cut[q][j*C+k]=id(a);}
  vector<vector<b>> in(N,vector<b>(N));for(int p=0;p<N;p++)for(int q=0;q<N;q++){bool o=true;for(int y=0;y<B;y++)o&=S[q][y]<=S[p][y];in[p][q]=o;}
  vector<vector<u>> cnt(A+1,vector<u>(N,1));vector<vector<vector<u>>> off(A+1,vector<vector<u>>(N,vector<u>(N,0)));
  for(int l=1;l<=A;l++)for(int p=0;p<N;p++){u s=0;for(int q=0;q<N;q++)if(in[p][q]){off[l][p][q]=s;s+=cnt[l-1][q];}cnt[l][p]=s;}
  u tot=cnt[A][N-1];fprintf(stderr,"%llu positions, %d staircases\n",tot,N);
  vector<u> bits(tot/64+1);u P=0,at=0;auto t0=chrono::steady_clock::now();
  vector<int> r(A,0);vector<vector<int>> cells(N);for(int q=0;q<N;q++)for(int j=0;j<B;j++)for(int k=0;k<S[q][j];k++)cells[q].push_back(j*C+k);
  FILE*o=n>4?fopen(v[4],"wb"):0;
  auto solve=[&](){ // r is the position, at its number
    if(at==0)return;                                    // the empty block
    bool win=false;if(at==1){win=false;}
    else{u pre=0;int p=N-1;for(int i=0;i<A&&!win;i++){for(int m:cells[r[i]]){if(i==0&&m==0)continue;
          u k=pre;int pp=p;for(int l=i;l<A;l++){int q=cut[r[l]][m];k+=off[A-l][pp][q];pp=q;if(!q)break;}
          if(bits[k>>6]>>(k&63)&1){win=true;break;}}
        pre+=off[A-i][p][r[i]];p=r[i];if(!r[i])break;}}
    if(!win){bits[at>>6]|=1ull<<(at&63);P++;if(o){b z[64];int c=0;for(int i=0;i<A;i++)for(int y=0;y<B;y++)z[c++]=S[r[i]][y];fwrite(z,1,c,o);}}};
  auto go=[&](auto&&f,int i,int p)->void{for(int q=0;q<N;q++)if(in[p][q]){r[i]=q;if(i==A-1){solve();at++;}else f(f,i+1,q);}};
  go(go,0,N-1);
  printf("{\"block\":\"%dx%dx%d\",\"positions\":%llu,\"p_positions\":%llu,\"seconds\":%.2f}\n",A,B,C,tot,P,chrono::duration<double>(chrono::steady_clock::now()-t0).count());
  for(int a=1;a<=A;a++)for(int y=1;y<=B;y++)for(int c=1;c<=C;c++)if(a*y*c>1){vector<int> f(B,0);for(int i=0;i<y;i++)f[i]=c;int q=id(f);string s;
    for(int i=0;i<a;i++)for(int m:cells[q]){if(!i&&!m)continue;u k=0;int pp=N-1;for(int l=0;l<A;l++){int z=l>=a?0:l<i?q:cut[q][m];k+=off[A-l][pp][z];pp=z;}if(bits[k>>6]>>(k&63)&1){char w[40];sprintf(w," (%d,%d,%d)",i+1,m/C+1,m%C+1);s+=w;}}
    printf("%dx%dx%d%s\n",a,y,c,s.c_str());}
}
