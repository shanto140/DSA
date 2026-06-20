#include <bits/stdc++.h>
using namespace std;
#define    ll              long long
#define    endl            "\n"
#define    fast_io         ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL);
#define    pb              push_back
using      vl=vector<ll>;
#define    asort(v)        sort(v.begin(),v.end())
#define    dsort(v)        sort(v.rbegin(),v.rend())
#define    pll             pair<ll,ll>
#define    vpl             vector<pll> 
#define    c1            __builtin_popcountll

const ll mx=1e9;
vl adj[mx],TransposAdj[mx],vis(mx,0);



void dfs(ll node ,stack<ll>&topoLogicalSort){

       vis[node]=1;

       for(auto &child:adj[node]){
        if(!vis[child]) dfs(child,topoLogicalSort);
       }

      topoLogicalSort.push(node);
}


void  SCC(ll node, vl &comp){

  comp.pb(node);
  vis[node]=1;
  for(auto &child:TransposAdj[node]){
     if(!vis[child])SCC(child,comp);
  }

}


int main(){

    fast_io;
    
   ll t;
   cin>>t;
   while(t--){


    ll n,m;
    cin>>n>>m;

    for(ll i=1;i<=n;i++){
        adj[i].clear();
        TransposAdj[i].clear();
        vis[i]=0;
    }
    
    
    ll u,v;
    for(ll i=0;i<m;i++){
      cin>>u>>v;
      adj[u].pb(v);
    }

   
   stack<ll>topoLogicalSort;
   
   for(ll i=1;i<=n;i++){
    if(!vis[i]) dfs(i,topoLogicalSort);
   }


// graph direction reversing
for(ll i=1;i<=n;i++){
  for(auto &child:adj[i]) TransposAdj[child].pb(i);
}

fill(vis.begin(),vis.end(),0);

// ssc contain all strongly connected component mean in these component all node are visitable by all node 
vector<vl>scc;


vl node_in_which_component(n+1);
ll com_number=0;


// finding all component 
while(! topoLogicalSort.empty()){

  ll nd= topoLogicalSort.top();
  topoLogicalSort.pop();

  if(!vis[nd]){

    vl comp;
    SCC(nd,comp);
    scc.pb(comp);
    
    for(auto &nd:comp) node_in_which_component[nd]=com_number;
    com_number++;
  }

}


/*


if(scc.size()==1){
  cout<<"YES"<<endl;
  return 0;
}
cout<<"NO"<<endl;

// here code about finding two node a,b such that b unvisitable by a

set<pll>st;

for(ll i=1;i<=n;i++){
  for(auto &child:adj[i]){
    if(node_in_which_component[i]!=node_in_which_component[child]) st.insert({node_in_which_component[i],node_in_which_component[child]});
  }
}

if(st.empty()){
cout<<scc[0][0]<<" "<<scc[1][0]<<endl;
return 0;
}


 ll sz=scc.size();
 vl ind(sz,0),outd(sz,0);
 
 for(auto &[u,v]:st){
  ind[v]++;
  outd[u]++;
 }

 ll a=0,b=1;
 for(ll i=0;i<sz;i++){
  if(outd[i]==0) a=i;
  if(ind[i]==0) b=i;
 }

 cout<<scc[a][0]<<" "<<scc[b][0]<<endl;

 */


   }

    return 0;
}

   
 