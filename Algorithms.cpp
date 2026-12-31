#include "Algorithms.h"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <utility>

namespace {

// one entry in an adjacency list: the neighbor and the index of the edge
// in graph.edges (so we can return the original Edge object later)
struct Neighbor {
    int to;
    long long weight;
    int edgeIndex;
};

using AdjList = std::vector<std::vector<Neighbor>>;

// build adjacency lists from the edge list.
// the graph is undirected so every edge is added in both directions.
AdjList buildAdjList(const Graph& graph) {
    int n = static_cast<int>(graph.names.size());
    AdjList adj(n);
    for (int i = 0; i < static_cast<int>(graph.edges.size()); i++) {
        const Edge& e = graph.edges[i];
        adj[e.u].push_back({e.v, e.weight, i});
        adj[e.v].push_back({e.u, e.weight, i});
    }
    return adj;
}

const long long INF = std::numeric_limits<long long>::max();

}  // namespace

MSTResult minimumSpanningTree(const Graph& graph) {
    MSTResult result{false, 0, {}};
    int n = static_cast<int>(graph.names.size());
    if (n == 0) {
        return result;
    }

    AdjList adj = buildAdjList(graph);
    std::vector<bool> inTree(n, false);

    // (weight, edge index, vertex outside the tree that this edge reaches)
    using Item = std::pair<long long, std::pair<int, int>>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;

    // start from vertex 0
    inTree[0] = true;
    int added = 1;
    for (const Neighbor& nb : adj[0]) {
        pq.push({nb.weight, {nb.edgeIndex, nb.to}});
    }

    while (!pq.empty() && added < n) {
        Item top = pq.top();
        pq.pop();
        int edgeIdx = top.second.first;
        int v = top.second.second;

        // both ends already in the tree -> edge would close a cycle, skip it
        if (inTree[v]) {
            continue;
        }

        inTree[v] = true;
        added++;
        result.selectedEdges.push_back(graph.edges[edgeIdx]);
        result.totalWeight += top.first;

        for (const Neighbor& nb : adj[v]) {
            if (!inTree[nb.to]) {
                pq.push({nb.weight, {nb.edgeIndex, nb.to}});
            }
        }
    }

    if (added < n) {
        // graph is not connected, there is no spanning tree of the whole campus
        return MSTResult{false, 0, {}};
    }

    result.exists = true;
    return result;
}

PathResult shortestPath(const Graph& graph, int source, int target) {
    PathResult result{false, 0, {}};
    int n = static_cast<int>(graph.names.size());
    if (source < 0 || source >= n || target < 0 || target >= n) {
        return result;
    }
    if (source == target) {
        result.exists = true;
        result.vertices.push_back(source);
        return result;
    }

    AdjList adj = buildAdjList(graph);
    std::vector<long long> dist(n, INF);
    std::vector<int> parent(n, -1);
    std::vector<bool> done(n, false);

    using Item = std::pair<long long, int>;  // (tentative distance, vertex)
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        Item top = pq.top();
        pq.pop();
        int u = top.second;

        // stale entry - a shorter distance for u was already found
        if (done[u] || top.first != dist[u]) {
            continue;
        }
        done[u] = true;
        if (u == target) {
            break;  // distance of target is final, no need to continue
        }

        for (const Neighbor& nb : adj[u]) {
            if (done[nb.to]) {
                continue;
            }
            long long candidate = dist[u] + nb.weight;
            if (candidate < dist[nb.to]) {
                dist[nb.to] = candidate;
                parent[nb.to] = u;
                pq.push({candidate, nb.to});
            }
        }
    }

    if (dist[target] == INF) {
        return result;  // target not reachable from source
    }

    // walk back from target using parent[] and then reverse
    for (int cur = target; cur != -1; cur = parent[cur]) {
        result.vertices.push_back(cur);
    }
    std::reverse(result.vertices.begin(), result.vertices.end());
    result.exists = true;
    result.totalWeight = dist[target];
    return result;
}
