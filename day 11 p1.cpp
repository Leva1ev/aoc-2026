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

void solve() {
    int acc=2026;
    string s;
    while (getline(cin, s)) {
        string a, b;
        for (i=0;i<s.size();i++) {
            if (s[i]-'0'>=0 && s[i]-'0'<10) {
                if (s[i-1]=='-') a+='-';
                a+=s[i];
            } if (s[i]==' ' && !a.empty()) {
                b=a;
                a="";
            }
        }
        if (b.empty() && !a.empty()) {
            b=a;
            a="";
        }
        if (s.find('+')==npos) {
            if (!a.empty()) {
                if (s.find('>')!=npos) {
                    if (acc > stoll(a)) {
                        acc = stoll(b)-acc;
                    }
                } else {
                    if (acc < stoll(a)) {
                        acc = stoll(b)-acc;
                    }
                }
            } else {
                acc = stoll(b)-acc;
            }
        } else {
            if (!a.empty()) {
                if (s.find('>')!=npos) {
                    if (acc > stoll(a)) {
                        acc = acc+stoll(b);
                    }
                } else {
                    if (acc < stoll(a)) {
                        acc = acc+stoll(b);
                    }
                }
            } else {
                acc = acc+stoll(b);
            }
        }
    }
    cout << acc << "\n";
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