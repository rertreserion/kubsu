#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> graph(n);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w < 0) {
            cout << "Negative weight";
            return 0;}
        graph[u].push_back({ v, w });
        graph[v].push_back({ u, w });}
    int start, finish;
    cin >> start >> finish;
    const long long INF = LLONG_MAX;
    vector<long long> dist(n, INF);
    vector<int> parent(n, -1);
    priority_queue<
        pair<long long, int>,
        vector<pair<long long, int>>,
        greater<pair<long long, int>>
    > pq;
    dist[start] = 0;
    pq.push({ 0, start });
    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();
        if (d != dist[v]) continue;
        for (auto [to, weight] : graph[v]) {
            if (dist[v] + weight < dist[to]) {
                dist[to] = dist[v] + weight;
                parent[to] = v;
                pq.push({ dist[to], to });}}}
    if (dist[finish] == INF) {
        cout << "Path not found";
        return 0;}
    vector<int> path;
    for (int v = finish; v != -1; v = parent[v])
        path.push_back(v);
    reverse(path.begin(), path.end());
    cout << "Distance: " << dist[finish] << "\n";
    for (int v : path)
        cout << v << " ";
    return 0;}