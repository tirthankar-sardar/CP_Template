#include <iostream>
#include <map>
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <string>
#include <cmath>
#include <chrono>
#include <bits/stdc++.h>
#define int long long int
#define mod 1000000007 
using namespace std;
struct custom_hash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }
    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};
long long power(long long x, long long y, long long p)
{
    long long res = 1;
    x = x % p; 
 
    while (y > 0) {
       
        if (y & 1)
            res = (res * x) % p;
 
        y = y >> 1; 
        x = (x * x) % p;
    }
    return res;
}
long long power(long long x, long long y)
{
    long long res = 1;
 
    while (y > 0) {
       
        if (y & 1)
            res = (res * x);
 
        y = y >> 1; 
        x = (x * x);
    }
    return res;
}
int fact[1000003];
void fac() 
{ 
    fact[0]=1ll;
    for(int i=1;i<1000001;i++)fact[i]=(i*fact[i-1])%mod;
}
int nCr(int n, int r)
{
    return (fact[n]*power((fact[r] * fact[n - r]%mod),mod-2,mod))%mod;
}
map<int,int>sieve;
void SieveOfEratosthenes(int n)
{
    bool prime[n + 1];
    memset(prime, true, sizeof(prime));

    for (int p = 2; p * p <= n; p++) {
        if (prime[p] == true) {
            for (int i = p * p; i <= n; i += p)
                prime[i] = false;
        }
    }
    for (int p = 2; p <= n; p++)
        if (prime[p])
            sieve[p]=1;
}
vector<int> printDivisors(int n) 
{ 
    vector<int> temp;
    for (int i=1; i<=sqrt(n); i++) 
    { 
        if (n%i == 0) 
        { 
            if (n/i == i) 
                temp.push_back(i);
            else 
            {
                temp.push_back(i);
                temp.push_back(n/i);
            }
        } 
    } 
    return temp;
}
vector<int> primeFactors(int n)
{
    vector<int>vec;
    while (n%2 == 0)
    {
        vec.push_back(2);
        n = n/2;
    }
    for (int i = 3; i*i <= n; i = i+2)
    {
        while (n%i == 0)
        {
            vec.push_back(i);
            n = n/i;
        }
    }
    if (n > 2)
        vec.push_back(n);
    return vec;
}
int inverse(int a)
{
    return power(a,mod-2,mod);
}
void dfs(int v, vector<vector<int>>&g, vector<int>&vis)
{
    vis[v]=1;
    for(auto xy:g[v])
    {
        if(vis[xy])
        continue;
        dfs(xy,g,vis);
    }
}
void bfs(int v, vector<vector<int>>&g, vector<int>&vis)
{
    queue<int>q ;
    vis[v]=1;
    q.push(v);
    while(!q.empty())
    {
        int vt=q.front();
        q.pop();
        for(auto xy:g[vt])
        {
            if(!vis[xy])
            {
                vis[xy]=1;
                q.push(xy);
            }
        }
    }
}
vector<int> dijkstra(int d,int source,int n,vector<vector<pair<int,int>>>&g)
{
    unordered_map<int,int>vis;
    vector<int> dist(n+1,1e18);
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
    pq.push({0,source});
    dist[source]=0;
    while(!pq.empty())
    {
        int d1=pq.top().first;
        int n1=pq.top().second;
        pq.pop();
        if(vis[n1])
            continue;
        vis[n1]=1;
        for(auto xy:g[n1])
        {
            int dt=xy.second;
            int nt=xy.first;
            if(dist[nt]>dt+dist[n1])
            {
                dist[nt]=dt+dist[n1];
                pq.push({dist[nt],nt});
            }
        }
    }
    return dist;
}
vector<int>parent_dsu(2*1e5+1);
vector<int>size_dsu(2*1e5+1);
void dsu_make(int n)
{
    for(int i=0;i<=n;i++)
    {
        parent_dsu[i]=i;
        size_dsu[i]=1;
    }
}
int dsu_find(int i)
{
    int root=parent_dsu[i];
    if(root!=parent_dsu[root])
        return parent_dsu[i]=dsu_find(root);
    return root;
}
void dsu_union(int a,int b)
{
    int ra=dsu_find(a);
    int rb=dsu_find(b);

    if(ra!=rb)
    {
        if(size_dsu[ra]<size_dsu[rb])
            swap(ra,rb);
        parent_dsu[rb]=ra;
        size_dsu[ra]+=size_dsu[rb];
    }

}
void bit_update(int i, int v,vector<int>&vec,vector<int>&bit_tree)
{
    int c=v-vec[i];
    int n=vec.size();
    vec[i]=v;
    i++;
    while(i<=n)
    {
        bit_tree[i]+=c;
        i+=i&(-i);
    }
    
}
vector<int> bit_construct(vector<int>&vec)
{
    int n=vec.size();
    vector<int> bit_tree(n+1,0),temp(n,0);

    for(int i=0;i<n;i++)
    {
        bit_update(i,vec[i],temp,bit_tree);
    }
    return bit_tree;
}
int bit_getIndexSum(int i,vector<int>&bit_tree)
{
    int sm=0;
    i+=1;

    while(i>0)
    {
        sm+=bit_tree[i];
        i-=i&(-i);
    }
    return sm;
}
int bit_getRangeSum(int l,int r,vector<int>&bit_tree)
{
    if(l>r)
        return 0;
    return (bit_getIndexSum(r,bit_tree)-bit_getIndexSum(l-1,bit_tree));
}
int bit_lower_bound(int k,vector<int>&bit_tree)
{
    int idx=0;
    int sm=0;
    int n=bit_tree.size()-1;
    for(int i=1<<(int)log2l(n);i>0;i>>=1)
    {
        if(idx+i<=n && sm+bit_tree[idx+i]<k)
        {
            sm+=bit_tree[idx+i];
            idx+=i;
        }
    }
    if(idx+1<=n)
        return idx;
    else
        return -1;
}
int cal(int n,vector<int>&vec)
{
    vector<int>dp(n+2,1e18);
    dp[n+1]=0;
    dp[n]=0;
    for(int i=n-2;i>=0;i--)
    {
        if(i+3<=n)
        {
            int mn=min({vec[i],vec[i+1],vec[i+2]});
            int mx=max({vec[i],vec[i+1],vec[i+2]});
            if(i+3==n)
                dp[i]=mx-mn;
            else
                dp[i]=min(mx-mn+dp[i+3],abs(vec[i]-vec[i+1])+dp[i+2]);
        }
        else
        {
            dp[i]=abs(vec[i]-vec[i+1]);
        }
    }
    return dp[0];
}
void solve()
{   
    int n;
    cin >> n;

    string s;
    cin >> s;

    int open = 0, close = 0;

    for(auto c : s)
    {
        if(c == '(')
            open++;
        else
            close++;
    }
    if(n % 2 == 0 && open == close)
        cout << "YES\n";
    else
        cout << "NO\n";
}
signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    // SieveOfEratosthenes(1e6);
    // fac();
    int q=1;
    cin>>q;
    while(q--)
    {
        solve();
    }
}