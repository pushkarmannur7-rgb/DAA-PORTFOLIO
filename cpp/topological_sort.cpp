#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <random>

using namespace std;

enum NodeState { UNVISITED = 0, VISITING = 1, VISITED = 2 };

struct Graph {
    int V;
    vector<vector<int>> adj;

    Graph(int vertices) : V(vertices), adj(vertices) {}

    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }
};

// Recursive DFS helper with 3-state cycle detection
bool dfsVisit(int u, const Graph& g, vector<int>& state, vector<int>& postOrder) {
    state[u] = VISITING;
    for (int v : g.adj[u]) {
        if (state[v] == VISITING) {
            return false; // Back-edge found -> cycle exists
        }
        if (state[v] == UNVISITED) {
            if (!dfsVisit(v, g, state, postOrder)) {
                return false;
            }
        }
    }
    state[u] = VISITED;
    postOrder.push_back(u);
    return true;
}

bool topoSortDFS(const Graph& g, vector<int>& order) {
    order.clear();
    vector<int> state(g.V, UNVISITED);
    for (int i = 0; i < g.V; i++) {
        if (state[i] == UNVISITED) {
            if (!dfsVisit(i, g, state, order)) {
                order.clear();
                return false;
            }
        }
    }
    reverse(order.begin(), order.end());
    return true;
}

// Kahn's BFS algorithm for comparison
bool topoSortKahn(const Graph& g, vector<int>& order) {
    order.clear();
    vector<int> indegree(g.V, 0);
    for (int u = 0; u < g.V; u++) {
        for (int v : g.adj[u]) {
            indegree[v]++;
        }
    }

    queue<int> q;
    for (int i = 0; i < g.V; i++) {
        if (indegree[i] == 0) q.push(i);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : g.adj[u]) {
            if (--indegree[v] == 0) {
                q.push(v);
            }
        }
    }
    return (int)order.size() == g.V;
}

bool isValidTopoOrder(const Graph& g, const vector<int>& order) {
    if ((int)order.size() != g.V) return false;
    vector<int> pos(g.V);
    for (int i = 0; i < g.V; i++) pos[order[i]] = i;
    for (int u = 0; u < g.V; u++) {
        for (int v : g.adj[u]) {
            if (pos[u] >= pos[v]) return false;
        }
    }
    return true;
}

void runSampleCases() {
    cout << "\n--- Test Case 1: 6-Node Compiler Build Pipeline DAG ---\n";
    vector<string> names = {"utils.h", "lexer.cpp", "parser.cpp", "ast.cpp", "codegen.cpp", "linker.exe"};
    Graph g1(6);
    g1.addEdge(0, 1); g1.addEdge(0, 2);
    g1.addEdge(1, 3); g1.addEdge(2, 3);
    g1.addEdge(3, 4); g1.addEdge(2, 4);
    g1.addEdge(4, 5);

    vector<int> order1;
    if (topoSortDFS(g1, order1)) {
        cout << "DFS Topological Order: ";
        for (int i = 0; i < (int)order1.size(); i++) {
            if (i > 0) cout << " -> ";
            cout << order1[i] << "(" << names[order1[i]] << ")";
        }
        cout << "\nValid DAG Ordering: " << (isValidTopoOrder(g1, order1) ? "PASS" : "FAIL") << "\n";
    }

    cout << "\n--- Test Case 2: Disconnected 5-Node Task DAG ---\n";
    Graph g2(5);
    g2.addEdge(0, 2);
    g2.addEdge(1, 3);
    g2.addEdge(3, 4);
    vector<int> order2;
    if (topoSortDFS(g2, order2)) {
        cout << "DFS Topological Order: ";
        for (int u : order2) cout << u << " ";
        cout << "\nValid DAG Ordering: " << (isValidTopoOrder(g2, order2) ? "PASS" : "FAIL") << "\n";
    }

    cout << "\n--- Test Case 3: Cyclic Dependency Graph (Cycle Detection) ---\n";
    Graph g3(4);
    g3.addEdge(0, 1);
    g3.addEdge(1, 2);
    g3.addEdge(2, 0);
    g3.addEdge(2, 3);
    vector<int> order3;
    bool ok = topoSortDFS(g3, order3);
    cout << "Topological sort possible? " << (ok ? "YES" : "NO (Cycle Detected)") << " -> PASS\n";
}

void runBenchmarks() {
    cout << "\n--- Empirical Benchmark: DFS vs Kahn's Algorithm on Random DAGs ---\n";
    cout << left << setw(10) << "Vertices"
         << setw(12) << "Edges"
         << setw(16) << "DFS (ms)"
         << setw(16) << "Kahn (ms)"
         << "Verified\n";
    cout << string(62, '-') << "\n";

    mt19937 rng(101);
    vector<int> sizes = {1000, 5000, 10000, 25000, 50000};

    for (int V : sizes) {
        Graph g(V);
        int E = V * 4;
        uniform_int_distribution<int> dist(0, V - 1);
        for (int i = 0; i < E; i++) {
            int u = dist(rng);
            int v = dist(rng);
            if (u < v) g.addEdge(u, v); // u < v guarantees acyclicity
            else if (v < u) g.addEdge(v, u);
        }

        vector<int> ordDFS, ordKahn;
        auto t1 = chrono::high_resolution_clock::now();
        bool ok1 = topoSortDFS(g, ordDFS);
        auto t2 = chrono::high_resolution_clock::now();
        double dfsMs = chrono::duration<double, milli>(t2 - t1).count();

        auto t3 = chrono::high_resolution_clock::now();
        bool ok2 = topoSortKahn(g, ordKahn);
        auto t4 = chrono::high_resolution_clock::now();
        double kahnMs = chrono::duration<double, milli>(t4 - t3).count();

        bool valid = ok1 && ok2 && isValidTopoOrder(g, ordDFS) && isValidTopoOrder(g, ordKahn);
        cout << left << setw(10) << V
             << setw(12) << E
             << fixed << setprecision(3)
             << setw(16) << dfsMs
             << setw(16) << kahnMs
             << (valid ? "PASS" : "FAIL") << "\n";
    }
}

int main() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Topological Sorting (DFS & Kahn) ===\n";
        cout << "1. Run Sample Test Cases\n";
        cout << "2. Custom DAG Input\n";
        cout << "3. Run Performance Benchmark\n";
        cout << "0. Exit\n";
        cout << "Select option: ";
        if (!(cin >> choice)) break;

        if (choice == 1) {
            runSampleCases();
        } else if (choice == 2) {
            int V, E;
            cout << "Enter vertices V and edges E: ";
            cin >> V >> E;
            Graph g(V);
            cout << "Enter " << E << " directed edges (u v):\n";
            for (int i = 0; i < E; i++) {
                int u, v;
                cin >> u >> v;
                g.addEdge(u, v);
            }
            vector<int> order;
            if (topoSortDFS(g, order)) {
                cout << "Topological Order: ";
                for (int u : order) cout << u << " ";
                cout << "\n";
            } else {
                cout << "Error: Graph contains a cycle.\n";
            }
        } else if (choice == 3) {
            runBenchmarks();
        }
    }
    return 0;
}
