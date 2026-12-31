#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <algorithm>
#include <functional>
#include <limits>
#include <numeric>
#include <random>
#include <set>
#include <utility>
#include <vector>

#include "Algorithms.h"

// ---------------------------------------------------------------------------
// helpers
// ---------------------------------------------------------------------------

// small builder so tests are easier to read. names are "0","1",... unless given
static Graph makeGraph(int n, const std::vector<Edge>& edges) {
    Graph g;
    for (int i = 0; i < n; i++) {
        g.names.push_back(std::string(1, static_cast<char>('A' + i)));
    }
    g.edges = edges;
    return g;
}

// returns weight of the edge u-v in the input, or -1 if there is no such edge
static long long edgeWeight(const Graph& g, int u, int v) {
    for (const Edge& e : g.edges) {
        if ((e.u == u && e.v == v) || (e.u == v && e.v == u)) {
            return e.weight;
        }
    }
    return -1;
}

static bool sameEdge(const Edge& a, const Edge& b) {
    return a.weight == b.weight &&
           ((a.u == b.u && a.v == b.v) || (a.u == b.v && a.v == b.u));
}

// simple union-find, used only inside the tests
struct DSU {
    std::vector<int> p;
    explicit DSU(int n) : p(n) { std::iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        p[a] = b;
        return true;
    }
};

// VALIDITY of an MST answer (not optimality):
// every edge comes from the input, no duplicates, n-1 edges, no cycle,
// all vertices connected and totalWeight equals the sum.
static void checkSpanningTreeValid(const Graph& g, const MSTResult& r) {
    int n = static_cast<int>(g.names.size());
    REQUIRE(r.exists);
    CHECK(r.selectedEdges.size() == static_cast<size_t>(n - 1));

    long long sum = 0;
    DSU dsu(n);
    for (size_t i = 0; i < r.selectedEdges.size(); i++) {
        const Edge& e = r.selectedEdges[i];
        // edge must exist in the input with the same weight
        CHECK(edgeWeight(g, e.u, e.v) == e.weight);
        // no duplicates
        for (size_t j = i + 1; j < r.selectedEdges.size(); j++) {
            CHECK_FALSE(sameEdge(e, r.selectedEdges[j]));
        }
        // no cycle: every edge must join two different components
        CHECK(dsu.unite(e.u, e.v));
        sum += e.weight;
    }
    // connected: everything ends up in the component of vertex 0
    for (int v = 0; v < n; v++) {
        CHECK(dsu.find(v) == dsu.find(0));
    }
    CHECK(r.totalWeight == sum);
}

// VALIDITY of a path answer: starts at s, ends at t, consecutive vertices
// are joined by an input edge, weight matches, no vertex repeats.
static void checkPathValid(const Graph& g, const PathResult& r, int s, int t) {
    REQUIRE(r.exists);
    REQUIRE_FALSE(r.vertices.empty());
    CHECK(r.vertices.front() == s);
    CHECK(r.vertices.back() == t);

    long long sum = 0;
    for (size_t i = 0; i + 1 < r.vertices.size(); i++) {
        long long w = edgeWeight(g, r.vertices[i], r.vertices[i + 1]);
        CHECK(w > 0);  // -1 means the two vertices are not adjacent
        sum += w;
    }
    CHECK(r.totalWeight == sum);

    std::set<int> seen(r.vertices.begin(), r.vertices.end());
    CHECK(seen.size() == r.vertices.size());
}

