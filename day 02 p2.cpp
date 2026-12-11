#include <bits/stdc++.h>
#define int long long
using namespace std;
using ll = long long;
using ld = long double;
int inf = 2e9+1;
int i, j;
ll MOD = 1e9+7;
ll llinf = 1e18+1; 
int B = 313;

void solve() {
    string l = "";
    for (i=0;i<10000;i++) {
        l+="roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";
    }
    string s, ns;
    cin >> s;
    int cur = 0;
    while (!s.empty()) {
        for (j=6;j>=1;j--) {
            int cnt = count(s.begin(), s.end(), l[cur+j]);
            if (cnt) {
                ns+=string(cnt, l[cur+j]);
                s.erase(remove(s.begin(), s.end(), l[cur+j]), s.end());
                cur+=j;
                break;
            }
        }
    }
    j=0;
    for (i=0;i<ns.size();i++) {
        j++;
        while (l[j]!=ns[i]) j++;
    }
    cout << j;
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
