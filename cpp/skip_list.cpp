#include <iostream>
#include <vector>
#include <set>
#include <chrono>
#include <iomanip>
#include <random>
#include <climits>

using namespace std;

struct SkipNode {
    int key;
    vector<SkipNode*> next;

    SkipNode(int k, int level) : key(k), next(level + 1, nullptr) {}
};

class SkipList {
private:
    int maxLevels;
    int currentLevel;
    SkipNode* head;
    mt19937 rng;
    uniform_real_distribution<double> coin;

    int randomLevel() {
        int lvl = 0;
        while (coin(rng) < 0.5 && lvl < maxLevels) {
            lvl++;
        }
        return lvl;
    }

public:
    SkipList(int maxLvl = 16, unsigned int seed = 77)
        : maxLevels(maxLvl), currentLevel(0), rng(seed), coin(0.0, 1.0) {
        head = new SkipNode(INT_MIN, maxLevels);
    }

    ~SkipList() {
        SkipNode* cur = head;
        while (cur != nullptr) {
            SkipNode* nxt = cur->next[0];
            delete cur;
            cur = nxt;
        }
    }

    bool searchKey(int target) const {
        SkipNode* cur = head;
        for (int lvl = currentLevel; lvl >= 0; lvl--) {
            while (cur->next[lvl] != nullptr && cur->next[lvl]->key < target) {
                cur = cur->next[lvl];
            }
        }
        cur = cur->next[0];
        return (cur != nullptr && cur->key == target);
    }

    void insertKey(int key) {
        vector<SkipNode*> predecessors(maxLevels + 1, nullptr);
        SkipNode* cur = head;

        for (int lvl = currentLevel; lvl >= 0; lvl--) {
            while (cur->next[lvl] != nullptr && cur->next[lvl]->key < key) {
                cur = cur->next[lvl];
            }
            predecessors[lvl] = cur;
        }

        cur = cur->next[0];
        if (cur != nullptr && cur->key == key) {
            return; // Ignore duplicate keys
        }

        int newLvl = randomLevel();
        if (newLvl > currentLevel) {
            for (int lvl = currentLevel + 1; lvl <= newLvl; lvl++) {
                predecessors[lvl] = head;
            }
            currentLevel = newLvl;
        }

        SkipNode* node = new SkipNode(key, newLvl);
        for (int lvl = 0; lvl <= newLvl; lvl++) {
            node->next[lvl] = predecessors[lvl]->next[lvl];
            predecessors[lvl]->next[lvl] = node;
        }
    }

    bool deleteKey(int key) {
        vector<SkipNode*> predecessors(maxLevels + 1, nullptr);
        SkipNode* cur = head;

        for (int lvl = currentLevel; lvl >= 0; lvl--) {
            while (cur->next[lvl] != nullptr && cur->next[lvl]->key < key) {
                cur = cur->next[lvl];
            }
            predecessors[lvl] = cur;
        }

        SkipNode* target = cur->next[0];
        if (target == nullptr || target->key != key) {
            return false;
        }

        for (int lvl = 0; lvl <= currentLevel; lvl++) {
            if (predecessors[lvl]->next[lvl] != target) break;
            predecessors[lvl]->next[lvl] = target->next[lvl];
        }
        delete target;

        while (currentLevel > 0 && head->next[currentLevel] == nullptr) {
            currentLevel--;
        }
        return true;
    }

    void displayLevels() const {
        for (int lvl = currentLevel; lvl >= 0; lvl--) {
            cout << "  L" << lvl << ": HEAD";
            SkipNode* cur = head->next[lvl];
            while (cur != nullptr) {
                cout << " -> " << cur->key;
                cur = cur->next[lvl];
            }
            cout << " -> NULL\n";
        }
    }
};

void runSampleCases() {
    SkipList sl(8, 42);
    vector<int> keys = {5, 12, 19, 27, 34, 48, 56, 63};
    for (int k : keys) sl.insertKey(k);

    cout << "\n--- Test Case 1: Build Skip List for {5, 12, 19, 27, 34, 48, 56, 63} ---\n";
    sl.displayLevels();

    cout << "\n--- Test Case 2: Search Operations ---\n";
    cout << "Search 27: " << (sl.searchKey(27) ? "FOUND (PASS)" : "NOT FOUND (FAIL)") << "\n";
    cout << "Search 40: " << (!sl.searchKey(40) ? "NOT FOUND (PASS)" : "FOUND (FAIL)") << "\n";

    cout << "\n--- Test Case 3: Delete 19 and 48 ---\n";
    bool d1 = sl.deleteKey(19);
    bool d2 = sl.deleteKey(48);
    cout << "Delete 19: " << (d1 ? "REMOVED" : "MISSING")
         << ", Delete 48: " << (d2 ? "REMOVED" : "MISSING") << "\n";
    cout << "Search 19 after delete: " << (!sl.searchKey(19) ? "NOT FOUND (PASS)" : "FOUND (FAIL)") << "\n";
    sl.displayLevels();
}

void runBenchmarks() {
    cout << "\n--- Empirical Benchmark: Skip List vs std::set (Insert + Search) ---\n";
    cout << left << setw(10) << "N"
         << setw(18) << "SkipList (ms)"
         << setw(18) << "std::set (ms)"
         << "Verified\n";
    cout << string(54, '-') << "\n";

    mt19937 rng(2026);
    vector<int> sizes = {1000, 5000, 10000, 25000, 50000};

    for (int n : sizes) {
        vector<int> data(n);
        uniform_int_distribution<int> dist(1, n * 10);
        for (int i = 0; i < n; i++) data[i] = dist(rng);

        SkipList sl(16, 99);
        auto t1 = chrono::high_resolution_clock::now();
        for (int x : data) sl.insertKey(x);
        int hits1 = 0;
        for (int x : data) if (sl.searchKey(x)) hits1++;
        auto t2 = chrono::high_resolution_clock::now();
        double slMs = chrono::duration<double, milli>(t2 - t1).count();

        set<int> rbTree;
        auto t3 = chrono::high_resolution_clock::now();
        for (int x : data) rbTree.insert(x);
        int hits2 = 0;
        for (int x : data) if (rbTree.count(x)) hits2++;
        auto t4 = chrono::high_resolution_clock::now();
        double setMs = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(10) << n
             << fixed << setprecision(3)
             << setw(18) << slMs
             << setw(18) << setMs
             << (hits1 == n && hits2 == n ? "PASS" : "FAIL") << "\n";
    }
}

int main() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Skip List (Insert, Search, Delete) ===\n";
        cout << "1. Run Sample Test Cases\n";
        cout << "2. Interactive Skip List\n";
        cout << "3. Run Performance Benchmark\n";
        cout << "0. Exit\n";
        cout << "Select option: ";
        if (!(cin >> choice)) break;

        if (choice == 1) {
            runSampleCases();
        } else if (choice == 2) {
            SkipList sl;
            int op = -1, key;
            while (op != 0) {
                cout << "1:Insert  2:Search  3:Delete  4:Print  0:Back -> ";
                cin >> op;
                if (op == 1) { cin >> key; sl.insertKey(key); }
                else if (op == 2) { cin >> key; cout << (sl.searchKey(key) ? "Found\n" : "Not Found\n"); }
                else if (op == 3) { cin >> key; cout << (sl.deleteKey(key) ? "Deleted\n" : "Not Found\n"); }
                else if (op == 4) { sl.displayLevels(); }
            }
        } else if (choice == 3) {
            runBenchmarks();
        }
    }
    return 0;
}
