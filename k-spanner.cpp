#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
#include <algorithm>
#include <numeric>
#include <random>
#include <cstdint>
#include <climits>
#include <fstream>
#include <chrono>

using namespace std;
using namespace chrono;

inline uint64_t edge_key(int u, int v) {
    if (u > v) swap(u, v);
    return (static_cast<uint64_t>(u) << 32) | static_cast<uint32_t>(v);
}

vector<vector<int>> random_connected_graph(int n, int m, uint32_t seed = random_device{}()) {
    mt19937 rng(seed);
    m = max(m, n - 1);
    long long maxEdges = 1LL * n * (n - 1) / 2;
    m = min<long long>(m, maxEdges);

    vector<vector<int>> adj(n);
    vector<int> nodes(n);
    iota(nodes.begin(), nodes.end(), 0);
    shuffle(nodes.begin(), nodes.end(), rng);

    unordered_set<uint64_t> used;
    used.reserve(m * 2);

    for (int i = 1; i < n; ++i) {
        uniform_int_distribution<int> dist(0, i - 1);
        int u = nodes[i], v = nodes[dist(rng)];
        adj[u].push_back(v);
        adj[v].push_back(u);
        used.insert(edge_key(u, v));
    }

    uniform_int_distribution<int> dist(0, n - 1);
    while ((int)used.size() < m) {
        int u = dist(rng), v = dist(rng);
        if (u == v) continue;
        uint64_t k = edge_key(u, v);
        if (used.count(k)) continue;
        used.insert(k);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    return adj;
}

vector<int> bfs_dist(const vector<vector<int>>& adj, int src) {
    int n = adj.size();
    vector<int> dist(n, INT_MAX);
    queue<int> q;
    dist[src] = 0;
    q.push(src);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : adj[u]) {
            if (dist[v] == INT_MAX) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    return dist;
}

vector<int> bfs_path(const vector<vector<int>>& adj, int u, int v) {
    int n = adj.size();
    vector<int> parent(n, -1);
    queue<int> q;
    q.push(u);
    parent[u] = u;
    while (!q.empty()) {
        int x = q.front(); q.pop();
        if (x == v) break;
        for (int y : adj[x]) {
            if (parent[y] == -1) {
                parent[y] = x;
                q.push(y);
            }
        }
    }
    vector<int> path;
    if (parent[v] == -1) return path;
    for (int cur = v; cur != u; cur = parent[cur])
        path.push_back(cur);
    path.push_back(u);
    reverse(path.begin(), path.end());
    return path;
}

void add_path(vector<vector<int>>& H, const vector<int>& path, vector<pair<int,int>>& addedEdges) {
    for (size_t i = 1; i < path.size(); ++i) {
        int a = path[i - 1], b = path[i];
        if (find(H[a].begin(), H[a].end(), b) == H[a].end()) {
            H[a].push_back(b);
            H[b].push_back(a);
            addedEdges.emplace_back(min(a, b), max(a, b));
        }
    }
}

void k_spanner_completion(vector<vector<int>>& G, vector<vector<int>>& H, int k, vector<pair<int,int>>& addedEdges) {
    int n = G.size();
    bool changed = true;

    while (changed) {
        changed = false;
        for (int u = 0; u < n; ++u) {
            vector<int> dG = bfs_dist(G, u);
            vector<int> dH = bfs_dist(H, u);
            for (int v = 0; v < n; ++v) {
                if (u == v) continue;
                if (dG[v] == INT_MAX) continue;
                if (dH[v] > dG[v] + k) {
                    vector<int> path = bfs_path(G, u, v);
                    add_path(H, path, addedEdges);
                    changed = true;
                }
            }
        }
    }
}

size_t estimate_graph_memory(const vector<vector<int>>& adj) {
    size_t total = 0;
    for (const auto& v : adj) total += v.capacity() * sizeof(int);
    return total + adj.capacity() * sizeof(vector<int>);
}

void save_graph_edgelist(const vector<vector<int>>& adj, const string& filename) {
    ofstream out(filename);
    for (int u = 0; u < (int)adj.size(); ++u)
        for (int v : adj[u])
            if (u < v) out << u << " " << v << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k = 6;
    mt19937 rng(12345);
    uniform_real_distribution<double> randFrac(0.25, 0.3);

    ofstream stats("experiment_results.csv");
    stats << "n,m,k,edges_H,time_ms,memory_bytes\n";

    for (int n = 200; n <= 10000; n += 200) {
        double factor = randFrac(rng);
        int maxM = n * (n - 1) / 2;
        int m = min((int)(factor * n * sqrt(n)), maxM);

        cout << "\n--- Running for n=" << n << ", m=" << m << " ---\n";


        // Uncomment to make sparser graphs
        // if(m / 10 >= n - 1) {
        //     m /= 10;
        // }

        vector<vector<int>> G = random_connected_graph(n, m, rng());
        vector<vector<int>> H(n);
        vector<int> visited(n, 0);
        queue<int> q;
        q.push(0);
        visited[0] = 1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : G[u]) {
                if (!visited[v]) {
                    visited[v] = 1;
                    H[u].push_back(v);
                    H[v].push_back(u);
                    q.push(v);
                }
            }
        }

        vector<pair<int,int>> addedEdges;

        auto start = high_resolution_clock::now();
        k_spanner_completion(G, H, k, addedEdges);
        auto end = high_resolution_clock::now();
        double time_ms = duration<double, milli>(end - start).count();

        size_t mem_bytes = estimate_graph_memory(H);
        int edges_H = 0;
        for (int i = 0; i < n; ++i)
            edges_H += H[i].size();
        edges_H /= 2;

        cout << "Edges(H): " << edges_H
             << ", Time: " << time_ms << " ms, Mem: " << mem_bytes / 1024.0 << " KB\n";
        save_graph_edgelist(G, "graph_G_" + to_string(n) + ".txt");
        save_graph_edgelist(H, "graph_H_" + to_string(n) + ".txt");
        stats << n << "," << m << "," << k << "," << edges_H << "," << time_ms << "," << mem_bytes << "\n";
    }

    stats.close();
    cout << "\n✅ Experiments complete. Results saved to experiment_results.csv\n";
}
