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

void dfs(string s, map<string, vector<string>>& m, map<string, pair<int, int>>& loc) {
    if (m[s][0]=="0") {
        //between
        // m[s1] = {"0", s2, s};
        string s1 = m[s][1], s2 = m[s][2];
        if (!loc.count(s1)) {
            dfs(s1, m, loc);
        }
        if (!loc.count(s2)) {
            dfs(s2, m, loc);
        }
        loc[s]={min(loc[s2].first, loc[s1].first)+abs(loc[s2].first-loc[s1].first)/2, min(loc[s2].second, loc[s1].second)+abs(loc[s2].second-loc[s1].second)/2};
    } else {
        //away
        // m[s] = {s2, n1, n2};
        string s2 = m[s][0];
        int x = stoll(m[s][1]), y = stoll(m[s][2]);
        if (!loc.count(s2)) {
            dfs(s2, m, loc);
        }
        loc[s]={loc[s2].first+x, loc[s2].second+y};
    }
}

void solve() {
    map<string, vector<string>> m;
    map<string, pair<int, int>> loc;
    string l;
    vector<char> nums={'1', '2', '3', '4', '5', '6', '7', '8', '9', '0'};
    while (getline(cin, l)) {
        bool t1 = false;
        for (char& c: nums) {
            if (l.back()==c) t1=true;
        }
        int cnt=0;
        for (char&c: l) {
            if (c==' ') cnt++;
        }
        if (t1) {
            int n1, n2;
            string s;
            for (i=l.size()-1;i>=0;i--) {
                if (l[i]==',') {
                    reverse(s.begin(), s.end());
                    n1=stoll(s);
                    s="";
                } else if (l[i]==' ') {
                    reverse(s.begin(), s.end());
                    n2=stoll(s);
                    break;
                } else s+=l[i];
            }
            s="";
            for (i=0;i<l.size();i++) {
                if (isupper(l[i])) {
                    s+=l[i];
                } else {
                    break;
                }
            }
            loc[s] = {n2, n1};
        } else if (cnt==5) {
            // between
            string s, s1, s2;
            for (i=0;i<l.size();i++) {
                if (isupper(l[i])) {
                    s+=l[i];
                } else if (l[i]==' ' && !s.empty()) {
                    if (s1.empty()) s1=s;
                    else if (s2.empty()) s2=s;
                    s="";
                }
            }
            m[s1] = {"0", s2, s};
        } else {
            // away
            string s, n1, n2, s2;
            for (i=0;i<l.size();i++) {
                if (l[i]=='-') {
                    s+='-';
                } else if (l[i]=='+') {
                    s+='0';
                } else if (l[i]==',') {
                    n1=s;
                    s="";
                } else if (l[i]==' ' && !s.empty()) {
                    n2=s;
                    break;
                } else if (!s.empty()) s+=l[i];
            }
            s="";
            for (i=0;i<l.size();i++) {
                if (isupper(l[i])) {
                    s+=l[i];
                } else {
                    break;
                }
            }
            for (i=l.size()-1;i>=0;i--) {
                if (isupper(l[i])) {
                    s2+=l[i];
                } else {
                    break;
                }
            }
            reverse(s2.begin(), s2.end());
            m[s] = {s2, n1, n2};
        }
    }
    if (!loc.count("SHOVEL")) {
        dfs("SHOVEL", m, loc);
    }
    cout << loc["SHOVEL"].first << "," << loc["SHOVEL"].second;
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
