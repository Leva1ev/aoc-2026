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
    string b, a = "roygbv";
    int ans=0;
    while (cin >> b) {
        deque<string> q;
        if (b[0]=='?') q = {"r", "o", "y", "g", "b", "v"};
        else q = {string(1, b[0])};
        while (!q.empty()) {
            string s = q.front();
            q.pop_front();
            bool ok = true;
            for (i=0;i<b.size();i++) {
                if (b[i]!=s[i%s.size()] && b[i]!='?') ok = false;
            }
            if (ok) {
                ans+=s.size();
                break;
            }
            if (s.size()==b.size()) continue;
            if (b[s.size()]=='?') {
                for (char&c: a) {
                    q.push_back(s+c);
                }
            } else {
                q.push_back(s+b[s.size()]);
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



