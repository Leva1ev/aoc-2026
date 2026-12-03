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
    for (i=0;i<a.size();i++) {
        vector<int> c;
        for (j=0;j<n;j++) {
            if (a[i][j]=='#') {
                c.push_back(j);
            }
        }
        for (j=0;j<c.size();j++) {
            for (int k=j+1;k<c.size();k++) {
                int d = c[k]-c[j];
                if (i+d<a.size() && a[i+d][c[k]]=='#' && a[i+d][c[j]]=='#') ans++;
            }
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



