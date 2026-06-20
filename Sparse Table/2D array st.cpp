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

ll n,m;
static int sp[505][505][9][9];
       
void build(){

     vector<vector<int>> a(n, vector<int>(m));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                cin >> a[i][j];

        int lgn = log2(n) , lgm=log2(m);

        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                sp[i][j][0][0] = a[i][j];

        for (int ky = 1; ky <= lgm; ky++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j + (1 << ky) <= m; j++) {
                    sp[i][j][0][ky] = max(sp[i][j][0][ky - 1],
                          sp[i][j + (1 << (ky - 1))][0][ky - 1]);
                }
            }
        }

        for (int kx = 1; kx <= lgn; kx++) {
            for (int ky = 0; ky <= lgm; ky++) {
                for (int i = 0; i + (1 << kx) <= n; i++) {
                    for (int j = 0; j + (1 << ky) <= m; j++) {
                        sp[i][j][kx][ky] = max(sp[i][j][kx - 1][ky],
                                sp[i + (1 << (kx - 1))][j][kx - 1][ky]);
                    }
                }
            }
        }
}

// query rectangle with top-left (x, y)
// height = l, width = r
ll query(ll x,ll y,ll l,ll r){ 
   x--,y--;        
   ll kx=log2(l) , ky=log2(r);
   int m1 = sp[x][y][kx][ky];
   int m2 = sp[x + l - (1 << kx)][y][kx][ky];
   int m3 = sp[x][y + r - (1 << ky)][kx][ky];
   int m4 = sp[x + l - (1 << kx)][y + r - (1 << ky)][kx][ky];

   return max({m1, m2, m3, m4});
}

int main(){
  ll t;
  cin>>t;
  while(t--){
    ll q;
    cin>>n>>m>>q;
    build();
    
    while(q--){
      ll x,y,l,r;
      cin>>x>>y>>l>>r;
      ll ans=query(x,y,l,r);
      cout<<ans<<" ";
    }
    cout<<endl;
  }
}