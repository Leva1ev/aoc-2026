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
    string r, a = "roygbv", b, s;
    int ans=0;
    while (cin >> r) b+=r;
    for (i=0;i<b.size();i++) {
        s+=b[i];
        bool ok = true;
        vector<int> u;
        for (j=0;j<b.size();j++) {
            if (s[j%s.size()]=='?' && b[j]!='?') {
                s[j%s.size()]=b[j];
                u.push_back(j%s.size());
            }
            if (b[j]!='?' && b[j]!=s[j%s.size()]) ok = false;
        }
        for (int&x: u) s[x]='?';
        if (ok) {
            cout << s.size();
            return;
        }
    }
}


signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}



