#include <bits/stdc++.h>
using namespace std;
#define    ll           long long
#define    endl         "\n"
#define    fast_io      ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL);
#define    pb           push_back
using    vl=vector<ll>;
#define    asort(v)     sort(v.begin(),v.end())
#define    dsort(v)     sort(v.rbegin(),v.rend())
#define    pll          pair<ll,ll>
#define    vpl          vector<pii> 
#define    c1        __builtin_popcountll
#define sof(a) a.size()


void builtSegmentTree(ll in,ll l,ll r,vector<ll>&segment,vector<ll>&v){

   if(l==r){
      segment[in]=v[l];
      return ;
   }

   
   ll mid=(l+r)/2;
   builtSegmentTree( 2*in+1 , l, mid , segment , v );
   builtSegmentTree( 2*in+2 , mid+1 , r , segment , v );


   segment[in] = segment[2*in+1] + segment[2*in+2];

}


void update(ll in,ll l,ll r,ll i,ll e,vector<ll>&segment,vector<ll>&lazy,ll val){


if(lazy[in]!=0){

segment[in]+=lazy[in]*(r-l+1);

if(l!=r){

 lazy[2*in+1]+=lazy[in];
 lazy[2*in +2]+=lazy[in];

}

lazy[in]=0;

}


if(l>=i && r<=e){

  segment[in]+=(r-l+1)*val;
  
  if(l!=r){
    lazy[2*in+1]+=val;
    lazy[2*in +2]+=val;

  }

  return;

}


if(r<i || l>e) return;


ll mid=(l+r)/2;
update(2*in+1,l,mid,i,e,segment,lazy,val);
update(2*in+2,mid+1,r,i,e,segment,lazy,val);

segment[in]=segment[2*in+1]+segment[2*in+2];


}



ll query(ll in,ll l,ll r,ll i,ll e,vector<ll>&segment){
  
  if(l>=i && r<=e){
    return segment[in];
  }

  if(r<i || l>e) return 0;

  ll mid=(l+r)/2;
  return query(2*in+1,l,mid,i,e,segment)+query(2*in+2,mid+1,r,i,e,segment);
}



int main() {
  fast_io;

  ll n;
  cin>>n;
  vector<ll>v(n),segment(4*n),lazy(4*n,0);

  for(auto &d:v) cin>>d;
  builtSegmentTree(0,0,n-1,segment,v);
  
   ll q;
   cin>>q;

    while(q--){
    ll l,r,val;

    cin>>l>>r>>val;

   ll sum=query(0,0,n-1,l-1,r-1,segment);
   cout<<"range sum before updating : "<<sum<<endl;

   update(0,0,n-1,l-1,r-1,segment,lazy,val);
   sum=query(0,0,n-1,l-1,r-1,segment);
   cout<<"range sum after updating : "<<sum<<endl;
    
   }
  return 0;
}
