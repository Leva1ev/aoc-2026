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

int bfs(vector<string>& a) {
    int n = a.size(), m = a[0].size(), cur=0;
    for (i=1;i<n-1;i++) {
        for (j=1;j<m-1;j++) {
            if (a[i][j]=='@') {
                deque<pair<int, pair<int, int>>> q = {{0, {i, j}}};
                vector<vector<int>> seen(n+1, vector<int>(m+1));
                seen[i][j]=true;
                while (!q.empty()) {
                    auto [w, p] = q.front();
                    auto [r, c] = p;
                    q.pop_front();
                    if (a[r][c]=='S') {
                        cur+=w;
                        break;
                    }
                    if (!seen[r-1][c] && a[r-1][c]!='#') {
                        seen[r-1][c]=true;
                        q.push_back({w+1, {r-1, c}});
                    }
                    if (!seen[r+1][c] && a[r+1][c]!='#') {
                        seen[r+1][c]=true;
                        q.push_back({w+1, {r+1, c}});
                    }
                    if (!seen[r][c+1] && a[r][c+1]!='#') {
                        seen[r][c+1]=true;
                        q.push_back({w+1, {r, c+1}});
                    }
                    if (!seen[r][c-1] && a[r][c-1]!='#') {
                        seen[r][c-1]=true;
                        q.push_back({w+1, {r, c-1}});
                    }
                }
            }
        }
    }
    return cur;
}

void solve() {
    int ans=1;
    string s;
    vector<string> a;
    while (getline(cin, s)) {
        if (s.empty()) {
            ans*=bfs(a);
            a = {};
        } else a.push_back(s);
    }
    ans*=bfs(a);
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