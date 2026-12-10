#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> graph(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    int start, finish;
    cin >> start >> finish;

    vector<int> parent(n, -1);
    queue<int> q;

    q.push(start);
    parent[start] = start;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        if (v == finish) break;

        for (int to : graph[v]) {
            if (parent[to] == -1) {
                parent[to] = v;
                q.push(to);
            }
        }
    }

    if (parent[finish] == -1) {
        cout << "Path not found";
        return 0;
    }

    vector<int> path;
    for (int v = finish; v != start; v = parent[v])
        path.push_back(v);

    path.push_back(start);
    reverse(path.begin(), path.end());

    for (int v : path)
        cout << v << " ";

    return 0;
}