#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

struct Edge{
    int u,v,w;
};

vector<pair<int,int>> adj[N];

Edge edges[N];

int parent[N];
int depth[N];
int heavy[N];
int head[N];
int pos[N];
int sz[N];

int val[N];

int cur_pos=0;

struct SegTree{

    int tree[4*N];

    void build(int node,int l,int r,vector<int>&arr){

        if(l==r){
            tree[node]=arr[l];
            return;
        }

        int mid=(l+r)/2;

        build(node*2,l,mid,arr);
        build(node*2+1,mid+1,r,arr);

        tree[node]=max(tree[node*2],tree[node*2+1]);
    }

    void update(int node,int l,int r,int idx,int v){

        if(l==r){
            tree[node]=v;
            return;
        }

        int mid=(l+r)/2;

        if(idx<=mid)
            update(node*2,l,mid,idx,v);
        else
            update(node*2+1,mid+1,r,idx,v);

        tree[node]=max(tree[node*2],tree[node*2+1]);
    }

    int query(int node,int l,int r,int ql,int qr){

        if(qr<l || r<ql)
            return 0;

        if(ql<=l && r<=qr)
            return tree[node];

        int mid=(l+r)/2;

        return max(
            query(node*2,l,mid,ql,qr),
            query(node*2+1,mid+1,r,ql,qr)
        );
    }

}seg;

void dfs(int u,int p){

    parent[u]=p;

    sz[u]=1;
    
    heavy[u]=-1;

    int mx=0;

    for(auto [v,w]:adj[u]){

        if(v==p) continue;

        depth[v]=depth[u]+1;

        val[v]=w;

        dfs(v,u);

        sz[u]+=sz[v];

        if(sz[v]>mx){

            mx=sz[v];
            heavy[u]=v;
        }
    }
}

void decompose(int u,int h){
    
    head[u]=h;
    
    pos[u]=cur_pos++;

    if(heavy[u]!=-1)
        decompose(heavy[u],h);

    for(auto [v,w]:adj[u]){

        if(v==parent[u] || v==heavy[u])
            continue;

        decompose(v,v);
    }
}

int query_path(int u,int v){

    int ans=0;

    while(head[u]!=head[v]){

        if(depth[head[u]] < depth[head[v]])
            swap(u,v);

        ans=max(ans,
            seg.query(
                1,0,cur_pos-1,
                pos[head[u]],
                pos[u]
            )
        );

        u=parent[head[u]];
    }

    if(depth[u]>depth[v])
        swap(u,v);

    if(pos[u]+1<=pos[v]){

        ans=max(ans,
            seg.query(
                1,0,cur_pos-1,
                pos[u]+1,
                pos[v]
            )
        );
    }
    
    return ans;
}

int main(){

    int n;
    cin>>n;

    for(int i=1;i<n;i++){

        int u,v,w;
        cin>>u>>v>>w;

        edges[i]={u,v,w};

        adj[u].push_back({v,w});
        adj[v].push_back({u,w});
    }

    depth[1]=0;

    dfs(1,0);

    decompose(1,1);

    vector<int> arr(n);

    for(int i=1;i<=n;i++){

        arr[pos[i]]=val[i];
    }

    seg.build(1,0,n-1,arr);

    int q;
    cin>>q;

    while(q--){

        string type;
        cin>>type;

        if(type=="MAX"){

            int u,v;
            cin>>u>>v;

            cout<<query_path(u,v)<<endl;
        }

        else{

            int id,w;
            cin>>id>>w;  

            int u=edges[id].u;
            int v=edges[id].v;

            if(depth[u]>depth[v])
                swap(u,v);

            seg.update(
                1,0,cur_pos-1,
                pos[v],
                w
            );
        }
    }
}