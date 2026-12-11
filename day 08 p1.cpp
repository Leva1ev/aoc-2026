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
    string s;
    int p, l;
    for (i=0;i<8;i++) {
        string temp;
        cin >> temp;
        if (i==1) s=temp;
        if (i==4) p=stoll(temp);
        if (i==7) l=stoll(temp);
    }
    i=0;
    while (s.size()<p+l) {
        for (j=i*2;j>=i;j--) s+=s[j];
        i++;
    }
    for (i=p-1;i<p+l-1;i++) {
        cout << s[i];
    }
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
