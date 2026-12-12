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
    map<char, pair<vector<string>, vector<string>>> m; // recursive, mundane
    vector<string> a(19), b(19);
    while (getline(cin, s)) {
        string l;
        for (i=0;i<19;i++) {
            cin >> a[i];
        }
        for (i=0;i<19;i++) {
            cin >> b[i];
        }
        m[s[6]] = {a, b};
        for (i=0;i<3;i++) getline(cin, l);
    }
    // 0--> top, 1--> bottom, 2--> left, 3--> right
    vector<pair<int, int>> t = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}}, pos = {{0, 9}, {18, 9}, {9, 0}, {9, 18}};
    map<char, vector<vector<int>>> d;
    for (auto [ch, p]: m) {
        auto [rec, mun] = p;
        d[ch] = vector<vector<int>>(4, vector<int>(4, llinf));
        for (i=0;i<4;i++) {
            auto [sr, sc] = pos[i];
            vector<vector<bool>> seen(19, vector<bool>(19));
            seen[sr][sc]=true;
            deque<pair<int, pair<int, int>>> q = {{0, {sr, sc}}};
            while (!q.empty()) {
                auto [cost, u] = q.front();
                auto [r, c] = u;
                q.pop_front();
                for (j=0;j<4;j++) {
                    auto [gr, gc] = pos[j];
                    if (i!=j && r==gr && c==gc) d[ch][i][j]=min(d[ch][i][j], cost);
                }
                for (auto [x, y]: t) {
                    if (r+x>=0 && r+x<=18 && c+y>=0 && c+y<=18 && mun[r+x][c+y]!='#' && !seen[r+x][c+y]) {
                        q.push_back({cost+1, {r+x, c+y}});
                        seen[r+x][c+y]=true;
                    }
                }

            }
        }
    }
    for (int k=0;k<9;k++) {
        map<char, vector<vector<int>>> nd;
        for (auto [ch, p]: m) {
            auto [rec, mun] = p;
            nd[ch] = vector<vector<int>>(4, vector<int>(4, llinf));
            for (i=0;i<4;i++) {
                set<pair<int, pair<int, pair<int, int>>>> q;
                vector<vector<vector<int>>> dist(19, vector<vector<int>>(19, vector<int>(4, llinf)));
                int sr, sc;
                if (i==0 || i==3) {
                    sr=0; sc=18;
                } else {
                    sr=18; sc=0;
                }
                for (j=0;j<19;j++) {
                    q.insert({0, {i, {sr, sc}}});
                    dist[sr][sc][i]=0;
                    sr+=t[(i+2)%4].first; sc+=t[(i+2)%4].second;
                }
                while (!q.empty()) {
                    auto [cost, u] = *q.begin();
                    auto [dir, v] = u;
                    auto [r, c] = v;
                    q.erase(q.begin());
                    for (j=0;j<4;j++) {
                        if (dir==j) continue;
                        int w = d[rec[r][c]][dir][j], nr = r+t[j].first, nc=c+t[j].second;
                        if (nr<0 || nr>=19 || nc<0 || nc>=19) {
                            if (i!=j) nd[ch][i][j]=min(nd[ch][i][j], cost+w);
                        } else if (cost+1+w<dist[nr][nc][j^1]) {
                            q.erase({dist[nr][nc][j^1], {j^1, {nr, nc}}});
                            dist[nr][nc][j^1]=cost+1+w;
                            q.insert({cost+1+w, {j^1, {nr, nc}}});
                        }
                    }
                }
            }
        }
        d=nd;
    }
    cout << d['T'][2][3] << "\n";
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