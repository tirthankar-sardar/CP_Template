#include <iostream>
#include <bits/stdc++.h>
using namespace std;

#ifdef LOCAL
#include "../../../Header_Files/debug.h"
#else
#define debug(...) 69
#define debugArr(...) 69
#endif

// Type Aliases
using ll = long long;
using ld = long double;

// Constants
constexpr ll mod = 1e9 + 7;

/*---------------------------------------------------------------------------------------------------------------------------*/
// Standard Macros
#define pii pair<int, int>
#define vi vector<int>
#define reverse(res) reverse(res.begin(), res.end())
#define sort(x) sort(x.begin(), x.end())
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define umap unordered_map
#define uset unordered_set
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define lb lower_bound
#define ub upper_bound
#define contain(map, i) (map.find(i) != map.end())
#define maxele(x) *max_element(all(x))
#define minele(x) *min_element(all(x))
#define len(s) (s).length()
#define nl cout << '\n'
#define rep(i, a, b) for (int i = a; i < b; i++)

// Use int as long long
#define int long long

/*---------------------------------------------------------------------------------------------------------------------------*/
// Helper Functions

// Conversion
ll gcd(ll a, ll b) { return b == 0 ? a : gcd(b, a % b); }

void inttobin(int n)
{
    string ans;
    while (n)
        ans += (n % 2 ? '1' : '0'), n /= 2;
    reverse(ans);
    cout << ans << '\n';
}

int bintodec(string s)
{
    int num = 0;
    for (size_t i = 0; i < s.size(); i++)
        if (s[s.size() - 1 - i] == '1')
            num += (1 << i);
    return num;
}

// Bit Manipulation
int rightmost_set_bit(int n) { return n & -n; }
bool check_ith_set_bit(int n, int i) { return (n & (1 << i)) != 0; }
int set_ith_bit(int n, int i) { return (n | (1 << i)); }
int clear_ith_bit(int n, int i) { return (n & ~(1 << i)); }
int toggle_ith_bit(int n, int i) { return (n ^ (1 << i)); }

// Modular Arithmetic
int mul(int a, int b)
{
    return (int)((__int128_t)(a % mod) * (b % mod) % mod);
}

long long fastExpo(long long a, long long b, long long m = mod)
{
    long long res = 1;
    a %= m;
    while (b > 0)
    {
        if (b & 1)
            res = mul(res, a);
        a = mul(a, a);
        b >>= 1;
    }
    return res;
}
int addm(int a, int b) { return (a % mod + b % mod) % mod; }
int subtm(int a, int b) { return (a % mod - b % mod + mod) % mod; }
int modInverse(int a) { return fastExpo(a, mod - 2, mod); }
int divm(int a, int b) { return mul(a, modInverse(b)); }

/*---------------------------------------------------------------------------------------------------------------------------*/
// Main Logic
void solve()
{
    
}
/*---------------------------------------------------------------------------------------------------------------------------*/
signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int t = 1;
    cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}