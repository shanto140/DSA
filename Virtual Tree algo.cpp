#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000 + 5;
const int LOG = 20;

vector<int> tree[MAXN];        
vector<int> vtree[MAXN];       

int up[MAXN][LOG];
int depth[MAXN];
int tin[MAXN], tout[MAXN], timer = 0;

bool isImportant[MAXN];
                        
void dfs(int u, int p) {
    tin[u] = ++timer;
    up[u][0] = p;

    for (int i = 1; i < LOG; i++)  up[u][i] = up[up[u][i - 1]][i - 1];

    for (int v : tree[u]) {
        if (v == p) continue;
        depth[v] = depth[u] + 1;
        dfs(v, u);
    }

    tout[u] = timer;
}

bool isAncestor(int u, int v) {
    return tin[u] <= tin[v] && tout[v] <= tout[u];
}

int kth_ancestor(int u, int k)
{
    for (int i = 0; i < LOG; i++)
    {
        if (k & (1LL << i))
        {
            u = up[u][i];
            if (u == -1) break;
        }
    }
    return u;
}

int lca(int u, int v)
{
    if (depth[u] < depth[v]) swap(u, v);

   
    int diff = depth[u] - depth[v];
    u = kth_ancestor(u, diff);

    if (u == v) return u;

    for (int i = LOG-1; i >= 0; i--)
    {
        if (up[u][i] != up[v][i]) 
        {
            u = up[u][i];
            v = up[v][i];
        }
    }

    return up[u][0]; 
}


vector<int> buildVirtualTree(vector<int> nodes) {

    sort(nodes.begin(), nodes.end(), [](int a, int b) {
        return tin[a] < tin[b];
    });

    int k = nodes.size();
    for (int i = 0; i < k - 1; i++) {
        int l = lca(nodes[i], nodes[i + 1]);
        nodes.push_back(l);
    }

    sort(nodes.begin(), nodes.end());
    nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());


    sort(nodes.begin(), nodes.end(), [](int a, int b) {
        return tin[a] < tin[b];
    });

    stack<int> st;
    st.push(nodes[0]);

    for (int i = 1; i < nodes.size(); i++) {
        int current = nodes[i];

        while (!isAncestor(st.top(), current)) st.pop();

        int parent = st.top();

        vtree[parent].push_back(current);
        st.push(current);
    }

    return nodes;
}



int answer;

int solveVT(int u) {

    int importantSubtrees = 0;

    for (int v : vtree[u]) {

        int childResult = solveVT(v);

        if (childResult > 0) importantSubtrees++;
    }

    if (isImportant[u]) {
        answer += importantSubtrees;  
        return 1;
    }

    if (importantSubtrees > 1) {
        answer++;
        return 0;
    }

    return importantSubtrees;
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    #ifndef ONLINE_JUDGE
      freopen("input.txt", "r", stdin);
      freopen("output.txt", "w", stdout);
    #endif

    int n;
    cin >> n;

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }

    dfs(1, 0);

    int q;
    cin >> q;

    while (q--) {

        int k;
        cin >> k;

        vector<int> importantNodes(k);

        for (int i = 0; i < k; i++) {
            cin >> importantNodes[i];
            isImportant[importantNodes[i]] = true;
        }
        
        bool valid = true;

        for (int u : importantNodes) {
            if (isImportant[up[u][0]]) {
                valid = false;
                break;
            }
        }

        answer = 0;
        vector<int> usedNodes;

        if (valid) {
            usedNodes = buildVirtualTree(importantNodes);
            solveVT(usedNodes[0]);
        } else {
            answer = -1;
        }

        cout << answer << "\n";

      
        for (int u : usedNodes) vtree[u].clear();
        for (int u : importantNodes) isImportant[u] = false;
    }

    return 0;
}
