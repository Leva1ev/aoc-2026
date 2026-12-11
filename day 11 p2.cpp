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
    string s;
    vector<pair<int, int>> v, o;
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
        if (a.empty()) a="0";
        v.push_back({stoll(a), stoll(b)});
        o.push_back({s.find('+')==npos, s.find('<')==npos});
    }
    reverse(v.begin(), v.end());
    reverse(o.begin(), o.end());
    vector<pair<int, int>> u = {{2026, 2026}};
    for (i=0;i<v.size();i++) {
        int a = v[i].first, b = v[i].second;
        vector<pair<int, int>> nu;
        for (auto [l, r]: u) {
            if (o[i].first==0) {
                if (a!=0) {
                    if (o[i].second==0) {
                        if (r>=a) nu.push_back({max(l, a), r});
                        if (l-b<a) nu.push_back({l-b, min(r-b, a-1)});
                    } else {
                        if (l<=a) nu.push_back({l, min(r, a)});
                        if (r-b>a) nu.push_back({max(l-b, a+1), r-b});
                    }
                } else {
                    nu.push_back({l-b, r-b});
                }
            } else {
                if (a!=0) {
                    if (o[i].second==0) {
                        if (r>=a) nu.push_back({max(l, a), r});
                        if (b-r<a) nu.push_back({b-r, min(b-l, a-1)});
                    } else {
                        if (l<=a) nu.push_back({l, min(r, a)});
                        if (b-l>a) nu.push_back({max(b-r, a+1), b-l});
                    }
                } else {
                    nu.push_back({b-r, b-l});
                }
            }
        }
        sort(nu.begin(), nu.end());
        u = {};
        int pl = nu[0].first, pr = nu[0].second;
        for (j=0;j<nu.size();j++) {
            auto [l, r] = nu[j];
            if (l>pr+1) {
                u.push_back({pl, pr});
                pl = l;
                pr = r;
            } else {
                pr = r;
            }
        }
        u.push_back({pl, pr});
    }
    int ans=0;
    for (auto [l, r]: u) {
        ans+=r-l+1;
    }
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