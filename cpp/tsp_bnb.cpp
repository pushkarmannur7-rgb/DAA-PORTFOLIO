#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <random>
#include <climits>

using namespace std;

const int INF = 1000000000;

struct TourState {
    int city;
    int depth;
    int lowerBound;
    vector<vector<int>> reduced;
    vector<int> path;

    bool operator>(const TourState& other) const {
        return lowerBound > other.lowerBound;
    }
};

// Reduces each row and column so at least one 0 exists (when finite entries exist)
int reduceCostMatrix(vector<vector<int>>& mat) {
    int n = (int)mat.size();
    int reductionCost = 0;

    // Row reduction
    for (int i = 0; i < n; i++) {
        int rowMin = INF;
        for (int j = 0; j < n; j++) {
            if (mat[i][j] < rowMin) rowMin = mat[i][j];
        }
        if (rowMin != INF && rowMin > 0) {
            reductionCost += rowMin;
            for (int j = 0; j < n; j++) {
                if (mat[i][j] != INF) mat[i][j] -= rowMin;
            }
        }
    }

    // Column reduction
    for (int j = 0; j < n; j++) {
        int colMin = INF;
        for (int i = 0; i < n; i++) {
            if (mat[i][j] < colMin) colMin = mat[i][j];
        }
        if (colMin != INF && colMin > 0) {
            reductionCost += colMin;
            for (int i = 0; i < n; i++) {
                if (mat[i][j] != INF) mat[i][j] -= colMin;
            }
        }
    }
    return reductionCost;
}

int solveTSPBranchAndBound(const vector<vector<int>>& cost, vector<int>& bestTour, long long& nodesVisited) {
    int n = (int)cost.size();
    nodesVisited = 0;
    bestTour.clear();

    TourState root;
    root.city = 0;
    root.depth = 0;
    root.reduced = cost;
    root.lowerBound = reduceCostMatrix(root.reduced);
    root.path = {0};

    priority_queue<TourState, vector<TourState>, greater<TourState>> pq;
    pq.push(root);

    int bestCost = INF;

    while (!pq.empty()) {
        TourState cur = pq.top();
        pq.pop();
        nodesVisited++;

        if (cur.lowerBound >= bestCost) {
            continue; // Prune branch
        }

        if (cur.depth == n - 1) {
            if (cost[cur.city][0] != INF) {
                bestCost = cur.lowerBound;
                bestTour = cur.path;
                bestTour.push_back(0);
            }
            continue;
        }

        for (int nextCity = 0; nextCity < n; nextCity++) {
            if (cur.reduced[cur.city][nextCity] == INF) continue;

            TourState child;
            child.city = nextCity;
            child.depth = cur.depth + 1;
            child.reduced = cur.reduced;
            child.path = cur.path;
            child.path.push_back(nextCity);

            // Invalidate outgoing row of cur.city and incoming col of nextCity
            for (int k = 0; k < n; k++) {
                child.reduced[cur.city][k] = INF;
                child.reduced[k][nextCity] = INF;
            }
            // Prevent premature return to start city before visiting all cities
            if (child.depth < n - 1) {
                child.reduced[nextCity][0] = INF;
            } else {
                // Only edge back to 0 remains valid
                for (int k = 1; k < n; k++) child.reduced[nextCity][k] = INF;
            }

            int edgeCost = cur.reduced[cur.city][nextCity];
            int stepReduction = reduceCostMatrix(child.reduced);
            child.lowerBound = cur.lowerBound + edgeCost + stepReduction;

            if (child.lowerBound < bestCost) {
                pq.push(child);
            }
        }
    }
    return bestCost;
}

int solveTSPBruteForce(const vector<vector<int>>& cost, vector<int>& bestTour) {
    int n = (int)cost.size();
    vector<int> perm;
    for (int i = 1; i < n; i++) perm.push_back(i);

    int bestCost = INF;
    do {
        int total = 0;
        int prev = 0;
        bool valid = true;
        for (int c : perm) {
            if (cost[prev][c] == INF) { valid = false; break; }
            total += cost[prev][c];
            prev = c;
        }
        if (valid && cost[prev][0] != INF) {
            total += cost[prev][0];
            if (total < bestCost) {
                bestCost = total;
                bestTour = {0};
                bestTour.insert(bestTour.end(), perm.begin(), perm.end());
                bestTour.push_back(0);
            }
        }
    } while (next_permutation(perm.begin(), perm.end()));

    return bestCost;
}

void printTour(const vector<int>& tour, const vector<string>& names) {
    for (size_t i = 0; i < tour.size(); i++) {
        if (i > 0) cout << " -> ";
        cout << names[tour[i]];
    }
}

