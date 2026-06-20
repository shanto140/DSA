#include <bits/stdc++.h>
using namespace std;

#define    ll              long long
#define    endl            "\n"
#define    fast_io         ios_base::sync_with_stdio(false);cin.tie(NULL); cout.tie(NULL)
#define    pb              push_back
using      vl=vector<ll>;
#define    vvl             vector<vl>
#define    pll             pair<ll,ll>
#define    vpl             vector<pll> 

ll timer = 0;

void dfsBridge(ll node, ll parent, vvl &adj, vl &disc, vl &low, vector<pll> &bridges) {

    disc[node] = low[node] = ++timer;

    for(auto neighbor : adj[node]) {
        if(neighbor == parent) continue; 

        if(disc[neighbor] == 0) { 

            dfsBridge(neighbor, node, adj, disc, low, bridges);
            low[node] = min(low[node], low[neighbor]);

            if(low[neighbor] > disc[node]) {
                bridges.pb({node, neighbor});
            }

        } else { 
            low[node] = min(low[node], disc[neighbor]);
        }
    }
}

vpl findBridges(ll n, vvl &adj) {

    vl disc(n+1, 0) , low(n+1, 0);
    vpl bridges;

    for(ll i = 1; i <= n; i++) {
        if(disc[i] == 0)
            dfsBridge(i, -1, adj, disc, low, bridges);
    }
    return bridges;
}

int main() {
    fast_io;

    ll n, m;
    cin >> n >> m;
    vvl adj(n+1);

    for(ll i=0; i<m; i++){
        ll u,v; cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u); 
    }

    vpl bridges = findBridges(n, adj);

    cout << "Number of bridges: " << bridges.size() << endl;

    for(auto &e : bridges){
        cout << e.first << " " << e.second << endl;
    }

    return 0;
}
