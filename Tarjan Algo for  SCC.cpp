#include <bits/stdc++.h>
using namespace std;
 
#define    ll              long long
#define    endl            "\n"
#define    fast_io         ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL)
#define    pb              push_back
using      vl=vector<ll>;
#define    vvl             vector<vl>
#define    asort(v)        sort(v.begin(),v.end())
#define    dsort(v)        sort(v.rbegin(),v.rend())
#define    pll             pair<ll,ll>
#define    vpl             vector<pll> 
#define    rev(v)          reverse (v.begin(),v.end())
#define    upb(vec, val)   ((upper_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define    lwb(vec, val)   ((lower_bound((vec).begin(), (vec).end(), (val))) - (vec).begin())
#define    sl              set<ll> 
#define    spl             set<pll> 
#define    in              insert
#define    c1              __builtin_popcountll


ll timer = 0;

void tarjanDFS(ll node, vvl &adj, vl &disc, vl &low , vector<bool> &inStack , stack<ll> &st, vvl &SCC) {

    disc[node] = low[node] = ++timer;  

    st.push(node);
    inStack[node] = true;
    
    for(auto neighbor : adj[node]) {
        if(disc[neighbor] == 0) {  
            tarjanDFS(neighbor, adj, disc, low, inStack, st, SCC);
            low[node] = min(low[node], low[neighbor]);     
        } else if(inStack[neighbor]) {  
            low[node] = min(low[node], disc[neighbor]);
        }
    }
     
    if(low[node] == disc[node]) {
        vl currentSCC;
        while(true) {
            ll top = st.top(); st.pop();
            inStack[top] = false;
            currentSCC.pb(top);
            if(top == node) break;
        }
        SCC.pb(currentSCC);
    }
}

vvl findSCC(ll n, vvl &adj) {
    
    vl disc(n+1, 0), low(n+1, 0);
    vector<bool> inStack(n+1, false);
    stack<ll> st;
    vector<vl> SCCs;
    
    for(ll i = 1; i <= n; i++) {   
        if(disc[i] == 0) tarjanDFS(i, adj, disc, low, inStack, st, SCCs);
    }
    return SCCs;
}

int main() {
    fast_io;

    ll n, m;
    cin >> n >> m;
    vvl adj(n+1);
    for(ll i=0; i<m; i++){
        ll u,v; cin>>u>>v;
        adj[u].pb(v); 
    }

    vector<vl> SCCs = findSCC(n, adj);

    cout << "Number of SCCs: " << SCCs.size() << endl;
    for(auto &component : SCCs){
        for(auto node : component) cout << node << " ";
        cout << endl;
    }

    return 0;
}
