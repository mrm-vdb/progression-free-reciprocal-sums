#include <cassert>
#include <array>
#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <set>
#include <sstream>
#include <fstream>
#include <chrono>
#include <cstdint>
#include <bit>
using namespace std;
using i64=long long;
constexpr int B=55;
const int digits[]={0,1,2,4,5,9,10,11,14,16,17,18,21,24,30,37,39,41,42,45,47};
bool S[B],R[B];
vector<i64>X,U;
void need(bool t,const string&what){if(!t){cerr<<"FAIL "<<what<<"\n";exit(2);}}
vector<i64> parse(ifstream&in){
  string line;getline(in,line);istringstream f(line);vector<i64>a;
  for(i64 x;f>>x;)a.push_back(x);
  need(f.eof()&&!a.empty(),"parse");sort(a.begin(),a.end());
  need(a.front()>0&&a.back()<=200000000000LL&&adjacent_find(a.begin(),a.end())==a.end(),"range or duplicate");
  return a;
}
bool valid(i64 y){
  while(y && S[y%B]){
    if(y>=U.front()&&y<=U.back()&&binary_search(U.begin(),U.end(),y))return false;
    y/=B;
  }
  return !y||binary_search(X.begin(),X.end(),y);
}
struct Node{int edge[55]={};};
vector<Node>V;
uint64_t allowDigit[7][B];
unsigned long long calls=0,steps=0;
i64 x;
int j,t[3];
void visit(i64 d,i64 power,int a,int b,int c){
   ++calls;
   if(d*j>x)return;
   if(power*j>x){
     if(!d)return;
     ++steps;
     if(valid(x+t[0]*d)&&valid(x+t[1]*d)&&valid(x+t[2]*d)){
        cerr<<"FAIL AP "<<x-j*d<<" "<<d<<" at root "<<x<<"\n";exit(3);
     }
     return;
   }
   int q[3]={int((x+t[0]*d)/power%B),int((x+t[1]*d)/power%B),int((x+t[2]*d)/power%B)};
   int cur[3]={a,b,c};
   uint64_t mask=(1ULL<<55)-1;
   for(int i=0;i<3;i++)if(cur[i]==0)mask &=allowDigit[t[i]+3][q[i]];
   while(mask){
      int digit=countr_zero(mask);mask&=mask-1;
      i64 d2=d+digit*power;if(d2*j>x)break;
      int to[3],i=0;
      for(;i<3;i++){
         int w=(q[i]+t[i]*digit+3*B)%B;
         if(cur[i]==0 && S[w])to[i]=0;
         else if((to[i]=V[cur[i]].edge[w])==0)break;
      }
      if(i==3)visit(d2,power*B,to[0],to[1],to[2]);
   }
}
int main(int argc,char**argv){
 need(argc==2,"pass a certificate path");
 auto start=chrono::steady_clock::now();
 ifstream in(argv[1]);X=parse(in);U=parse(in);
 for(int i:digits)S[i]=1;
 for(auto u:U){
    for(auto y=u;y;y/=55){need(S[y%B],"deletion outside K");need(y==u||!binary_search(U.begin(),U.end(),y),"nested deletion");}
 }
 need(X.size()<450000,"size for verifier");
 V.reserve(1+8*X.size());V.emplace_back();
 for(auto r:X){
    need(!S[r%B],"root in S residue");R[r%B]=1;
    int a=0;
    i64 z=r;for(int level=0;level<8;level++,z/=B){
       int b=V[a].edge[z%B];
       if(!b){b=V.size();V.emplace_back();V[a].edge[z%B]=b;}a=b;
    }
 }
 for(int d=1;d<B;d++)for(int r=0;r<B;r++)if(S[r]||R[r]){
   need(!S[(r+d)%B]||!S[(r+2*d)%B]||!S[(r+3*d)%B],"modular descent condition");
 }
 for(int m=-3;m<=3;m++)for(int q=0;q<B;q++)for(int z=0;z<B;z++){
   int u=(q+m*z+3*B)%B;
   if(R[u]||S[u])allowDigit[m+3][q]|=1ULL<<z;
 }
 for(auto root:X){
   x=root;
   for(j=1;j<=3;j++){
     int r=0;for(int i=0;i<4;i++)if(i!=j)t[r++]=i-j;
     visit(0,1,0,0,0);
   }
 }
 cout<<"4-AP-free by descent. X="<<X.size()<<" U="<<U.size()<<" N="<<3*X.back()<<" nodes="<<V.size()<<" visits="<<calls<<" steps="<<steps<<" seconds="<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<"\n";
}

