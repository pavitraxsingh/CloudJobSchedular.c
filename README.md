# CloudJobSchedular.c
# Cloud Data Centre Job Scheduler
### Design and Analysis of Algorithms (DAA) Project

**An algorithm-driven simulation for workload scheduling, resource allocation, and performance optimization using C.**

`C Programming` · `DAA` · `Algorithm Design` · `Complexity Analysis` · `Benchmarking`

---

## 📌 Project Overview

The **Cloud Data Centre Job Scheduler** is a Design and Analysis of Algorithms (DAA) project that applies classical algorithms to scheduling and optimization problems inspired by cloud computing.

The project models jobs, servers, processing times, deadlines, and resource capacities to investigate how different algorithms solve computational problems efficiently.

Its primary focus is to implement algorithms, analyze their correctness and complexity, compare theoretical and empirical performance, and evaluate their suitability for different problem instances.

## 🎯 Problem Statement

Scheduling workloads across limited computing resources involves several optimization challenges:

- Assigning jobs while respecting resource constraints.
- Reducing overall completion time and deadline violations.
- Selecting suitable algorithms for different workload conditions.
- Comparing computational efficiency across increasing input sizes.
- Understanding trade-offs between solution quality, execution time, and memory consumption.

This project addresses these challenges through algorithm implementation, mathematical analysis, and experimental evaluation.

## 💡 Project Objectives

- Implement the algorithms prescribed in the DAA syllabus using C.
- Apply suitable algorithms to job scheduling and resource allocation problems.
- Analyze time and space complexity using asymptotic notation.
- Derive and solve recurrence relations for recursive algorithms.
- Validate algorithm correctness using test cases and small-instance oracles.
- Compare theoretical complexity with measured execution time and memory usage.
- Explore optimization, computational complexity, and reduction mappings.
- Recommend suitable strategies based on experimental results.

## 🧠 Algorithm Implementations

The project covers the following algorithmic paradigms and techniques.

| Category | Algorithms |
|---|---|
| Sorting and Searching | Merge Sort, Quick Sort, Iterative Binary Search, Recursive Binary Search |
| Divide and Conquer | Maximum Subarray, Fast Exponentiation, Celebrity Problem, Strassen Matrix Multiplication |
| Greedy Algorithms | Activity Selection, Interval Partitioning, Huffman Coding, Prim's Algorithm, Kruskal's Algorithm |
| Dynamic Programming | 0/1 Knapsack, Matrix Chain Multiplication, Longest Common Subsequence, Optimal BST |
| Graph Algorithms | Dijkstra, Bellman–Ford, Floyd–Warshall |
| Backtracking | N-Queens and Subset Problems |
| Branch and Bound | FIFO, LIFO, Least-Cost Branch and Bound, Bounded TSP |
| Network Flow and Matching | Ford–Fulkerson, Maximum Bipartite Matching |
| Number Theory | Chinese Remainder Theorem |
| String Matching | Naive Matching, Rabin–Karp, Finite Automaton, KMP |

Each required algorithm will be implemented and evaluated independently. Where appropriate, algorithms will also be connected to scheduling, resource allocation, network optimization, or log-processing examples.

## 🏗️ System Design

The application will organize algorithm implementations into reusable modules.

```text
                INPUT DATA
                    |
                    v
           Job and Server Models
                    |
                    v
             Problem Selection
                    |
                    v
          Algorithm Implementation
                    |
                    v
           Correctness Validation
                    |
                    v
           Complexity Analysis
                    |
                    v
          Performance Benchmarking
                    |
                    v
          Results and Comparison
```

The main application will provide a command-line interface for selecting problems, supplying inputs, executing algorithms, and displaying results.

## 📊 Complexity Analysis

A key requirement of this project is to connect algorithm theory with practical observations.

The analysis will include:

- **Time Complexity:** Growth in execution time as input size increases.
- **Space Complexity:** Auxiliary memory required by an algorithm.
- **Asymptotic Analysis:** Best, average, and worst-case behavior where applicable.
- **Recurrence Relations:** Mathematical analysis of recursive algorithms.
- **Correctness:** Verification that outputs satisfy the problem requirements.
- **Complexity Classes:** Discussion of computationally tractable and difficult problems.
- **Reduction Mapping:** Demonstration of how one computational problem can be transformed into another, where required.

