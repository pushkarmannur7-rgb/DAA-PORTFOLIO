#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include <utility>

using namespace std;

// 1. Subsets via Bitmasking (0 to 2^n - 1)
long long generateSubsetsBitmask(const vector<string>& items, bool display) {
    int n = (int)items.size();
    long long totalMasks = 1LL << n;
    long long count = 0;

    for (long long mask = 0; mask < totalMasks; mask++) {
        count++;
        if (display) {
            cout << "  {";
            bool first = true;
            for (int bit = 0; bit < n; bit++) {
                if (mask & (1LL << bit)) {
                    if (!first) cout << ", ";
                    cout << items[bit];
                    first = false;
                }
            }
            cout << "}\n";
        }
    }
    return count;
}

// 2. k-Combinations via Recursive Backtracking
void combBacktrack(const vector<string>& items, int startIdx, int k,
                   vector<string>& current, long long& count, bool display) {
    if ((int)current.size() == k) {
        count++;
        if (display) {
            cout << "  (";
            for (int i = 0; i < k; i++) {
                if (i > 0) cout << ", ";
                cout << current[i];
            }
            cout << ")\n";
        }
        return;
    }

    int n = (int)items.size();
    // Prune branches that cannot reach size k
    int needed = k - (int)current.size();
    for (int i = startIdx; i <= n - needed; i++) {
        current.push_back(items[i]);
        combBacktrack(items, i + 1, k, current, count, display);
        current.pop_back();
    }
}

long long generateCombinations(const vector<string>& items, int k, bool display) {
    vector<string> current;
    long long count = 0;
    combBacktrack(items, 0, k, current, count, display);
    return count;
}

// 3. Permutations via In-Place Swap Recursion
void permuteSwap(vector<string>& items, int pos, long long& count, bool display) {
    int n = (int)items.size();
    if (pos == n) {
        count++;
        if (display) {
            cout << "  [";
            for (int i = 0; i < n; i++) {
                if (i > 0) cout << ", ";
                cout << items[i];
            }
            cout << "]\n";
        }
        return;
    }

    for (int i = pos; i < n; i++) {
        swap(items[pos], items[i]);
        permuteSwap(items, pos + 1, count, display);
        swap(items[pos], items[i]);
    }
}

long long generatePermutations(vector<string> items, bool display) {
    long long count = 0;
    permuteSwap(items, 0, count, display);
    return count;
}

void runSampleCases() {
    cout << "\n--- Test Case 1: All Subsets of {P, Q, R} (Bitmask) ---\n";
    vector<string> s1 = {"P", "Q", "R"};
    long long c1 = generateSubsetsBitmask(s1, true);
    cout << "Total subsets generated: " << c1 << "\n";

    cout << "\n--- Test Case 2: 2-Combinations of {10, 20, 30, 40} ---\n";
    vector<string> s2 = {"10", "20", "30", "40"};
    long long c2 = generateCombinations(s2, 2, true);
    cout << "Total 2-combinations generated: " << c2 << "\n";

    cout << "\n--- Test Case 3: All Permutations of {w, x, y} ---\n";
    vector<string> s3 = {"w", "x", "y"};
    long long c3 = generatePermutations(s3, true);
    cout << "Total permutations generated: " << c3 << "\n";
}

void runBenchmarks() {
    cout << "\n--- Empirical Benchmark: Subsets (2^n) vs Permutations (n!) ---\n";
    cout << left << setw(8) << "N"
         << setw(16) << "Subsets Count"
         << setw(16) << "Subsets (ms)"
         << setw(16) << "Perm Count"
         << "Perm (ms)\n";
    cout << string(68, '-') << "\n";

    vector<int> sizes = {6, 7, 8, 9, 10};
    for (int n : sizes) {
        vector<string> items(n);
        for (int i = 0; i < n; i++) items[i] = to_string(i + 1);

        auto t1 = chrono::high_resolution_clock::now();
        long long subCount = generateSubsetsBitmask(items, false);
        auto t2 = chrono::high_resolution_clock::now();
        double subMs = chrono::duration<double, milli>(t2 - t1).count();

        auto t3 = chrono::high_resolution_clock::now();
        long long permCount = generatePermutations(items, false);
        auto t4 = chrono::high_resolution_clock::now();
        double permMs = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(8) << n
             << setw(16) << subCount
             << fixed << setprecision(3) << setw(16) << subMs
             << setw(16) << permCount
             << permMs << "\n";
    }
}

int main() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Combinatorial Object Generator ===\n";
        cout << "1. Run Sample Test Cases\n";
        cout << "2. Custom Set Generation\n";
        cout << "3. Run Growth-Rate Benchmark\n";
        cout << "0. Exit\n";
        cout << "Select option: ";
        if (!(cin >> choice)) break;

        if (choice == 1) {
            runSampleCases();
        } else if (choice == 2) {
            int n, k;
            cout << "Enter number of elements n: ";
            cin >> n;
            vector<string> items(n);
            cout << "Enter " << n << " tokens: ";
            for (int i = 0; i < n; i++) cin >> items[i];
            cout << "Enter k for combinations: ";
            cin >> k;
            cout << "Subsets:\n";
            generateSubsetsBitmask(items, true);
            cout << "Combinations (k=" << k << "):\n";
            generateCombinations(items, k, true);
            cout << "Permutations:\n";
            generatePermutations(items, true);
        } else if (choice == 3) {
            runBenchmarks();
        }
    }
    return 0;
}
