#include <iostream>
#include <vector>
#include <stack>
using namespace std;

bool containsCycle(int start, int n, vector<vector<int>> &adj, vector<bool> &visited)
{
    vector<int> parent(n+1, -1);
    stack<int> stack;
    stack.push(start);
    while (!stack.empty())
    {
        int node = stack.top();
        stack.pop();

        if (!visited[node])
        {
            visited[node] = true;
        }

        for (int neighbor : adj[node])
        {
            if (!visited[neighbor])
            {
                stack.push(neighbor);
                parent[neighbor] = node;
            }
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
        int nd,eg,u,v;
        cin >> nd>>eg;
        vector<vector<int>> adj(nd+1);
        vector<bool> visited(nd+1, false);

        for (int i = 0; i <eg; ++i)
        {
            cin>>u>>v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int cycle=0;

        // for disconnected graph
        for (int i = 1; i <= nd; ++i)
        {
            if (!visited[i]&&!adj[i].empty())
            {
                if (containsCycle(i, nd, adj, visited))
                   cycle++;
            }
        }
    }

    return 0;
}


//other process


/*

#include <iostream>
#include <vector>
#include <stack>
using namespace std;

bool containsCycle(int start, vector<vector<int>> &adj, vector<bool> &visited)
{
    stack<pair<int, int>> pr;
    // as the start node has no parent it supposed that parent is -1
    pr.push({start, -1});
    while (!pr.empty())
    {
        int node = pr.top().first;
        int parent = pr.top().second;
        pr.pop();
        
        if (!visited[node])
        {
            visited[node] = true;
        }

        for (int neighbor : adj[node])
        {
            if (!visited[neighbor])
            {
                pr.push({neighbor, node});
            }
            else if (neighbor != parent)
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
        int n,edge,u,v;
        cin >> n>>edge;
        vector<vector<int>> adj(n + 1);
        vector<bool> visited(n + 1, false);

        for (int i = 0; i < edge; ++i)
        {
            cin>>u>>v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int mn = 0, mx = 0;

        // if the gaph is disconnected 

        for (int i = 1; i <= n; ++i)
        {
            if (!visited[i])
            {
                mx++;
                if (containsCycle(i, adj, visited))
                    mn++;
            }
        }
        if (mn == mx)
            cout << mx << " " << mx << endl;
        else
            cout << mn + 1 << " " << mx << endl;
    }

    return 0;
}

*/