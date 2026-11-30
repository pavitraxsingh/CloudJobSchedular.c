# Cloud Data Centre Job Scheduler

A C-based project that simulates cloud data centre job scheduling using different scheduling strategies and Design and Analysis of Algorithms (DAA) techniques.

## 📌 Project Overview

Cloud data centres handle multiple jobs that need to be executed using limited computing resources such as CPU, RAM, and power.

This project simulates how jobs can be assigned and scheduled efficiently using two scheduling strategies:

- **Earliest Deadline First (EDF):** Prioritises jobs with the earliest deadlines.
- **Shortest Job First (SJF) Power Scheduler:** Prioritises shorter jobs while considering power-related scheduling objectives.

The project compares both strategies using performance metrics such as execution time, makespan, deadline misses, and energy consumption.

## 🎯 Objectives

- Understand and implement job scheduling techniques.
- Apply DAA algorithms to practical scheduling problems.
- Compare scheduling strategies under different workloads.
- Analyse performance using time, energy, and deadline-related metrics.
- Export scheduling results for further analysis.

## ⚙️ Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Development Environment:** Visual Studio Code
- **Concepts:** Data Structures, Algorithms, Greedy Approach, Searching, Sorting, Graph Algorithms and Dynamic Programming.

## 🧠 Algorithms Implemented

The project includes the following eight algorithms:

| No. | Algorithm | Purpose |
|---|---|---|
| 1 | Binary Search | Searches for an element in sorted data |
| 2 | Merge Sort | Sorts data using divide and conquer |
| 3 | Quick Sort | Sorts data using partitioning |
| 4 | Activity Selection | Selects maximum compatible activities |
| 5 | Huffman Coding | Generates efficient variable-length codes |
| 6 | Dijkstra's Algorithm | Finds shortest paths in a weighted graph |
| 7 | 0/1 Knapsack | Solves a resource selection optimisation problem |
| 8 | Longest Common Subsequence (LCS) | Finds the longest common subsequence of two sequences |

## 🚀 Project Features

- Two scheduling strategies: EDF and SJF Power Scheduler.
- Multiple workload scenarios:
  - Normal Operation
  - Capacity Shock
  - Large Stress Test
- Workload validation before scheduling.
- Performance comparison between scheduling strategies.
- Metrics including:
  - Makespan
  - Deadline misses
  - Energy consumption (Wh)
  - Execution time (ms)
- CSV and JSON result export.
- Oracle and edge-case testing.
- Demonstration of individual DAA algorithms.

## 📂 Project Structure

```text
cloud-scheduler-DAA/
│
├── include/
│   └── scheduler.h
│
├── src/
│   ├── main.c
│   ├── algorithms.c
│   └── output/
│       └── main.exe
│
├── .vscode/
│
├── Makefile
└── README.md
```

## 💻 How to Run the Project

### Prerequisites

- GCC compiler installed.
- Visual Studio Code (recommended).
- C/C++ extension (recommended).

### Step 1: Clone the Repository

```bash
git clone https://github.com/YOUR-USERNAME/YOUR-REPOSITORY.git
```

### Step 2: Open the Project Folder

```bash
cd cloud-scheduler-DAA
```

### Step 3: Compile the Project

Run this command from the project root directory:

```bash
gcc -std=c11 -Wall -Wextra -I include src/main.c src/algorithms.c -o src/output/main.exe
```

### Step 4: Execute the Program

On Windows PowerShell:

```powershell
.\src\output\main.exe
```

## 🧪 Testing

The project includes oracle and edge-case tests to check the correctness of selected algorithms and workload validation.

The test suite checks:

- Sorting algorithms
- Binary Search
- Activity Selection
- Huffman Coding
- Dijkstra's Algorithm
- Invalid workload rejection

The Knapsack and LCS implementations are also included as algorithm demonstrations, but their combined oracle test is currently skipped.

## 📊 Performance Evaluation

The scheduling strategies are compared using:

| Metric | Description |
|---|---|
| Makespan | Total time required to complete the workload |
| Deadline Misses | Number of jobs that fail to meet their deadlines |
| Energy Consumption | Estimated energy used during scheduling |
| Execution Time | Time taken by the scheduling algorithm |

## 🔮 Future Scope

- Implement more advanced scheduling algorithms.
- Improve resource allocation and load balancing.
- Introduce real-time workload data.
- Add a graphical user interface.
- Extend the simulation towards distributed cloud environments.
- Improve energy optimisation techniques
