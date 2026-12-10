#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
vector<vector<int>> readGraph(int vertexCount, int edgeCount) {
    vector<vector<int>> adjacencyList(vertexCount);
    for (int i = 0; i < edgeCount; ++i) {
        int from, to;
        cin >> from >> to;
        adjacencyList[from].push_back(to);
        adjacencyList[to].push_back(from);}
    return adjacencyList;}
vector<int> findShortestPathParents(const vector<vector<int>>& adjacencyList,
    int startVertex, int finishVertex) {
    const int vertexCount = static_cast<int>(adjacencyList.size());
    vector<int> parent(vertexCount, -1);
    vector<int> bfsQueue;
    bfsQueue.reserve(vertexCount);
    size_t head = 0;
    parent[startVertex] = startVertex;
    bfsQueue.push_back(startVertex);
    while (head < bfsQueue.size()) {
        const int currentVertex = bfsQueue[head++];
        if (currentVertex == finishVertex) {break;}
        for (const int neighbor : adjacencyList[currentVertex]) {
            if (parent[neighbor] == -1) {
                parent[neighbor] = currentVertex;
                bfsQueue.push_back(neighbor);}}}
    return parent;}
vector<int> reconstructPath(const vector<int>& parent, int startVertex, int finishVertex) {
    vector<int> path;
    for (int vertex = finishVertex; vertex != startVertex; vertex = parent[vertex]) {
        path.push_back(vertex);}
    path.push_back(startVertex);
    reverse(path.begin(), path.end());
    return path;}
void printPath(const vector<int>& path) {
    for (const int vertex : path) {cout << vertex << " ";}}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int vertexCount, edgeCount;
    cin >> vertexCount >> edgeCount;
    vector<vector<int>> adjacencyList = readGraph(vertexCount, edgeCount);
    int startVertex, finishVertex;
    cin >> startVertex >> finishVertex;
    vector<int> parent = findShortestPathParents(adjacencyList, startVertex, finishVertex);
    if (parent[finishVertex] == -1) {
        cout << "Path not found";
        return 0;}
    vector<int> path = reconstructPath(parent, startVertex, finishVertex);
    printPath(path);
    return 0;}