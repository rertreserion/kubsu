#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;
vector<vector<int>> readGraph(int& vertexCount, int& edgeCount) {
    cin >> vertexCount >> edgeCount;
    vector<vector<int>> graph(vertexCount);
    for (int i = 0; i < edgeCount; ++i) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    return graph;
}
void bfs(const vector<vector<int>>& graph, int start, vector<int>& parent) {
    const int vertexCount = static_cast<int>(graph.size());
    parent.assign(vertexCount, -1);
    queue<int> q;
    q.push(start);
    parent[start] = start; // себя помечаем, чтобы не зашли повторно
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int to : graph[v]) {
            if (parent[to] == -1) { // вершину ещё не посещали
                parent[to] = v;
                q.push(to);
            }
        }
    }
}
vector<int> buildPath(const vector<int>& parent, int start, int finish) {
    if (parent[finish] == -1) {
        return {};
    }
    vector<int> path;
    for (int v = finish; v != start; v = parent[v]) {
        path.push_back(v);
    }
    path.push_back(start);
    reverse(path.begin(), path.end());
    return path;
}
int main() {
    int vertexCount, edgeCount;
    vector<vector<int>> graph = readGraph(vertexCount, edgeCount);
    int start, finish;
    cin >> start >> finish;
    vector<int> parent;
    bfs(graph, start, parent);
    vector<int> path = buildPath(parent, start, finish);
    if (path.empty()) {
        cout << "Path not found";
        return 0;
    }
    for (int v : path) {
        cout << v << " ";
    }
    return 0;
}