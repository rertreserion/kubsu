#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;
struct Edge {int to; int weight;};
bool readGraph(int n, int m, vector<vector<Edge>>& graph) {
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w < 0) {
            cout << "Negative weight";
            return false;}
        graph[u].push_back({ v, w });
        graph[v].push_back({ u, w });}
    return true;}
void dijkstra(const vector<vector<Edge>>& graph, int start,
    vector<long long>& dist, vector<int>& parent) {
    const long long INF = LLONG_MAX;
    dist.assign(graph.size(), INF);
    parent.assign(graph.size(), -1);
    using QueueItem = pair<long long, int>;
    priority_queue<QueueItem, vector<QueueItem>, greater<QueueItem>> pq;
    dist[start] = 0;
    pq.push({ 0, start });
    while (!pq.empty()) {
        auto [currentDist, v] = pq.top();
        pq.pop();
        if (currentDist != dist[v]) continue;
        if (dist[v] == INF) continue;
        for (const Edge& edge : graph[v]) {
            long long newDist = dist[v] + edge.weight;
            if (newDist < dist[edge.to]) {
                dist[edge.to] = newDist;
                parent[edge.to] = v;
                pq.push({ newDist, edge.to });}}}}
vector<int> buildPath(const vector<int>& parent, int start, int finish) {
    vector<int> path;
    path.reserve(parent.size())
    for (int v = finish; v != -1 && path.size() <= parent.size(); v = parent[v]) {path.push_back(v);}
    reverse(path.begin(), path.end());
    if (path.empty() || path.front() != start || path.size() > parent.size()) {return {};}
    return path;}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<Edge>> graph(n);
    if (!readGraph(n, m, graph)) {return 0;}
    int start, finish;
    cin >> start >> finish;
    vector<long long> dist;
    vector<int> parent;
    dijkstra(graph, start, dist, parent);
    const long long INF = LLONG_MAX;
    if (dist[finish] == INF) {
        cout << "Path not found";
        return 0;}
    vector<int> path = buildPath(parent, start, finish);
    cout << "Distance: " << dist[finish] << "\n";
    for (int v : path) {
        cout << v << " ";}
    return 0;}