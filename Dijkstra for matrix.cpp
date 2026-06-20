#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define endl "\n"
#define fast_io                     \
  ios_base::sync_with_stdio(false); \
  cin.tie(NULL);                    \
  cout.tie(NULL);
#define pb push_back
using vi = vector<ll>;
#define asort(v) sort(v.begin(), v.end())
#define dsort(v) sort(v.rbegin(), v.rend())
#define pii pair<ll, ll>
#define vpi vector<pii>
#define c1 __builtin_popcountll
#define sof(a) a.size()
const ll mx = 1000;
const ll inf = 1e9;

vector<vi> mat(mx, vi(mx)), vis(mx, vi(mx, 0)), dist(mx, vi(mx, inf));
vpi di = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
ll n, m;

void dijkstra(ll X, ll Y)
{

  set<pair<ll, pii>> st;

  st.insert({mat[X][Y], {X, Y}});

  while (!st.empty())
  {

    auto [cst, in] = *st.begin();
    st.erase(st.begin());

    ll x = in.first, y = in.second;
    if (vis[x][y])
      continue;
      
    vis[x][y] = 1;

    for (ll i = 0; i < 4; i++)
    {
      ll l = x + di[i].first, r = y + di[i].second;
      if (l >= 0 && l < n && r >= 0 && r < m && !vis[l][r] && cst + mat[l][r] < dist[l][r])
      {
        dist[l][r] = cst + mat[l][r];
        st.insert({dist[l][r], {l, r}});
      }
    }
  }
}

int main()
{
  fast_io;

  ll t;
  cin >> t;

  while (t--)
  {

    cin >> n >> m;

    for (ll i = 0; i < n; i++)
    {
      fill(vis[i].begin(), vis[i].end(), 0);
      fill(dist[i].begin(), dist[i].end(), inf);
    }

    for (ll i = 0; i < n; i++)
    {
      for (ll j = 0; j < m; j++)
        cin >> mat[i][j];
    }

    dist[0][0] = mat[0][0];
    dijkstra(0, 0);

    cout << dist[n - 1][m - 1] << endl;
  }

  return 0;
}