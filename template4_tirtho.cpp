#ifndef _GLIBCXX_NO_ASSERT
#include <cassert>
#endif
#include <cctype>
#include <cerrno>
#include <cfloat>
#include <ciso646>
#include <climits>
#include <clocale>
#include <cmath>
#include <csetjmp>
#include <csignal>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>

#if __cplusplus >= 201103L
#include <ccomplex>
#include <cfenv>
#include <cinttypes>
#include <cstdalign>
#include <cstdbool>
#include <cstdint>
#include <ctgmath>
#include <cwchar>
#include <cwctype>
#endif

// C++
#include <algorithm>
#include <bitset>
#include <complex>
#include <deque>
#include <exception>
#include <fstream>
#include <functional>
#include <iomanip>
#include <ios>
#include <iosfwd>
#include <iostream>
#include <istream>
#include <iterator>
#include <limits>
#include <list>
#include <locale>
#include <map>
#include <memory>
#include <new>
#include <numeric>
#include <ostream>
#include <queue>
#include <set>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <streambuf>
#include <string>
#include <typeinfo>
#include <utility>
#include <valarray>
#include <vector>

#if __cplusplus >= 201103L
#include <array>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <forward_list>
#include <future>
#include <initializer_list>
#include <mutex>
#include <random>
#include <ratio>
#include <regex>
#include <scoped_allocator>
#include <system_error>
#include <thread>
#include <tuple>
#include <typeindex>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#endif
using namespace std;

/*
INDEX OF FUNCTIONS AND STRUCTURES:
1. Math & Number Theory
   - long long gcd(long long a, long long b)
   - long long lcm(long long a, long long b)
   - long long extgcd(long long a, long long b, long long &x, long long &y)
   - long long modpow(long long base, long long exp, long long mod)
   - long long modinv(long long n, long long mod)
   - vector<int> sieve(int n)
   - bool is_prime(long long n)
   - void init_fact(int n, long long mod)
   - long long nCr(int n, int r, long long mod)

2. Data Structures & Range Queries
   - struct FenwickTree
     * void init(int n)
     * void add(int idx, long long val)
     * long long query(int idx)
     * long long range_query(int l, int r)
   - struct SegmentTree
     * void init(int n)
     * void build(const vector<long long>& arr, int node, int start, int end)
     * void update(int node, int start, int end, int idx, long long val)
     * long long query(int node, int start, int end, int l, int r)
   - struct DSU
     * void init(int n)
     * int find(int i)
     * bool unite(int i, int j)

3. Graph Algorithms
   - vector<long long> dijkstra(int src, int n, const vector<vector<pair<int, long long>>>& adj)
   - bool bellman_ford(int src, int n, const vector<tuple<int, int, long long>>& edges, vector<long long>& dist)
   - void floyd_warshall(int n, vector<vector<long long>>& dist)
   - struct SCC
     * void init(int n)
     * void add_edge(int u, int v)
     * void dfs1(int u)
     * void dfs2(int u, int rep)
     * void comps()

4. String Algorithms
   - struct StringHash
     * void init(const string& s, long long p, long long m)
     * long long get_hash(int l, int r)
   - struct Trie
     * void insert(const string& s)
     * bool search(const string& s)

5. Geometry
   - struct Point
   - long long cross_product(Point a, Point b, Point c)
   - int orientation(Point a, Point b, Point c)


Author : Tirthankar Sardar
CP Template
*/

const long long INF = 1e18;

long long gcd(long long a, long long b) {
    return b == 0 ? a : gcd(b, a % b);
}

long long lcm(long long a, long long b) {
    return (a / gcd(a, b)) * b;
}

long long extgcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    long long x1, y1;
    long long d = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return d;
}

long long modpow(long long base, long long exp, long long mod) {
    long long res = 1;
    base %= mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (__int128)res * base % mod;
        base = (__int128)base * base % mod;
        exp /= 2;
    }
    return res;
}

long long modinv(long long n, long long mod) {
    long long x, y;
    extgcd(n, mod, x, y);
    return (x % mod + mod) % mod;
}

vector<int> sieve(int n) {
    vector<int> prime(n + 1, 1);
    prime[0] = prime[1] = 0;
    for (int p = 2; p * p <= n; p++) {
        if (prime[p] == 1) {
            for (int i = p * p; i <= n; i += p)
                prime[i] = 0;
        }
    }
    vector<int> primes;
    for (int i = 2; i <= n; i++) {
        if (prime[i]) primes.push_back(i);
    }
    return primes;
}

bool is_prime(long long n) {
    if (n <= 1) return false;
    for (long long i = 2; i * i <= n; i++) {
        if (n % i == 0) return false;
    }
    return true;
}

vector<long long> fact, invFact;
void init_fact(int n, long long mod) {
    fact.resize(n + 1);
    invFact.resize(n + 1);
    fact[0] = 1;
    invFact[0] = 1;
    for (int i = 1; i <= n; i++) {
        fact[i] = (fact[i - 1] * i) % mod;
    }
    invFact[n] = modinv(fact[n], mod);
    for (int i = n - 1; i >= 1; i--) {
        invFact[i] = (invFact[i + 1] * (i + 1)) % mod;
    }
}

long long nCr(int n, int r, long long mod) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invFact[r] % mod * invFact[n - r] % mod;
}

