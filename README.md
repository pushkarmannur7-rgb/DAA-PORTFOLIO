# Design and Analysis of Algorithms — Self-Learning Portfolio

- **Course:** Design and Analysis of Algorithms (`26ECSC202`)
- **Semester:** III (2nd Year Engineering)
- **Institution:** KLE Technological University
- **Student:** Pushkar Mannur
- **Roll No:** `637`
- **USN:** `01fe25BCS392`
- **Repository:** [github.com/pushkarmannur7-rgb/DAA-PORTFOLIO](https://github.com/pushkarmannur7-rgb/DAA-PORTFOLIO)

## Overview

This static academic portfolio documents my self-learning work for **26ECSC202**. It pairs theoretical algorithm analysis (recurrence derivations, worked examples, and inline SVG diagrams) with compiled C++17 implementations, execution traces, and empirical runtime benchmarks. Built with plain HTML5, modular CSS3, vanilla JavaScript, KaTeX, and Chart.js — no frameworks or build steps required.

## Topics & C++ Source Files

| # | Topic | Scope | Web Page | C++ Source |
|---|-------|-------|----------|------------|
| 01 | Master Theorem | Theory Only | [topics/master-theorem.html](topics/master-theorem.html) | — |
| 02 | Strassen's Matrix Multiplication | Theory + Lab | [topics/strassen.html](topics/strassen.html) | [cpp/strassen.cpp](cpp/strassen.cpp) |
| 03 | Generating Combinatorial Objects | Theory + Lab | [topics/combinatorial.html](topics/combinatorial.html) | [cpp/combinatorial.cpp](cpp/combinatorial.cpp) |
| 04 | Topological Sorting using DFS | Theory + Lab | [topics/topological-sort.html](topics/topological-sort.html) | [cpp/topological_sort.cpp](cpp/topological_sort.cpp) |
| 05 | Skip Lists (Insert, Search, Delete) | Theory + Lab | [topics/skip-lists.html](topics/skip-lists.html) | [cpp/skip_list.cpp](cpp/skip_list.cpp) |
| 06 | Boyer–Moore Pattern Matching | Theory + Lab | [topics/boyer-moore.html](topics/boyer-moore.html) | [cpp/boyer_moore.cpp](cpp/boyer_moore.cpp) |
| 07 | Traveling Salesperson Problem: Branch-and-Bound | Theory + Lab | [topics/tsp.html](topics/tsp.html) | [cpp/tsp_bnb.cpp](cpp/tsp_bnb.cpp) |

## Folder Structure

```text
.
├── index.html
├── README.md
├── css/
│   └── style.css
├── js/
│   └── main.js
├── topics/
│   ├── master-theorem.html
│   ├── strassen.html
│   ├── combinatorial.html
│   ├── topological-sort.html
│   ├── skip-lists.html
│   ├── boyer-moore.html
│   └── tsp.html
└── cpp/
    ├── strassen.cpp
    ├── combinatorial.cpp
    ├── topological_sort.cpp
    ├── skip_list.cpp
    ├── boyer_moore.cpp
    └── tsp_bnb.cpp
```

## Running Locally

- **Preview the site:** Open `index.html` in a browser or serve locally with `python -m http.server 8000`.
- **Compile any C++17 lab program:**
  ```bash
  g++ -O2 -std=c++17 cpp/strassen.cpp -o strassen.exe
  ```
