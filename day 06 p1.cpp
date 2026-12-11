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

vector<int> bfs(int n, vector<vector<int>>& a) {
    deque<pair<int, int>> q = {{0, n}};
    vector<int> d(3000, -1);
    while (!q.empty()) {
        auto [m, n] = q.front();
        q.pop_front();
        for (int&c: a[n]) {
            if (d[c]==-1) {
                q.push_back({m+1, c});
                d[c]=m+1;
            }
        }
    }
    return d;
}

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
    bool first = true;
    set<int> w;
    int d;
    for (i=0;i<3000;i++) {
        if (a[i].size()==2) {
            if (first) {
                vector<bool> v(3000);
                v[i]=true;
                deque<pair<int, int>> q = {{0, i}};
                while (!q.empty()) {
                    auto [m, n] = q.front();
                    q.pop_front();
                    if (a[n].size()==2 && m>0) {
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
                vector<int> dist = bfs(i, a);
                for (j=0;j<3000;j++) {
                    if (dist[j]==d) {
                        w.insert(j);
                    }
                }
                first=false;
            } else {
                vector<int> dist = bfs(i, a);
                for (auto it=w.begin();it!=w.end();) {
                    if (dist[*it]!=d) {
                        it = w.erase(it);
                    } else it++;
                }
            }
        }
    }
    for (const int&x: w) cout << x << " ";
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
