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

void solve() {
    string r;
    vector<string> a;
    while (cin >> r) {
        a.push_back(r);
    }
    int n = r.size(), ans=0;
    vector<pair<int, int>> p;
    for (i=0;i<a.size();i++) {
        for (j=0;j<n;j++) {
            if (a[i][j]=='#') {
                p.push_back({i, j});
            }
        }
    }
    for (i=0;i<p.size();i++) {
        for (j=i+1;j<p.size();j++) {
            int dx = p[j].second-p[i].second, dy = p[j].first-p[i].first;
            if (dx<=0 || dy<0) continue;
            if (p[i].first+dy<a.size() && p[i].second+dx<n && a[p[i].first+dy][p[i].second+dx]=='#' && p[i].first+dy+dx<a.size() && p[i].second+dx-dy>=0 && p[i].second+dx-dy<n && a[p[i].first+dy+dx][p[i].second+dx-dy]=='#' && p[i].first+dx<a.size() && p[i].second-dy>=0 && a[p[i].first+dx][p[i].second-dy]=='#') ans++;
        }
    }
    cout << ans << "\n";
}


signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}



