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

void fill(vector<vector<string>>& a, int n, int m, vector<pair<int, int>>& ch) {
    int cnt=1;
    while (cnt>0) {
        cnt=0;
        for (int r=1;r<n;r++) {
            for (int c=1;c<=m;c++) {
                if (a[r][c] != "??") continue;
                if ((a[r+1][c].find('u')!=npos && a[r-1][c].find('d')!=npos)||(a[r][c-1].find('r')==npos && a[r][c-1]!="??" && a[r][c+1].find('l')==npos && a[r][c+1]!="??")) {
                    a[r][c]="ud";
                    cnt++;
                    ch.push_back({r, c});
                }
                else if ((a[r][c-1].find('r')!=npos && a[r][c+1].find('l')!=npos)||(a[r+1][c].find('u')==npos && a[r+1][c]!="??" && a[r-1][c].find('d')==npos && a[r-1][c]!="??")) {
                    a[r][c]="lr";
                    cnt++;
                    ch.push_back({r, c});
                }
                else if ((a[r][c+1].find('l')!=npos && a[r-1][c].find('d')!=npos)||(a[r][c-1].find('r')==npos && a[r][c-1]!="??" && a[r+1][c].find('u')==npos && a[r+1][c]!="??")) {
                    a[r][c]="ur";
                    cnt++;
                    ch.push_back({r, c});
                }
                else if ((a[r][c-1].find('r')!=npos && a[r-1][c].find('d')!=npos)||(a[r][c+1].find('l')==npos && a[r][c+1]!="??" && a[r+1][c].find('u')==npos && a[r+1][c]!="??")) {
                    a[r][c]="ul";
                    cnt++;
                    ch.push_back({r, c});
                }
                else if ((a[r][c+1].find('l')!=npos && a[r+1][c].find('u')!=npos)||(a[r][c-1].find('r')==npos && a[r][c-1]!="??" && a[r-1][c].find('d')==npos && a[r-1][c]!="??")) {
                    a[r][c]="dr";
                    cnt++;
                    ch.push_back({r, c});
                }
                else if ((a[r][c-1].find('r')!=npos && a[r+1][c].find('u')!=npos)||(a[r][c+1].find('l')==npos && a[r][c+1]!="??" && a[r-1][c].find('d')==npos && a[r-1][c]!="??")) {
                    a[r][c]="dl";
                    cnt++;
                    ch.push_back({r, c});
                }
            }
        }
    }
}

bool check(vector<vector<string>>& a, int n, int m) {
    // cycles? --> bfs + count acc elements, pointing into smth impossible? --> check during bfs
    vector<vector<bool>> seen(n+1, vector<bool>(m+1));
    int f=0;
    for (int r=1;r<n;r++) {
        for (int c=1;c<=m;c++) {
            if (a[r][c]!="??" && a[r][c]!="na") f++;
        }
    }
    for (int sr=1;sr<n;sr++) {
        for (int sc=1;sc<=m;sc++) {
            if (a[sr][sc]=="??" || a[sr][sc]=="na" || seen[sr][sc]) continue;
            deque<pair<int, int>> q = {{sr, sc}};
            bool pos = false;
            int cnt=0;
            seen[sr][sc]=true;
            while (!q.empty()) {
                auto [r, c] = q.front();
                q.pop_front();
                cnt++;
                if (a[r][c].find('l')!=npos) {
                    if (a[r][c-1]=="na" || a[r][c-1]=="ud" || a[r][c-1]=="ul" || a[r][c-1]=="dl") return false;
                    if (!seen[r][c-1] && a[r][c-1]!="??") {
                        q.push_back({r, c-1});
                        seen[r][c-1]=true;
                    }
                    if (a[r][c-1]=="??") pos=true;
                }
                if (a[r][c].find('r')!=npos) {
                    if (a[r][c+1]=="na" || a[r][c+1]=="ud" || a[r][c+1]=="ur" || a[r][c+1]=="dr") return false;
                    if (!seen[r][c+1] && a[r][c+1]!="??") {
                        q.push_back({r, c+1});
                        seen[r][c+1]=true;
                    }
                    if (a[r][c+1]=="??") pos=true;
                }
                if (a[r][c].find('u')!=npos) {
                    if (a[r-1][c]=="na" || a[r-1][c]=="ur" || a[r-1][c]=="lr" || a[r-1][c]=="ul") return false;
                    if (!seen[r-1][c] && a[r-1][c]!="??") {
                        q.push_back({r-1, c});
                        seen[r-1][c]=true;
                    }
                    if (a[r-1][c]=="??") pos=true;
                }
                if (a[r][c].find('d')!=npos) {
                    if (a[r+1][c]=="na" || a[r+1][c]=="dr" || a[r+1][c]=="lr" || a[r+1][c]=="dl") return false;
                    if (!seen[r+1][c] && a[r+1][c]!="??") {
                        q.push_back({r+1, c});
                        seen[r+1][c]=true;
                    }
                    if (a[r+1][c]=="??") pos=true;
                }
            }
            if (!pos && cnt<f) return false;
        }
    }
    return true;
}

