#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
vector<vector<int>> readGraph(int& vertexCount, int& edgeCount) {
    cin >> vertexCount >> edgeCount;
    vector<vector<int>> graph(vertexCount);
    for (int i = 0; i < edgeCount; ++i) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);}
    return graph;}
void bfs(const vector<vector<int>>& graph, int start, int finish, vector<int>& parent) {
    parent.assign(graph.size(), -1);
    if (start == finish) {
        parent[start] = start;
        return;}
    vector<int> queue;
    queue.reserve(graph.size());
    queue.push_back(start);
    parent[start] = start;
    for (size_t head = 0; head < queue.size(); ++head) {
        int v = queue[head];
        for (int to : graph[v]) {
            if (parent[to] == -1) {
                parent[to] = v;
                if (to == finish) {return;}
                queue.push_back(to);}}}}
vector<int> buildPath(const vector<int>& parent, int start, int finish) {
    if (parent[finish] == -1) {return {};}
    vector<int> path;
    for (int v = finish; v != start; v = parent[v]) {path.push_back(v);}
    path.push_back(start);
    reverse(path.begin(), path.end());
    return path;}
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int vertexCount, edgeCount;
    vector<vector<int>> graph = readGraph(vertexCount, edgeCount);
    int start, finish;
    cin >> start >> finish;
    vector<int> parent;
    bfs(graph, start, finish, parent);
    vector<int> path = buildPath(parent, start, finish);
    if (path.empty()) {
        cout << "Path not found";
        return 0;}
    string output;
    for (int v : path) {
        output += to_string(v);
        output += ' ';}
    cout << output;
    return 0;}