// INDEPENDENT exhaustive checker for shortest path (n <= 5).
// it goes over all simple paths with plain DFS and never calls shortestPath.
// returns -1 if there is no path.
static long long bruteForceShortest(const Graph& g, int s, int t) {
    int n = static_cast<int>(g.names.size());
    if (s == t) return 0;

    std::vector<std::vector<long long>> w(n, std::vector<long long>(n, -1));
    for (const Edge& e : g.edges) {
        w[e.u][e.v] = e.weight;
        w[e.v][e.u] = e.weight;
    }

    long long best = -1;
    std::vector<bool> used(n, false);
    std::function<void(int, long long)> go = [&](int cur, long long len) {
        if (cur == t) {
            if (best == -1 || len < best) best = len;
            return;
        }
        for (int nx = 0; nx < n; nx++) {
            if (w[cur][nx] > 0 && !used[nx]) {
                used[nx] = true;
                go(nx, len + w[cur][nx]);
                used[nx] = false;
            }
        }
    };
    used[s] = true;
    go(s, 0);
    return best;
}

// exhaustive MST weight for tiny graphs (tries every subset of n-1 edges).
// used only to know the optimal value, -1 if no spanning tree
static long long bruteForceMSTWeight(const Graph& g) {
    int n = static_cast<int>(g.names.size());
    int m = static_cast<int>(g.edges.size());
    if (n == 1) return 0;
    long long best = -1;
    for (int mask = 0; mask < (1 << m); mask++) {
        if (__builtin_popcount(mask) != n - 1) continue;
        DSU dsu(n);
        bool ok = true;
        long long sum = 0;
        for (int i = 0; i < m && ok; i++) {
            if (mask & (1 << i)) {
                ok = dsu.unite(g.edges[i].u, g.edges[i].v);
                sum += g.edges[i].weight;
            }
        }
        if (ok && (best == -1 || sum < best)) best = sum;
    }
    return best;
}

// the example graph from the assignment: A=0 B=1 C=2 D=3
static Graph sampleGraph() {
    return makeGraph(4, {{0, 1, 2}, {1, 2, 2}, {0, 2, 3}, {2, 3, 1}, {0, 3, 9}, {1, 3, 7}});
}

// ---------------------------------------------------------------------------
// (1) sample graph
// ---------------------------------------------------------------------------

TEST_CASE("sample graph: MST is a valid spanning tree") {
    Graph g = sampleGraph();
    checkSpanningTreeValid(g, minimumSpanningTree(g));
}

TEST_CASE("sample graph: MST weight is 5 (catches a tree that is spanning but not minimal)") {
    Graph g = sampleGraph();
    MSTResult r = minimumSpanningTree(g);
    CHECK(r.totalWeight == 5);
    CHECK(r.totalWeight == bruteForceMSTWeight(g));
}

TEST_CASE("sample graph: path A->D is valid") {
    Graph g = sampleGraph();
    checkPathValid(g, shortestPath(g, 0, 3), 0, 3);
}

TEST_CASE("sample graph: path A->D has length 4, not 5 like the path along the MST") {
    Graph g = sampleGraph();
    PathResult r = shortestPath(g, 0, 3);
    CHECK(r.totalWeight == 4);
    CHECK(r.vertices.size() == 3);  // A C D
}

TEST_CASE("input graph is not changed by the functions") {
    Graph g = sampleGraph();
    Graph copy = g;
    minimumSpanningTree(g);
    shortestPath(g, 0, 3);
    REQUIRE(g.edges.size() == copy.edges.size());
    for (size_t i = 0; i < g.edges.size(); i++) {
        CHECK(g.edges[i].u == copy.edges[i].u);
        CHECK(g.edges[i].v == copy.edges[i].v);
        CHECK(g.edges[i].weight == copy.edges[i].weight);
    }
    CHECK(g.names == copy.names);
}

// ---------------------------------------------------------------------------
// (2) single vertex
// ---------------------------------------------------------------------------

TEST_CASE("single building: empty tree with weight 0") {
    Graph g = makeGraph(1, {});
    MSTResult r = minimumSpanningTree(g);
    CHECK(r.exists);
    CHECK(r.totalWeight == 0);
    CHECK(r.selectedEdges.empty());
}

TEST_CASE("single building: path from A to itself has one vertex and length 0") {
    Graph g = makeGraph(1, {});
    PathResult r = shortestPath(g, 0, 0);
    CHECK(r.exists);
    CHECK(r.totalWeight == 0);
    REQUIRE(r.vertices.size() == 1);
    CHECK(r.vertices[0] == 0);
}

