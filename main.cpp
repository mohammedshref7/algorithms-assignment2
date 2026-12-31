#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "Algorithms.h"

namespace {

struct PrintedEdge {
    std::string a;
    std::string b;
    long long w;
};

void printMST(const Graph& graph, const MSTResult& mst) {
    std::cout << "MST\n";
    if (!mst.exists) {
        std::cout << "NONE\n";
        return;
    }
    std::vector<PrintedEdge> rows;
    for (const Edge& e : mst.selectedEdges) {
        std::string a = graph.names[e.u];
        std::string b = graph.names[e.v];
        if (b < a) {
            std::swap(a, b);
        }
        rows.push_back({a, b, e.weight});
    }
    // sort by weight, ties by the pair of names
    std::sort(rows.begin(), rows.end(), [](const PrintedEdge& x, const PrintedEdge& y) {
        if (x.w != y.w) return x.w < y.w;
        if (x.a != y.a) return x.a < y.a;
        return x.b < y.b;
    });
    std::cout << mst.totalWeight << " " << rows.size() << "\n";
    for (const PrintedEdge& r : rows) {
        std::cout << r.a << " " << r.b << " " << r.w << "\n";
    }
}

void printPath(const Graph& graph, const PathResult& path) {
    std::cout << "DIJKSTRA\n";
    if (!path.exists) {
        std::cout << "NO_PATH\n";
        return;
    }
    std::cout << path.totalWeight << " " << path.vertices.size() - 1 << "\n";
    for (size_t i = 0; i < path.vertices.size(); i++) {
        if (i > 0) std::cout << " ";
        std::cout << graph.names[path.vertices[i]];
    }
    std::cout << "\n";
}

}  // namespace

int main() {
    int n = 0;
    int m = 0;
    if (!(std::cin >> n >> m)) {
        return 1;
    }

    Graph graph;
    std::unordered_map<std::string, int> idOf;
    for (int i = 0; i < n; i++) {
        std::string name;
        std::cin >> name;
        idOf[name] = i;
        graph.names.push_back(name);
    }
    for (int i = 0; i < m; i++) {
        std::string a, b;
        long long w;
        std::cin >> a >> b >> w;
        graph.edges.push_back({idOf[a], idOf[b], w});
    }
    std::string s, t;
    std::cin >> s >> t;

    MSTResult mst = minimumSpanningTree(graph);
    PathResult path = shortestPath(graph, idOf[s], idOf[t]);

    printMST(graph, mst);
    printPath(graph, path);
    return 0;
}
