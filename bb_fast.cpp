#include <bits/stdc++.h>
using namespace std;
int n,D,bestS;
long long nodes=0,leaves=0,pruned=0;
int lo[16],hi[16],nlo,nhi;
int bestA[16]; bool haveBest=false;
unsigned long long diffMask[4];
inline bool testBit(int d){return (diffMask[d>>6]>>(d&63))&1ULL;}
inline void setBit(int d,bool v){if(v)diffMask[d>>6]|=1ULL<<(d&63);else diffMask[d>>6]&=~(1ULL<<(d&63));}
inline long long balanced(long long gaps,long long total){
 long long q=total/gaps,r=total%gaps;
 return (gaps-r)*q*q+r*(q+1)*(q+1);
}
long long lowerBound(){
 int p=lo[nlo-1]; int q=hi[nhi-1]; int t=n*(n+1)/2;
 int lowSums[128],highSums[128];int nl=0,nh=0;
 for(int i=0;i<nlo;i++)for(int j=i;j<nlo;j++){int s=lo[i]+lo[j];if(s<=p)lowSums[nl++]=s;}
 for(int i=0;i<nhi;i++)for(int j=i;j<nhi;j++){int s=hi[i]+hi[j];if(s>D+q)highSums[nh++]=s;}
 sort(lowSums,lowSums+nl); sort(highSums,highSums+nh);
 if(nh==0||highSums[nh-1]!=2*D)highSums[nh++]=2*D;
 long long C=0;
 for(int i=1;i<nl;i++){long long g=lowSums[i]-lowSums[i-1];C+=g*g;}
 for(int i=1;i<nh;i++){long long g=highSums[i]-highSums[i-1];C+=g*g;}
 int middle=t-nl-nh;
 long long len=(long long)highSums[0]-lowSums[nl-1];
 return C+balanced(middle+1,len);
}
bool tryPlace(int x){
 int ds[32],m=0;
 for(int i=0;i<nlo;i++){int d=abs(x-lo[i]);if(testBit(d))return false;ds[m++]=d;}
 for(int i=0;i<nhi;i++){int d=abs(x-hi[i]);if(testBit(d))return false;ds[m++]=d;}
 sort(ds,ds+m);
 for(int i=1;i<m;i++)if(ds[i]==ds[i-1])return false;
 return true;
}
void setDiffs(int x,bool v){
 for(int i=0;i<nlo;i++)setBit(abs(x-lo[i]),v);
 for(int i=0;i<nhi;i++)setBit(abs(x-hi[i]),v);
}
void dfs(){
 nodes++;
 int placed=nlo+nhi;
 if(placed==n){
   leaves++;
   int a[16],m=0;
   for(int i=0;i<nlo;i++)a[m++]=lo[i];
   for(int i=nhi-1;i>=0;i--)a[m++]=hi[i];
   sort(a,a+n);
   if(a[1]-a[0]>a[n-1]-a[n-2])return;
   int s[128],ns=0;
   for(int i=0;i<n;i++)for(int j=i;j<n;j++)s[ns++]=a[i]+a[j];
   sort(s,s+ns);int S=0;
   for(int i=1;i<ns;i++){int g=s[i]-s[i-1];S+=g*g;}
   if(S<bestS){bestS=S;haveBest=true;memcpy(bestA,a,sizeof(int)*n);
     cout<<"new best S="<<S<<" D="<<D<<" A=";for(int i=0;i<n;i++)cout<<a[i]<<" ";cout<<" nodes="<<nodes<<"\n";cout.flush();}
   return;
 }
 if(lowerBound()>=bestS){pruned++;return;}
 int rem=n-placed;
 if(nlo<=nhi){
   for(int x=lo[nlo-1]+1;x<=hi[nhi-1]-rem;x++){
     if(!tryPlace(x))continue;
     setDiffs(x,true);lo[nlo++]=x;dfs();nlo--;setDiffs(x,false);
   }
 }else{
   for(int x=hi[nhi-1]-1;x>=lo[nlo-1]+rem;x--){
     if(nhi==1&&D-x<lo[1]-lo[0])continue;
     if(!tryPlace(x))continue;
     setDiffs(x,true);hi[nhi++]=x;dfs();nhi--;setDiffs(x,false);
   }
 }
}
int main(int argc,char**argv){
 n=atoi(argv[1]);int Dmin=atoi(argv[2]);int Dmax=atoi(argv[3]);bestS=atoi(argv[4]);
 auto t0=chrono::steady_clock::now();
 for(D=Dmin;D<=Dmax;D++){
   lo[0]=0;nlo=1;hi[0]=D;nhi=1;memset(diffMask,0,sizeof(diffMask));setBit(D,true);
   long long n0=nodes;dfs();
   double sec=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
   cout<<"D="<<D<<" done nodes="<<nodes-n0<<" cum="<<nodes<<" bestS="<<bestS<<" sec="<<sec<<"\n";cout.flush();
 }
 double sec=chrono::duration<double>(chrono::steady_clock::now()-t0).count();
 cout<<"DONE n="<<n<<" bestS="<<bestS<<" A=";
 if(haveBest)for(int i=0;i<n;i++)cout<<bestA[i]<<" ";
 cout<<" nodes="<<nodes<<" leaves="<<leaves<<" pruned="<<pruned<<" sec="<<sec<<"\n";
}