TEST_CASE("source == target in a bigger graph returns only the source (not a loop through neighbors)") {
    Graph g = sampleGraph();
    PathResult r = shortestPath(g, 2, 2);
    CHECK(r.exists);
    CHECK(r.totalWeight == 0);
    REQUIRE(r.vertices.size() == 1);
    CHECK(r.vertices[0] == 2);
}

// ---------------------------------------------------------------------------
// (3) disconnected, s and t in different components
// ---------------------------------------------------------------------------

TEST_CASE("disconnected, different components: no MST and no path") {
    Graph g = makeGraph(4, {{0, 1, 3}, {2, 3, 4}});
    MSTResult mst = minimumSpanningTree(g);
    CHECK_FALSE(mst.exists);
    CHECK(mst.selectedEdges.empty());  // must not return a partial tree
    CHECK(mst.totalWeight == 0);

    PathResult p = shortestPath(g, 0, 2);
    CHECK_FALSE(p.exists);
    CHECK(p.vertices.empty());
    CHECK(p.totalWeight == 0);
}

TEST_CASE("isolated vertex makes the MST fail even if the rest is connected") {
    Graph g = makeGraph(4, {{0, 1, 1}, {1, 2, 1}, {0, 2, 1}});  // D has no edges
    CHECK_FALSE(minimumSpanningTree(g).exists);
}

// ---------------------------------------------------------------------------
// (4) disconnected, s and t in the same component
// ---------------------------------------------------------------------------

TEST_CASE("disconnected, same component: no MST but Dijkstra still finds the path") {
    // A-B-C triangle and a separate D-E edge
    Graph g = makeGraph(5, {{0, 1, 5}, {1, 2, 1}, {0, 2, 8}, {3, 4, 2}});
    CHECK_FALSE(minimumSpanningTree(g).exists);

    PathResult p = shortestPath(g, 0, 2);
    checkPathValid(g, p, 0, 2);
    CHECK(p.totalWeight == 6);  // A-B-C, not the direct 8
    CHECK(p.totalWeight == bruteForceShortest(g, 0, 2));

    PathResult p2 = shortestPath(g, 4, 3);
    checkPathValid(g, p2, 4, 3);
    CHECK(p2.totalWeight == 2);
}

// ---------------------------------------------------------------------------
// (5) more than one optimal answer
// ---------------------------------------------------------------------------