struct FenwickTree {
    int n;
    vector<long long> tree;
    void init(int n) {
        this->n = n;
        tree.assign(n + 1, 0);
    }
    void add(int idx, long long val) {
        for (; idx <= n; idx += idx & -idx)
            tree[idx] += val;
    }
    long long query(int idx) {
        long long sum = 0;
        for (; idx > 0; idx -= idx & -idx)
            sum += tree[idx];
        return sum;
    }
    long long range_query(int l, int r) {
        return query(r) - query(l - 1);
    }
};

struct SegmentTree {
    int n;
    vector<long long> tree;
    void init(int n) {
        this->n = n;
        tree.assign(4 * n, 0);
    }
    void build(const vector<long long>& arr, int node, int start, int end) {
        if (start == end) {
            tree[node] = arr[start];
            return;
        }
        int mid = (start + end) / 2;
        build(arr, 2 * node, start, mid);
        build(arr, 2 * node + 1, mid + 1, end);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }
    void update(int node, int start, int end, int idx, long long val) {
        if (start == end) {
            tree[node] = val;
            return;
        }
        int mid = (start + end) / 2;
        if (start <= idx && idx <= mid)
            update(2 * node, start, mid, idx, val);
        else
            update(2 * node + 1, mid + 1, end, idx, val);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }
    long long query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return 0;
        if (l <= start && end <= r) return tree[node];
        int mid = (start + end) / 2;
        return query(2 * node, start, mid, l, r) + query(2 * node + 1, mid + 1, end, l, r);
    }
};

struct DSU {
    vector<int> parent, sz;
    void init(int n) {
        parent.resize(n);
        sz.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            if (sz[root_i] < sz[root_j]) swap(root_i, root_j);
            parent[root_j] = root_i;
            sz[root_i] += sz[root_j];
            return true;
        }
        return false;
    }
};

vector<long long> dijkstra(int src, int n, const vector<vector<pair<int, long long>>>& adj) {
    vector<long long> dist(n, INF);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    dist[src] = 0;
    pq.push({0, src});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto& edge : adj[u]) {
            int v = edge.first;
            long long weight = edge.second;
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

bool bellman_ford(int src, int n, const vector<tuple<int, int, long long>>& edges, vector<long long>& dist) {
    dist.assign(n, INF);
    dist[src] = 0;
    for (int i = 0; i < n - 1; i++) {
        for (auto& edge : edges) {
            int u, v; long long w;
            tie(u, v, w) = edge;
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
            }
        }
    }
    for (auto& edge : edges) {
        int u, v; long long w;
        tie(u, v, w) = edge;
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            return true;
        }
    }
    return false;
}

void floyd_warshall(int n, vector<vector<long long>>& dist) {
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] < INF && dist[k][j] < INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
}

struct SCC {
    int n;
    vector<vector<int>> adj, adj_rev;
    vector<bool> used;
    vector<int> order, component;
    void init(int n) {
        this->n = n;
        adj.resize(n);
        adj_rev.resize(n);
    }
    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj_rev[v].push_back(u);
    }
    void dfs1(int u) {
        used[u] = true;
        for (int v : adj[u]) {
            if (!used[v]) dfs1(v);
        }
        order.push_back(u);
    }
    void dfs2(int u, int rep) {
        component[u] = rep;
        for (int v : adj_rev[u]) {
            if (component[v] == -1) dfs2(v, rep);
        }
    }
    void comps() {
        used.assign(n, false);
        for (int i = 0; i < n; i++) {
            if (!used[i]) dfs1(i);
        }
        component.assign(n, -1);
        reverse(order.begin(), order.end());
        for (int u : order) {
            if (component[u] == -1) dfs2(u, u);
        }
    }
};

struct StringHash {
    int n;
    long long p, m;
    vector<long long> h, power;
    void init(const string& s, long long p = 31, long long m = 1e9 + 9) {
        this->n = s.size();
        this->p = p;
        this->m = m;
        h.resize(n + 1, 0);
        power.resize(n + 1, 1);
        for (int i = 0; i < n; i++) {
            power[i + 1] = (power[i] * p) % m;
            h[i + 1] = (h[i] * p + (s[i] - 'a' + 1)) % m;
        }
    }
    long long get_hash(int l, int r) {
        long long res = (h[r + 1] - (h[l] * power[r - l + 1]) % m + m) % m;
        return res;
    }
};

struct Trie {
    struct Node {
        Node* child[26] = {nullptr};
        bool is_end = false;
    };
    Node* root = new Node();
    void insert(const string& s) {
        Node* curr = root;
        for (char c : s) {
            if (curr->child[c - 'a'] == nullptr) {
                curr->child[c - 'a'] = new Node();
            }
            curr = curr->child[c - 'a'];
        }
        curr->is_end = true;
    }
    bool search(const string& s) {
        Node* curr = root;
        for (char c : s) {
            if (curr->child[c - 'a'] == nullptr) return false;
            curr = curr->child[c - 'a'];
        }
        return curr->is_end;
    }
};

struct Point {
    long long x, y;
};

long long cross_product(Point a, Point b, Point c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

int orientation(Point a, Point b, Point c) {
    long long val = cross_product(a, b, c);
    if (val == 0) return 0;
    return (val > 0) ? 1 : -1;
}

void solve() {
    
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}