#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

/**
 * Читает граф из стандартного ввода.
 * Возвращает список смежности для неориентированного графа.
 */
vector<vector<int>> readGraph(int vertexCount, int edgeCount) {
    vector<vector<int>> adjacencyList(vertexCount);
    for (int i = 0; i < edgeCount; ++i) {
        int from, to;
        cin >> from >> to;
        adjacencyList[from].push_back(to);
        adjacencyList[to].push_back(from);
    }
    return adjacencyList;
}

/**
 * Выполняет поиск в ширину (BFS) от startVertex до finishVertex.
 * Возвращает массив предков: parent[v] — вершина, из которой пришли в v.
 * Если finishVertex недостижима, parent[finishVertex] останется -1.
 */
vector<int> findShortestPathParents(const vector<vector<int>>& adjacencyList,
    int startVertex, int finishVertex) {
    const int vertexCount = static_cast<int>(adjacencyList.size());
    vector<int> parent(vertexCount, -1);
    queue<int> bfsQueue;

    parent[startVertex] = startVertex;
    bfsQueue.push(startVertex);

    while (!bfsQueue.empty()) {
        int currentVertex = bfsQueue.front();
        bfsQueue.pop();

        // Досрочно прекращаем поиск, если достигли целевой вершины
        if (currentVertex == finishVertex) {
            break;
        }

        for (int neighbor : adjacencyList[currentVertex]) {
            if (parent[neighbor] == -1) {
                parent[neighbor] = currentVertex;
                bfsQueue.push(neighbor);
            }
        }
    }

    return parent;
}

/**
 * Восстанавливает путь от startVertex до finishVertex по массиву предков.
 * Предполагается, что finishVertex достижима.
 */
vector<int> reconstructPath(const vector<int>& parent, int startVertex, int finishVertex) {
    vector<int> path;
    for (int vertex = finishVertex; vertex != startVertex; vertex = parent[vertex]) {
        path.push_back(vertex);
    }
    path.push_back(startVertex);
    reverse(path.begin(), path.end());
    return path;
}

/**
 * Выводит вершины пути через пробел.
 */
void printPath(const vector<int>& path) {
    for (int vertex : path) {
        cout << vertex << " ";
    }
}

int main() {
    int vertexCount, edgeCount;
    cin >> vertexCount >> edgeCount;

    vector<vector<int>> adjacencyList = readGraph(vertexCount, edgeCount);

    int startVertex, finishVertex;
    cin >> startVertex >> finishVertex;

    vector<int> parent = findShortestPathParents(adjacencyList, startVertex, finishVertex);

    if (parent[finishVertex] == -1) {
        cout << "Path not found";
        return 0;
    }

    vector<int> path = reconstructPath(parent, startVertex, finishVertex);
    printPath(path);

    return 0;
}