TEST_CASE("square with equal weights: several MSTs, any one is fine") {
    // A-B-C-D-A, all weights 1 -> 4 different MSTs of weight 3
    Graph g = makeGraph(4, {{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {3, 0, 1}});
    MSTResult r = minimumSpanningTree(g);
    checkSpanningTreeValid(g, r);
    CHECK(r.totalWeight == 3);  // check the weight, not which edges
}

TEST_CASE("square with equal weights: two shortest paths A->C, check length and validity only") {
    Graph g = makeGraph(4, {{0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {3, 0, 1}});
    PathResult r = shortestPath(g, 0, 2);
    checkPathValid(g, r, 0, 2);
    CHECK(r.totalWeight == 2);
    CHECK(r.vertices.size() == 3);  // either A B C or A D C
}

// ---------------------------------------------------------------------------
// (6) shortest path uses several edges although a direct edge exists
// ---------------------------------------------------------------------------

TEST_CASE("direct edge is longer than a path with 3 edges (catches 'take the direct edge')") {
    // A-D directly is 10, A-B-C-D is 3+2+2=7
    Graph g = makeGraph(4, {{0, 3, 10}, {0, 1, 3}, {1, 2, 2}, {2, 3, 2}});
    PathResult r = shortestPath(g, 0, 3);
    checkPathValid(g, r, 0, 3);
    CHECK(r.totalWeight == 7);
    CHECK(r.vertices.size() == 4);
}

TEST_CASE("stale queue entries: a vertex whose distance is improved later") {
    // B is first reached with 10 (A-B), then improved to 3 through C.
    // if the old entry (10, B) is not ignored, D could get a wrong value.
    Graph g = makeGraph(4, {{0, 1, 10}, {0, 2, 1}, {2, 1, 2}, {1, 3, 1}});
    PathResult r = shortestPath(g, 0, 3);
    checkPathValid(g, r, 0, 3);
    CHECK(r.totalWeight == 4);  // A C B D
}

TEST_CASE("MST that is not just the lightest edges at vertex 0 (greedy from the start vertex only)") {
    // a tree that only uses edges touching A would be spanning but heavy
    Graph g = makeGraph(4, {{0, 1, 4}, {0, 2, 4}, {0, 3, 4}, {1, 2, 1}, {2, 3, 1}});
    MSTResult r = minimumSpanningTree(g);
    checkSpanningTreeValid(g, r);
    CHECK(r.totalWeight == 6);
    CHECK(r.totalWeight == bruteForceMSTWeight(g));
}

// ---------------------------------------------------------------------------
// exhaustive checker vs Dijkstra on small graphs
// ---------------------------------------------------------------------------

TEST_CASE("exhaustive checker agrees with Dijkstra on hand-made small graphs") {
    std::vector<Graph> graphs = {
        sampleGraph(),
        makeGraph(1, {}),
        makeGraph(2, {}),
        makeGraph(2, {{0, 1, 7}}),
        makeGraph(4, {{0, 1, 3}, {2, 3, 4}}),
        makeGraph(5, {{0, 1, 5}, {1, 2, 1}, {0, 2, 8}, {3, 4, 2}}),
        makeGraph(5, {{0, 1, 2}, {1, 2, 2}, {2, 3, 2}, {3, 4, 2}, {0, 4, 9}, {1, 3, 3}}),
        makeGraph(5, {{0, 1, 1}, {0, 2, 1}, {0, 3, 1}, {0, 4, 1}, {1, 2, 1}, {3, 4, 1}}),
    };
    for (const Graph& g : graphs) {
        int n = static_cast<int>(g.names.size());
        for (int s = 0; s < n; s++) {
            for (int t = 0; t < n; t++) {
                long long expected = bruteForceShortest(g, s, t);
                PathResult r = shortestPath(g, s, t);
                if (expected == -1) {
                    CHECK_FALSE(r.exists);
                } else {
                    REQUIRE(r.exists);
                    CHECK(r.totalWeight == expected);
                    checkPathValid(g, r, s, t);
                }
            }
        }
    }
}

TEST_CASE("exhaustive checker agrees with Dijkstra on random graphs up to 5 vertices") {
    std::mt19937 rng(12345);  // fixed seed so a failure can be reproduced
    for (int iter = 0; iter < 60; iter++) {
        int n = 1 + static_cast<int>(rng() % 5);
        std::vector<Edge> edges;
        for (int u = 0; u < n; u++) {
            for (int v = u + 1; v < n; v++) {
                if (rng() % 2 == 0) {
                    edges.push_back({u, v, 1 + static_cast<long long>(rng() % 9)});
                }
            }
        }
        Graph g = makeGraph(n, edges);
        for (int s = 0; s < n; s++) {
            for (int t = 0; t < n; t++) {
                long long expected = bruteForceShortest(g, s, t);
                PathResult r = shortestPath(g, s, t);
                CHECK(r.exists == (expected != -1));
                if (expected != -1 && r.exists) {
                    CHECK(r.totalWeight == expected);
                    checkPathValid(g, r, s, t);
                }
            }
        }
        // MST weight against brute force on the same small graphs
        long long bestTree = bruteForceMSTWeight(g);
        MSTResult mst = minimumSpanningTree(g);
        CHECK(mst.exists == (bestTree != -1));
        if (mst.exists) {
            checkSpanningTreeValid(g, mst);
            CHECK(mst.totalWeight == bestTree);
        }
    }
}