void runSampleCases() {
    cout << "\n--- Test Case 1: 4-City Symmetric Matrix {P, Q, R, S} ---\n";
    vector<string> names4 = {"P", "Q", "R", "S"};
    vector<vector<int>> m1 = {
        {INF, 12, 18, 22},
        {12, INF, 10, 16},
        {18, 10, INF,  8},
        {22, 16,  8, INF}
    };
    vector<int> t1, b1;
    long long nodes1 = 0;
    int c1 = solveTSPBranchAndBound(m1, t1, nodes1);
    int bf1 = solveTSPBruteForce(m1, b1);
    cout << "Optimal Tour: "; printTour(t1, names4);
    cout << " | Cost: " << c1 << " | Nodes Expanded: " << nodes1
         << " | Matches Brute Force: " << (c1 == bf1 ? "PASS" : "FAIL") << "\n";

    cout << "\n--- Test Case 2: 4-City Asymmetric Matrix {P, Q, R, S} ---\n";
    vector<vector<int>> m2 = {
        {INF, 14,  9, 20},
        {11, INF, 17,  8},
        {15,  7, INF, 13},
        {10, 19,  6, INF}
    };
    vector<int> t2, b2;
    long long nodes2 = 0;
    int c2 = solveTSPBranchAndBound(m2, t2, nodes2);
    int bf2 = solveTSPBruteForce(m2, b2);
    cout << "Optimal Tour: "; printTour(t2, names4);
    cout << " | Cost: " << c2 << " | Nodes Expanded: " << nodes2
         << " | Matches Brute Force: " << (c2 == bf2 ? "PASS" : "FAIL") << "\n";

    cout << "\n--- Test Case 3: 5-City Matrix {P, Q, R, S, T} ---\n";
    vector<string> names5 = {"P", "Q", "R", "S", "T"};
    vector<vector<int>> m3 = {
        {INF, 20, 30, 10, 11},
        {15, INF, 16,  4,  2},
        { 3,  5, INF,  2,  4},
        {19,  6, 18, INF,  3},
        {16,  4,  7, 16, INF}
    };
    vector<int> t3, b3;
    long long nodes3 = 0;
    int c3 = solveTSPBranchAndBound(m3, t3, nodes3);
    int bf3 = solveTSPBruteForce(m3, b3);
    cout << "Optimal Tour: "; printTour(t3, names5);
    cout << " | Cost: " << c3 << " | Nodes Expanded: " << nodes3
         << " | Matches Brute Force: " << (c3 == bf3 ? "PASS" : "FAIL") << "\n";
}

void runBenchmarks() {
    cout << "\n--- Empirical Benchmark: Branch-and-Bound vs Brute Force ---\n";
    cout << left << setw(10) << "Cities"
         << setw(16) << "BnB (ms)"
         << setw(16) << "Brute (ms)"
         << setw(14) << "BnB Nodes"
         << "Verified\n";
    cout << string(64, '-') << "\n";

    mt19937 rng(314);
    uniform_int_distribution<int> wDist(5, 50);

    for (int n = 6; n <= 11; n++) {
        vector<vector<int>> cost(n, vector<int>(n, INF));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j) cost[i][j] = wDist(rng);
            }
        }

        vector<int> tBnb, tBf;
        long long nodes = 0;

        auto t1 = chrono::high_resolution_clock::now();
        int c1 = solveTSPBranchAndBound(cost, tBnb, nodes);
        auto t2 = chrono::high_resolution_clock::now();
        double bnbMs = chrono::duration<double, milli>(t2 - t1).count();

        auto t3 = chrono::high_resolution_clock::now();
        int c2 = solveTSPBruteForce(cost, tBf);
        auto t4 = chrono::high_resolution_clock::now();
        double bfMs = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(10) << n
             << fixed << setprecision(3)
             << setw(16) << bnbMs
             << setw(16) << bfMs
             << setw(14) << nodes
             << (c1 == c2 ? "PASS" : "FAIL") << "\n";
    }
}

int main() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== TSP: Branch-and-Bound ===\n";
        cout << "1. Run Sample Test Cases\n";
        cout << "2. Solve Custom Cost Matrix\n";
        cout << "3. Run Performance Benchmark\n";
        cout << "0. Exit\n";
        cout << "Select option: ";
        if (!(cin >> choice)) break;

        if (choice == 1) {
            runSampleCases();
        } else if (choice == 2) {
            int n;
            cout << "Enter number of cities N: ";
            cin >> n;
            vector<vector<int>> cost(n, vector<int>(n, INF));
            cout << "Enter " << n << "x" << n << " cost matrix (use -1 for INF):\n";
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    int val; cin >> val;
                    cost[i][j] = (val < 0) ? INF : val;
                }
            }
            vector<int> tour;
            long long nodes = 0;
            int opt = solveTSPBranchAndBound(cost, tour, nodes);
            cout << "Optimal Cost: " << opt << "\nTour: ";
            for (size_t i = 0; i < tour.size(); i++) {
                if (i > 0) cout << " -> ";
                cout << tour[i];
            }
            cout << "\n";
        } else if (choice == 3) {
            runBenchmarks();
        }
    }
    return 0;
}
