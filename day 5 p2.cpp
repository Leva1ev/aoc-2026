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

string octal(int n) {
    if (n==0) return "0";
    string ans = string(log2(n)/3+1, '0');
    int c = pow(8, floor(log2(n)/3));
    for (i=log2(n)/3;i>=0;i--) {
        ans[i]=(n/c+'0');
        n-=n/c*c;
        c/=8;
    }
    reverse(ans.begin(), ans.end());
    return ans;
}

void dfs(vector<string>& ops, string cur, int m, set<int>& ans) {
    if (ans.count(stoll(cur))) return;
    ans.insert(stoll(cur));
    for (string&s: ops) {
        if (s[1]=='*') {
            string nxt = to_string(stoll(cur)*(s[2]-'0'));
            if (nxt.size()<=4) dfs(ops, nxt, m+1, ans);
        } else if (s[1]=='/') {
            string nxt = to_string(stoll(cur)/(s[2]-'0'));
            if (nxt.size()<=4) dfs(ops, nxt, m+1, ans);
        } else if (s.size()==3) {
            string nxt = cur+s[1];
            if (nxt.size()<=4) dfs(ops, nxt, m+1, ans);
        } else if (s[1]=='o') {
            string nxt = octal(stoll(cur));
            if (nxt.size()<=4) dfs(ops, nxt, m+1, ans);
        } else if (s[1]=='b') {
            string cur2 = cur;
            cur2.pop_back();
            if (cur2.empty()) cur2="0";
            if (cur2.size()<=4) dfs(ops, cur2, m+1, ans);
        } else {
            int a = s[1], b = s[4];
            string cur2=cur;
            for (i=0;i<cur2.size();i++) {
                if (cur2[i]==a) cur2[i]=b;
            }
            if (cur2.size()<=4) dfs(ops, cur2, m+1, ans);
        }
    }
}

void solve() {
    vector<string> ops;
    string o;
    while (cin >> o) {
        ops.push_back(o);
    }
    set<int> ans;
    int sum=0;
    dfs(ops, string("0"), 0, ans);
    for (const int&x: ans) {
        sum+=x;
    }
    cout << sum << " ";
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



