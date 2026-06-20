/*
bellman ford algorithm using for finding shortest path and detecting existance of negative weight cycle .
negative weight cycle means the sum of weight of cycle is negative.
if exist negative cycle then bellman ford algorithm can.t find shortest path/distance correctly

in this algorithm every edge are iterating (node-1) times.after iterating (node-1) time every edge, there will be no change in distance source node to other node.
if change distance then there exist negative weight cycle.

*/

#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define endl "\n"
#define fast_io                       \
    ios_base::sync_with_stdio(false); \
    cin.tie(NULL);                    \
    cout.tie(NULL);
#define pb push_back
#define N 1e5

vector<vector<pair<ll, ll>>> graph(N);
vector<ll> dist(N);
const ll inf = 1e9 + 5;




bool bellmanFord(ll node, ll edge){

    // Relax all edges V-1 times

    for (ll i = 1; i < node; i++){

        for (ll u = 1; u <= node; u++){
            
            if(dist[u]==inf)continue;

            for (auto child : graph[u]){

                ll v = child.second;
                ll weight = child.first;
                if (dist[u] != inf && dist[u] + weight < dist[v]){

                    dist[v] = dist[u] + weight;
                }
            }
        }
    }

    // Check for negative weight cycles
    for (ll u = 1; u <= node; u++){

        for (auto edge : graph[u]){
            
            ll v = edge.second;
            ll weight = edge.first;
            if (dist[u] != inf && dist[u] + weight < dist[v]) {
                return true; // Negative weight cycle found
            }
        }
    }

    return false;
}

int main()
{
    ll t;
    cin >> t;
    while (t--)
    {

        ll node, edge;

        cin >> node >> edge;


       for (ll i = 1; i <= node; i++){
            graph[i].clear();
            dist[i] = inf;
        }


        ll u, v, w;
        for (ll i = 1; i <= edge; i++){

            cin >> u >> v >> w;
            graph[u].pb({w, v});

            // if edge is bidirectional
            graph[v].pb({w, u});
        }

        int source;
        cin >> source;

        dist[source] = 0;

        ll isNegativeCycleHas = bellmanFord(node, edge);


        if (isNegativeCycleHas)
            cout << "here exist negative weight cycle so bellman ford algorithm can.t find shortest path correctly";

        else{
            for (ll i = 1; i <= node; i++) cout << dist[i] << " ";
            cout << endl;
        }
    }
    return 0;
}
