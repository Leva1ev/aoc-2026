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
    for (i=0;i<100;i++) {
        l+="roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv";
    }
    j=0;
    string s;
    cin >> s;
    for (i=0;i<s.size();i++) {
        j++;
        while (l[j]!=s[i]) j++;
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
