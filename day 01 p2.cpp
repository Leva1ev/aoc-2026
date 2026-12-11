#include <bits/stdc++.h>
#define int long long
using namespace std;
using ll = long long;
using ld = long double;
int inf = 2e9+1;
int i, j;
ll MOD = 1e9+7;
ll llinf = 1e18+1;
const int B = 313;


void solve() {
    map<int, int> m;
    int id;
    while (cin >> id) {
        m[id]++;
    }
    int mx1=inf, mx2=inf, mx3=inf;
    int f1, f2, f3;
    for (auto [key, value]: m) {
        if (value<mx1) {
            mx3=mx2;
            mx2=mx1;
            mx1=value;
            f3=f2;
            f2=f1;
            f1=key;
        } else if (value<mx2) {
            mx3=mx2;
            mx2=value;
            f3=f2;
            f2=key;
        } else if (value<mx3) {
            mx3=value;
            f3=key;
        }
    }
    cout << f1*f2*f3;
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
