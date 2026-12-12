#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <random>

using namespace std;

// Build Bad-Character last-occurrence table for 256 ASCII characters
vector<int> buildBadCharTable(const string& pat) {
    vector<int> lastPos(256, -1);
    for (int i = 0; i < (int)pat.size(); i++) {
        lastPos[(unsigned char)pat[i]] = i;
    }
    return lastPos;
}

// Build Good-Suffix shift table
vector<int> buildGoodSuffixTable(const string& pat) {
    int m = (int)pat.size();
    vector<int> shift(m + 1, 0);
    vector<int> borderPos(m + 1, 0);

    int i = m;
    int j = m + 1;
    borderPos[i] = j;

    // Case 1: Matching suffix occurs elsewhere in pattern
    while (i > 0) {
        while (j <= m && pat[i - 1] != pat[j - 1]) {
            if (shift[j] == 0) {
                shift[j] = j - i;
            }
            j = borderPos[j];
        }
        i--;
        j--;
        borderPos[i] = j;
    }

    // Case 2: Prefix of pattern matches suffix of good suffix
    j = borderPos[0];
    for (i = 0; i <= m; i++) {
        if (shift[i] == 0) {
            shift[i] = j;
        }
        if (i == j) {
            j = borderPos[j];
        }
    }
    return shift;
}

vector<int> boyerMooreSearch(const string& text, const string& pat, long long& comparisons) {
    vector<int> matches;
    comparisons = 0;
    int n = (int)text.size();
    int m = (int)pat.size();
    if (m == 0 || m > n) return matches;

    vector<int> badChar = buildBadCharTable(pat);
    vector<int> goodSuffix = buildGoodSuffixTable(pat);

    int s = 0; // Alignment shift of pattern over text
    while (s <= n - m) {
        int j = m - 1;
        while (j >= 0) {
            comparisons++;
            if (pat[j] == text[s + j]) {
                j--;
            } else {
                break;
            }
        }

        if (j < 0) {
            matches.push_back(s);
            s += goodSuffix[0];
        } else {
            int bcShift = j - badChar[(unsigned char)text[s + j]];
            int gsShift = goodSuffix[j + 1];
            s += max(1, max(bcShift, gsShift));
        }
    }
    return matches;
}

vector<int> bruteForceSearch(const string& text, const string& pat, long long& comparisons) {
    vector<int> matches;
    comparisons = 0;
    int n = (int)text.size();
    int m = (int)pat.size();
    if (m == 0 || m > n) return matches;

    for (int i = 0; i <= n - m; i++) {
        int j = 0;
        while (j < m) {
            comparisons++;
            if (text[i + j] == pat[j]) j++;
            else break;
        }
        if (j == m) matches.push_back(i);
    }
    return matches;
}

void printMatches(const vector<int>& matches) {
    if (matches.empty()) {
        cout << "None";
        return;
    }
    for (size_t i = 0; i < matches.size(); i++) {
        if (i > 0) cout << ", ";
        cout << matches[i];
    }
}

void runSampleCases() {
    struct Case { string text, pat, label; };
    vector<Case> cases = {
        {"DESIGN_AND_ANALYSIS_OF_ALGORITHMS", "ALGORITHM", "Test Case 1: Single Match"},
        {"AGCTGCTAGCTGATCGCTAGCA", "GCTAGC", "Test Case 2: Multiple DNA Matches"},
        {"DISTRIBUTED_SYSTEMS", "TRUST", "Test Case 3: Pattern Absent"}
    };

    for (const auto& tc : cases) {
        long long bmComp = 0, bfComp = 0;
        vector<int> m1 = boyerMooreSearch(tc.text, tc.pat, bmComp);
        vector<int> m2 = bruteForceSearch(tc.text, tc.pat, bfComp);
        cout << "\n--- " << tc.label << " ---\n";
        cout << "Text   : " << tc.text << "\n";
        cout << "Pattern: " << tc.pat << "\n";
        cout << "Matches at indices: ";
        printMatches(m1);
        cout << "\nComparisons -> Boyer-Moore: " << bmComp
             << " | Brute Force: " << bfComp
             << " | Verified: " << (m1 == m2 ? "PASS" : "FAIL") << "\n";
    }
}

void runBenchmarks() {
    cout << "\n--- Empirical Benchmark: Boyer-Moore vs Brute Force (m = 12) ---\n";
    cout << left << setw(12) << "Text Len"
         << setw(16) << "BM (ms)"
         << setw(16) << "Brute (ms)"
         << setw(14) << "BM Comps"
         << "Verified\n";
    cout << string(68, '-') << "\n";

    mt19937 rng(555);
    uniform_int_distribution<int> alpha(0, 25);
    string pat = "ALGORITHMICX";

    vector<int> lengths = {20000, 50000, 100000, 150000, 200000};
    for (int n : lengths) {
        string text(n, 'A');
        for (int i = 0; i < n; i++) text[i] = char('A' + alpha(rng));
        // Inject 3 guaranteed occurrences
        text.replace(n / 4, pat.size(), pat);
        text.replace(n / 2, pat.size(), pat);
        text.replace((3 * n) / 4, pat.size(), pat);

        long long bmComp = 0, bfComp = 0;
        auto t1 = chrono::high_resolution_clock::now();
        auto m1 = boyerMooreSearch(text, pat, bmComp);
        auto t2 = chrono::high_resolution_clock::now();
        double bmMs = chrono::duration<double, milli>(t2 - t1).count();

        auto t3 = chrono::high_resolution_clock::now();
        auto m2 = bruteForceSearch(text, pat, bfComp);
        auto t4 = chrono::high_resolution_clock::now();
        double bfMs = chrono::duration<double, milli>(t4 - t3).count();

        cout << left << setw(12) << n
             << fixed << setprecision(3)
             << setw(16) << bmMs
             << setw(16) << bfMs
             << setw(14) << bmComp
             << (m1 == m2 ? "PASS" : "FAIL") << "\n";
    }
}

int main() {
    int choice = -1;
    while (choice != 0) {
        cout << "\n=== Boyer-Moore Pattern Matching ===\n";
        cout << "1. Run Sample Test Cases\n";
        cout << "2. Custom Text & Pattern Search\n";
        cout << "3. Run Performance Benchmark\n";
        cout << "0. Exit\n";
        cout << "Select option: ";
        if (!(cin >> choice)) break;

        if (choice == 1) {
            runSampleCases();
        } else if (choice == 2) {
            string text, pat;
            cout << "Enter text (no spaces): ";
            cin >> text;
            cout << "Enter pattern (no spaces): ";
            cin >> pat;
            long long comps = 0;
            vector<int> m = boyerMooreSearch(text, pat, comps);
            cout << "Matches: ";
            printMatches(m);
            cout << " (Comparisons: " << comps << ")\n";
        } else if (choice == 3) {
            runBenchmarks();
        }
    }
    return 0;
}
