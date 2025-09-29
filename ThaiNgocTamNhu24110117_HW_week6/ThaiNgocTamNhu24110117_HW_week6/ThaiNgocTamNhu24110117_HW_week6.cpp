// ThaiNgocTamNhu24110117_HW_week6.cpp

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <algorithm>
#include <queue>
#include <limits>

using namespace std;

const int MAX_VERTICES = 100;

struct Edge {
    int src, dest, weight;
    Edge(int s = 0, int d = 0, int w = 0) : src(s), dest(d), weight(w) {}
    bool operator<(const Edge& other) const {
        return weight < other.weight;
    }
};

class DisjointSet {
    vector<int> parent, rank;
public:
    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n);
        for (int i = 0; i < n; i++) {
            parent[i] = i;
            rank[i] = 0;
        }
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return;
        if (rank[px] < rank[py])
            parent[px] = py;
        else if (rank[px] > rank[py])
            parent[py] = px;
        else {
            parent[py] = px;
            rank[px]++;
        }
    }
};

class Graph {
    int V;
    vector<vector<pair<int, int>>> adj; 
    vector<Edge> edges;                  
    vector<string> vertexNames;         

public:
    Graph(int vertices) : V(vertices) {
        adj.resize(vertices);
        vertexNames.resize(vertices);
    }

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back(Edge(u, v, w));
    }

    void setVertexName(int index, const string& name) {
        vertexNames[index] = name;
    }

    string getVertexName(int index) const {
        return vertexNames[index];
    }

    vector<Edge> primMST() {
        vector<Edge> result;
        vector<bool> visited(V, false);
        vector<int> key(V, numeric_limits<int>::max());
        vector<int> parent(V, -1);
        
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        key[0] = 0;
        pq.push({0, 0}); 

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();
            
            if (visited[u]) continue;
            visited[u] = true;

            if (parent[u] != -1) {
                result.push_back(Edge(parent[u], u, key[u]));
            }

            for (auto& neighbor : adj[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;

                if (!visited[v] && weight < key[v]) {
                    parent[v] = u;
                    key[v] = weight;
                    pq.push({key[v], v});
                }
            }
        }

        return result;
    }

    vector<Edge> kruskalMST() {
        vector<Edge> result;
        sort(edges.begin(), edges.end());  
        DisjointSet ds(V);

        for (const Edge& edge : edges) {
            int set1 = ds.find(edge.src);
            int set2 = ds.find(edge.dest);

            if (set1 != set2) {
                result.push_back(edge);
                ds.unite(set1, set2);
            }
        }

        return result;
    }

    static Graph readFromFile(const string& filename) {
        ifstream file(filename);
        int V, E;
        file >> V;
        Graph graph(V);

        for (int i = 0; i < V; i++) {
            string name;
            file >> name;
            graph.setVertexName(i, name);
        }

        file >> E;
        for (int i = 0; i < E; i++) {
            int u, v, w;
            file >> u >> v >> w;
            graph.addEdge(u-1, v-1, w); 
        }

        return graph;
    }

    static void printMST(const vector<Edge>& mst, const Graph& graph) {
        int totalWeight = 0;
        cout << "Edges in MST:" << endl;
        for (const Edge& edge : mst) {
            cout << graph.getVertexName(edge.src) << " - " 
                 << graph.getVertexName(edge.dest) << " : " 
                 << edge.weight << endl;
            totalWeight += edge.weight;
        }
        cout << "Total MST weight: " << totalWeight << endl;
    }
};

int main() {
    try {
        Graph graph = Graph::readFromFile("graph.txt");
        
        cout << "Using Prim's Algorithm:" << endl;
        vector<Edge> primMST = graph.primMST();
        Graph::printMST(primMST, graph);
        
        cout << "\nUsing Kruskal's Algorithm:" << endl;
        vector<Edge> kruskalMST = graph.kruskalMST();
        Graph::printMST(kruskalMST, graph);
    }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
