#include <algorithm>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <string>
#include <utility>
#include <vector>

namespace {
    constexpr const char* kNegativeWeightMessage = "Negative weight";
    constexpr const char* kPathNotFoundMessage = "Path not found";
    constexpr long long kInfinity = std::numeric_limits<long long>::max();
    using Vertex = int;
    using Weight = long long;
    struct Edge {Vertex to = 0;Weight weight = 0;};
    using AdjacencyList = std::vector<std::vector<Edge>>;
    struct GraphInput {
        int vertex_count = 0; int edge_count = 0;
        AdjacencyList adjacency;
        Vertex start = 0; Vertex finish = 0;};
    struct ShortestPathResult {Weight distance = kInfinity;std::vector<Vertex> path;};
    bool is_valid_vertex(Vertex vertex, int vertex_count) {
        return vertex >= 0 && vertex < vertex_count;}
    bool read_graph(std::istream& in, GraphInput& input) {
        if (!(in >> input.vertex_count >> input.edge_count)) {return false;}
        if (input.vertex_count < 0 || input.edge_count < 0) {return false;}
        input.adjacency.resize(input.vertex_count);
        std::vector<int> degree(input.vertex_count, 0);
        std::vector<std::pair<std::pair<Vertex, Vertex>, Weight>> edges;
        edges.reserve(input.edge_count);
        for (int i = 0; i < input.edge_count; ++i) {
            Vertex from = 0, to = 0;
            Weight weight = 0;
            if (!(in >> from >> to >> weight)) {return false;}
            if (weight < 0) {
                std::cout << kNegativeWeightMessage;
                return false;}
            if (!is_valid_vertex(from, input.vertex_count) ||
                !is_valid_vertex(to, input.vertex_count)){return false;}
            edges.push_back({ {from, to}, weight });
            ++degree[from];
            ++degree[to];}
        for (Vertex v = 0; v < input.vertex_count; ++v) {
            input.adjacency[v].reserve(degree[v]);}
        for (const auto& [endpoints, weight] : edges) {
            const auto [from, to] = endpoints;
            input.adjacency[from].push_back({ to, weight });
            input.adjacency[to].push_back({ from, weight });}
        if (!(in >> input.start >> input.finish)) {return false;}
        return is_valid_vertex(input.start, input.vertex_count) &&
            is_valid_vertex(input.finish, input.vertex_count);}
    std::vector<Vertex> build_path(const std::vector<Vertex>& parent, Vertex finish) {
        std::vector<Vertex> path;
        for (Vertex v = finish; v != -1; v = parent[v]) {path.push_back(v);}
        std::reverse(path.begin(), path.end());
        return path;}
    ShortestPathResult dijkstra(const AdjacencyList& adjacency, Vertex start, Vertex finish) {
        const int vertex_count = static_cast<int>(adjacency.size());
        std::vector<Weight> dist(vertex_count, kInfinity);
        std::vector<Vertex> parent(vertex_count, -1);
        using QueueItem = std::pair<Weight, Vertex>;
        std::priority_queue<QueueItem, std::vector<QueueItem>, std::greater<QueueItem>> pq;
        dist[start] = 0;
        pq.emplace(0, start);
        while (!pq.empty()) {
            const auto [current_dist, vertex] = pq.top();
            pq.pop();
            if (vertex == finish) {break;}
            if (current_dist > dist[vertex]) {continue;}
            for (const auto& [neighbor, edge_weight] : adjacency[vertex]) {
                const Weight candidate = dist[vertex] + edge_weight;
                if (candidate < dist[neighbor]) {
                    dist[neighbor] = candidate;
                    parent[neighbor] = vertex;
                    pq.emplace(candidate, neighbor);}}}
        ShortestPathResult result;
        if (dist[finish] != kInfinity) {
            result.distance = dist[finish];
            result.path = build_path(parent, finish);}
        return result;}
    void print_result(const ShortestPathResult& result) {
        std::string output = "Distance: " + std::to_string(result.distance) + "\n";
        for (const Vertex vertex : result.path) {
            output += std::to_string(vertex);
            output += ' ';}
        std::cout << output;}}
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    GraphInput input;
    if (!read_graph(std::cin, input)) {return 0;}
    const ShortestPathResult result = dijkstra(input.adjacency, input.start, input.finish);
    if (result.path.empty()) {std::cout << kPathNotFoundMessage;return 0;}
    print_result(result);
    return 0;
}