void guess(vector<vector<string>>& a, int n, int m, bool& d) {
    if (d) return;
    vector<pair<int, int>> ch;
    fill(a, n, m, ch);
    if (!check(a, n, m)) {
        for (auto [ogr, ogc]: ch) {
            a[ogr][ogc]="??";
        }
        return;
    }
    for (int r=1;r<n;r++) {
        for (int c=1;c<=m;c++) {
            if (a[r][c]!="??") continue;
            for (string p: {"ul", "lr", "ur", "ud", "dr", "dl"}) {
                a[r][c]=p;
                guess(a, n, m, d);
                if (d) return;
            }
            a[r][c]="??";
            for (auto [ogr, ogc]: ch) {
                a[ogr][ogc]="??";
            }
            return;
        }
    }
    d = true;
}

void solve() {
    vector<vector<string>> a = {{"0"}};
    string s;
    while (cin >> s) {
        vector<string> row = {"na"};
        for (char&c: s) {
            if (c=='|') row.push_back("ud");
            if (c=='-') row.push_back("lr");
            if (c=='L') row.push_back("ur");
            if (c=='J') row.push_back("ul");
            if (c=='F') row.push_back("dr");
            if (c=='7') row.push_back("dl");
            if (c=='#') row.push_back("na");
            if (c=='.') row.push_back("??");
        }
        row.push_back("na");
        a.push_back(row);
    }
    int n = a.size(), m = s.size();
    a.push_back(vector<string>(m+2, "na"));
    a[0]=vector<string>(m+2, "na");
    vector<pair<int, int>> c;
    fill(a, n, m, c);
    bool d = false;
    guess(a, n, m, d);
    int ans=0;
    for (i=1;i<n;i++) {
        for (j=1;j<=m;j++) {
            string c = a[i][j];
            // if (c=="ud") cout << '|';
            // if (c=="lr") cout << '-';
            // if (c=="ur") cout << 'L';
            // if (c=="ul") cout << 'J';
            // if (c=="dr") cout << 'F';
            // if (c=="dl") cout << '7';
            // if (c=="na") cout << '#';
            // if (c=="??") cout << '.';
            if (c=="ud") ans+=2*(1+i-1+1000*(j-1));
            if (c=="lr") ans+=3*(1+i-1+1000*(j-1));
            if (c=="ur") ans+=11*(1+i-1+1000*(j-1));
            if (c=="ul") ans+=13*(1+i-1+1000*(j-1));
            if (c=="dr") ans+=5*(1+i-1+1000*(j-1));
            if (c=="dl") ans+=7*(1+i-1+1000*(j-1));
        }
        // cout << "\n";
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