## 🧪 Experimental Evaluation

Algorithms will be tested using small, medium, large, and adversarial datasets.

### Demonstration Scenarios

**1. Normal Operation**

Evaluate scheduling algorithms under ordinary workload and server-capacity conditions.

**2. Capacity or Constraint Shock**

Reduce available server capacity or make selected servers unavailable to study the effects on valid scheduling decisions.

**3. Large-Input Stress Test**

Increase input size to compare execution time, memory usage, scalability, and solution quality.

### Evaluation Metrics

| Metric | Purpose |
|---|---|
| Execution Time | Measures practical running time |
| Memory Usage | Estimates resource requirements |
| Correctness | Checks output against expected results |
| Solution Quality | Evaluates scheduling outcomes |
| Deadline Violations | Counts jobs that miss their deadlines |
| Makespan | Measures the time until all scheduled work finishes |
| Energy Estimate | Evaluates modeled energy consumption |

Comparisons will use the same input datasets wherever possible. Results will be generated through actual program execution rather than assumed values.

## 🛠️ Technology Stack

- **Language:** C
- **Standard:** C11
- **Compiler:** GCC
- **IDE:** Visual Studio Code
- **Version Control:** Git and GitHub
- **Data Structures:** Arrays, structures, trees, and graphs
- **Output:** Console reports and CSV files

## 📂 Proposed Repository Structure

```text
CloudJobScheduler/
├── main.c
├── include/
│   └── scheduler.h
├── src/
│   ├── sorting.c
│   ├── searching.c
│   ├── divide_conquer.c
│   ├── greedy.c
│   ├── dynamic_programming.c
│   ├── graph_algorithms.c
│   ├── backtracking.c
│   ├── branch_bound.c
│   ├── network_flow.c
│   ├── string_matching.c
│   ├── scheduler.c
│   └── benchmark.c
├── tests/
├── data/
├── reports/
├── Makefile
└── README.md
```

*This is the proposed structure; modules will be added as implementation progresses.*

## ⚙️ Getting Started

### Prerequisites

- GCC compiler
- Visual Studio Code or another C development environment
- Git

### Clone the Repository

```bash
git clone <your-repository-url>
cd CloudJobScheduler
```

### Compile the Initial Program

For an initial implementation contained in `main.c`:

```bash
gcc -std=c11 -Wall -Wextra -O2 main.c -o scheduler
```

Run on Windows:

```powershell
.\scheduler.exe
```

Run on Linux:

```bash
./scheduler
```

The build command will be updated as additional source files are integrated.

## 🗺️ Development Roadmap

- [ ] Requirements analysis and problem modeling
- [ ] Core application and data structures
- [ ] Sorting, searching, and divide-and-conquer
- [ ] Greedy algorithms and graph algorithms
- [ ] Dynamic programming
- [ ] Backtracking and branch-and-bound
- [ ] Network flow, matching, number theory, and string matching
- [ ] Correctness testing and benchmarking
- [ ] Complexity report and experimental analysis
- [ ] Final demonstration and documentation

## 📚 Expected Learning Outcomes

Through this project, the following concepts will be explored:

- Algorithm design paradigms and their applications.
- Data structures and modular C programming.
- Correctness proofs and complexity analysis.
- Recurrence relations and asymptotic notation.
- Greedy, dynamic programming, and graph-based optimization.
- Experimental benchmarking and performance comparison.
- Computational complexity and reduction mapping.

## 📌 Project Status

**Status:** In Development

This project is being developed as part of the **Design and Analysis of Algorithms (DAA)** curriculum. Its emphasis is on implementing the prescribed algorithms, validating their correctness, analyzing their complexity, and evaluating their performance through a cloud data centre scheduling simulation.

---

**Project Domain:** Cloud Computing Simulation  
**Academic Subject:** Design and Analysis of Algorithms  
**Implementation Language:** C
