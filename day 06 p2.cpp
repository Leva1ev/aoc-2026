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
    vector<vector<int>> a(3000);
    string l;
    while (cin >> l) {
        int x = -1;
        string n;
        for (i=0;i<l.size();i++) {
            if (l[i]!='-' && l[i]!=',') {
                n+=l[i];
            } else if (l[i]=='-') {
                x=stoll(n);
                n="";
            } else if (l[i]==',') {
                a[stoll(n)].push_back(x);
                a[x].push_back(stoll(n));
                n="";
            }
        }
        a[stoll(n)].push_back(x);
        a[x].push_back(stoll(n));
    }
    set<pair<int, int>> w;
    vector<pair<int, int>> c = {{0, 0}, {47, 30}, {29, 59}, {56, 35}};
    for (int i : {1, 2, 3}) {
        vector<bool> v(3000);
        v[i]=true;
        int d;
        deque<pair<int, int>> q = {{0, i}};
        while (!q.empty()) {
            auto [m, n] = q.front();
            q.pop_front();
            if (n==2026) {
                d=m;
                break;
            }
            for (int&c: a[n]) {
                if (!v[c]) {
                    q.push_back({m+1, c});
                    v[c]=true;
                }
            }
        }
        set<pair<int, int>> nw;
        for (int x=0;x<=d;x++) {
            int y = d-x;
            for (int xm : {1, -1}) {
                for (int ym : {1, -1}) {
                    if (i==1) w.insert({c[i].first+xm*x, c[i].second+ym*y});
                    else {
                        if (w.count({c[i].first+xm*x, c[i].second+ym*y})) nw.insert({c[i].first+xm*x, c[i].second+ym*y});
                    }
                }
            }
        }
        if (i!=1) w = nw;
    }
    for (auto [x, y]: w) cout << x << "," << y << " ";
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
