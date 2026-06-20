#include <iostream>
#include <vector>
#include <queue>
using namespace std;

bool containsCycle(int start, int n, vector<vector<int>> &adj, vector<bool> &visited)
{
    vector<int> parent(n+1, -1);
    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty())
    {
        int node = q.front();
        q.pop();

        for (int neighbor : adj[node])
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;
                parent[neighbor] = node;
                q.push(neighbor);
            }
            // If visited and not the parent, then it's a cycle
            else if (parent[node] != neighbor)
            {
                return true;
            }
        }
    }

    return false;
}

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int nd, eg, u, v;
        cin >> nd >> eg;
        vector<vector<int>> adj(nd + 1);
        vector<bool> visited(nd + 1, false);

        for (int i = 0; i < eg; ++i)
        {
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int cycle = 0;

        // For disconnected graph
        for (int i = 1; i <= nd; ++i)
        {
            if (!visited[i] && !adj[i].empty())
            {
                if (containsCycle(i, nd, adj, visited))
                    cycle++;
            }
        }

        cout << cycle << endl;
    }

    return 0;
}
