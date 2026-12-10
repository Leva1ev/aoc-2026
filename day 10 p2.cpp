#include <bits/stdc++.h>
#define int long long
using namespace std;
using ll = long long;
using ld = long double;
int inf = 2e9+1;
int i, j;
ll MOD = 998244353;
ll llinf = 1e18+1;
int B = 313;
const int pi = 3.14159265358979;
const int eps = 1e-9;
const auto npos = std::string::npos;

int d(vector<pair<int, int>>& p, vector<vector<int>>& s) {
    int mx = 0;
    for (auto [r, c]: p) mx=max(mx, s[r][c]);
    return mx;
}

int bfs(vector<string>& a) {
    int n = a.size(), m = a[0].size();
    map<vector<pair<int, int>>, int> seen;
    vector<pair<int, int>> loc;
    vector<vector<int>> s(n+1, vector<int>(m+1, inf));
    deque<pair<int, pair<int, int>>> sq;
    for (i=1;i<n-1;i++) {
        for (j=1;j<m-1;j++) {
            if (a[i][j]=='@') {
                loc.push_back({i, j});
            }
            if (a[i][j]=='S') {
                s[i][j]=0;
                sq.push_back({0, {i, j}});
            }
        }
    }
    while (!sq.empty()) {
        auto [w, p] = sq.front();
        sq.pop_front();
        auto [r, c] = p;
        if (a[r-1][c]!='#' && s[r-1][c]>s[r][c]+1) {
            s[r-1][c]=s[r][c]+1;
            sq.push_back({w+1, {r-1, c}});
        }
        if (a[r+1][c]!='#' && s[r+1][c]>s[r][c]+1) {
            s[r+1][c]=s[r][c]+1;
            sq.push_back({w+1, {r+1, c}});
        }
        if (a[r][c-1]!='#' && s[r][c-1]>s[r][c]+1) {
            s[r][c-1]=s[r][c]+1;
            sq.push_back({w+1, {r, c-1}});
        }
        if (a[r][c+1]!='#' && s[r][c+1]>s[r][c]+1) {
            s[r][c+1]=s[r][c]+1;
            sq.push_back({w+1, {r, c+1}});
        }
        
    }
    priority_queue<pair<int, vector<pair<int, int>>>, vector<pair<int, vector<pair<int, int>>>>, greater<pair<int, vector<pair<int, int>>>>> q;
    q.push({d(loc, s), loc});
    seen[loc]=0;
    while (!q.empty()) {
        auto [v, p] = q.top();
        int w = v-d(p, s);
        q.pop();
        bool ok = true;
        for (auto [r, c]: p) {
            if (a[r][c]!='S') ok = false;
        }
        if (ok) return w;
        auto g = p;
        for (i=0;i<g.size();i++) {
            if (a[p[i].first][p[i].second+1]!='#') {
                g[i].second=p[i].second+1;
            }
        }
        if (!seen.count(g) || seen[g]>w+1) {
            seen[g]=w+1;
            q.push({d(g, s)+w+1, g});
        }
        g=p;
        for (i=0;i<g.size();i++) {
            if (a[p[i].first][p[i].second-1]!='#') {
                g[i].second=p[i].second-1;
            }
        }
        if (!seen.count(g) || seen[g]>w+1) {
            seen[g]=w+1;
            q.push({d(g, s)+w+1, g});
        }
        g=p;
        for (i=0;i<g.size();i++) {
            if (a[p[i].first+1][p[i].second]!='#') {
                g[i].first=p[i].first+1;
            }
        }
        if (!seen.count(g) || seen[g]>w+1) {
            seen[g]=w+1;
            q.push({d(g, s)+w+1, g});
        }
        g=p;
        for (i=0;i<g.size();i++) {
            if (a[p[i].first-1][p[i].second]!='#') {
                g[i].first=p[i].first-1;
            }
        }
        if (!seen.count(g) || seen[g]>w+1) {
            seen[g]=w+1;
            q.push({d(g, s)+w+1, g});
        }
    }
}

void solve() {
    int ans=1;
    string s;
    vector<string> a;
    while (getline(cin, s)) {
        if (s.empty()) {
            ans*=bfs(a);
            a = {};
        } else a.push_back(s);
    }
    ans*=bfs(a);
    cout << ans << "\n";
} 

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    //int t;
    //cin >> t;
    //while (t--) {
    solve();
    //}
    return 0;
}