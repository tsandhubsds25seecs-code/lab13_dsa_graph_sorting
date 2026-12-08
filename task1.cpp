#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
    bool operator<(const Edge& o) const { return w < o.w; }
};

// ---------- Task 1a: Build adjacency list ----------
vector<vector<pair<int,int>>> buildGraph(int N, vector<Edge>& edges) {
    vector<vector<pair<int,int>>> adj(N);
    for (auto &e : edges) {
        adj[e.u].push_back({e.v, e.w});
        adj[e.v].push_back({e.u, e.w});  // undirected → both directions
    }
    return adj;
}

// ---------- Task 1b: Prim's Algorithm ----------
// Now RETURNS total cost and fills 'chosen' with selected edges.
int primMST(int N, vector<vector<pair<int,int>>>& adj, vector<Edge>& chosen) {
    vector<bool> inMST(N, false);
    priority_queue<tuple<int,int,int>,
                   vector<tuple<int,int,int>>,
                   greater<>> pq;

    inMST[0] = true;
    for (auto &[v, w] : adj[0]) pq.push({w, 0, v});

    int totalCost = 0, edgeCount = 0;
    cout << "\n--- Prim's MST ---\n";

    while (!pq.empty() && edgeCount < N - 1) {
        auto [w, u, v] = pq.top(); pq.pop();
        if (inMST[v]) continue;
        inMST[v] = true;
        totalCost += w;
        edgeCount++;
        chosen.push_back({u, v, w});            // record chosen edge
        cout << u << " - " << v << "  (weight " << w << ")\n";
        for (auto &[nbr, nw] : adj[v])
            if (!inMST[nbr]) pq.push({nw, v, nbr});
    }
    cout << "Total cost (Prim): " << totalCost << "\n";
    return totalCost;                           // <-- return cost
}

// ---------- Task 1c: DSU + Kruskal's ----------
struct DSU {
    vector<int> parent, rank_;
    DSU(int n) : parent(n), rank_(n, 0) {
        for (int i = 0; i < n; i++) parent[i] = i;
    }
    int find(int x) {
        return parent[x] == x ? x : parent[x] = find(parent[x]);
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (rank_[a] < rank_[b]) swap(a, b);
        parent[b] = a;
        if (rank_[a] == rank_[b]) rank_[a]++;
        return true;
    }
};

// Now RETURNS total cost and fills 'chosen'.
int kruskalMST(int N, vector<Edge>& edges, vector<Edge>& chosen) {
    sort(edges.begin(), edges.end());
    DSU dsu(N);
    int totalCost = 0, edgeCount = 0;
    cout << "\n--- Kruskal's MST ---\n";

    for (auto &e : edges) {
        if (dsu.unite(e.u, e.v)) {
            totalCost += e.w;
            edgeCount++;
            chosen.push_back(e);                // record chosen edge
            cout << e.u << " - " << e.v << "  (weight " << e.w << ")\n";
            if (edgeCount == N - 1) break;
        }
    }
    cout << "Total cost (Kruskal): " << totalCost << "\n";
    return totalCost;                           // <-- return cost
}

// ---------- Task 1d: Compare results ----------
bool sameEdgeSet(vector<Edge> a, vector<Edge> b) {
    if (a.size() != b.size()) return false;

    // Normalise (u,v) -> (min,max) so 0-1 == 1-0, then sort.
    auto norm = [](Edge e){ if (e.u > e.v) swap(e.u, e.v); return e; };
    for (auto &e : a) e = norm(e);
    for (auto &e : b) e = norm(e);

    auto less = [](const Edge &x, const Edge &y){
        if (x.u != y.u) return x.u < y.u;
        if (x.v != y.v) return x.v < y.v;
        return x.w < y.w;
    };
    sort(a.begin(), a.end(), less);
    sort(b.begin(), b.end(), less);

    for (size_t i = 0; i < a.size(); i++)
        if (a[i].u != b[i].u || a[i].v != b[i].v || a[i].w != b[i].w)
            return false;
    return true;
}

int main() {
    int N = 5;
    vector<Edge> edges = {
        {0,1,2}, {0,3,6}, {1,2,3}, {1,3,8},
        {1,4,5}, {2,4,7}, {3,4,9}
    };

    auto adj = buildGraph(N, edges);

    vector<Edge> primEdges, kruskalEdges;
    int primCost    = primMST(N, adj, primEdges);
    int kruskalCost = kruskalMST(N, edges, kruskalEdges);

    cout << "\nComparison:\n";
    cout << "MST cost same? "      << (primCost == kruskalCost ? "Yes" : "No") << "\n";
    cout << "Edge sets identical? " << (sameEdgeSet(primEdges, kruskalEdges) ? "Yes" : "No") << "\n";

    return 0;
}