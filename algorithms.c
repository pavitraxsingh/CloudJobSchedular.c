#include "scheduler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Compare two jobs according to the selected sorting mode.
// Mode 0: Sort by deadline (used by EDF Scheduler).
// Mode 1: Sort by burst time (used by SJF Scheduler).
// Mode 2: Sort by value in descending order.
static int cmp_job(const CloudJob *a, const CloudJob *b, int mode) {
    if (mode == 0) {
        if (a->deadline != b->deadline)
            return a->deadline - b->deadline;
        return a->burst - b->burst;
    }

    if (mode == 1) {
        if (a->burst != b->burst)
            return a->burst - b->burst;
        return a->deadline - b->deadline;
    }

    if (a->value != b->value)
        return b->value - a->value;

    return a->burst - b->burst;
}

// Returns the larger of two integers.
// This helper is used in the LCS dynamic programming algorithm.
static int max_int(int a, int b) {
    return a > b ? a : b;
}

// ======================================================
// 1. MERGE SORT
// ======================================================

// Merge two already sorted sections of the job array.
// This is a helper function used by Merge Sort.
static void merge_jobs(CloudJob arr[], int left, int mid,
                       int right, int mode) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    CloudJob *L = malloc((size_t)n1 * sizeof(CloudJob));
    CloudJob *R = malloc((size_t)n2 * sizeof(CloudJob));

    if (!L || !R) {
        free(L);
        free(R);
        return;
    }

    // Copy the two sections into temporary arrays.
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    // Merge the two sections in sorted order.
    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (cmp_job(&L[i], &R[j], mode) <= 0)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    // Copy any remaining elements.
    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

// Merge Sort divides the array into smaller parts,
// sorts them, and merges them back together.
//
// WHY USED IN THIS PROJECT:
// EDF (Earliest Deadline First) uses Merge Sort
// to arrange jobs according to their deadlines.
//
// IMPORTANCE:
// It provides efficient and stable sorting.
//
// Time Complexity: O(n log n)
void merge_sort_jobs(CloudJob arr[], int left, int right, int mode) {
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    merge_sort_jobs(arr, left, mid, mode);
    merge_sort_jobs(arr, mid + 1, right, mode);

    merge_jobs(arr, left, mid, right, mode);
}

// ======================================================
// 2. QUICK SORT
// ======================================================

// Partition function selects a pivot and places
// smaller elements on its left and larger on its right.
static int partition_jobs(CloudJob arr[], int left,
                          int right, int mode) {
    CloudJob pivot = arr[left + (right - left) / 2];

    int i = left - 1;
    int j = right + 1;

    while (true) {
        do {
            i++;
        } while (i <= right &&
                 cmp_job(&arr[i], &pivot, mode) < 0);

        do {
            j--;
        } while (j >= left &&
                 cmp_job(&arr[j], &pivot, mode) > 0);

        if (i >= j)
            return j;

        CloudJob temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// Quick Sort repeatedly partitions the array
// and sorts the left and right sections.
//
// WHY USED IN THIS PROJECT:
// SJF (Shortest Job First) uses Quick Sort
// to arrange jobs according to their burst time.
//
// IMPORTANCE:
// It is an efficient sorting algorithm and
// demonstrates the Divide and Conquer technique.
//
// Average Time Complexity: O(n log n)
// Worst-case Time Complexity: O(n^2)
void quick_sort_jobs(CloudJob arr[], int left, int right, int mode) {
    if (left >= right)
        return;

    int p = partition_jobs(arr, left, right, mode);

    quick_sort_jobs(arr, left, p, mode);
    quick_sort_jobs(arr, p + 1, right, mode);
}

// ======================================================
// 3. BINARY SEARCH
// ======================================================

// Iterative Binary Search checks the middle element
// and repeatedly reduces the search range by half.
//
// WHY INCLUDED:
// It demonstrates an efficient searching technique
// for finding an element in a sorted array.
//
// PROJECT ROLE:
// This is a separate DAA demonstration;
// it is not directly used by the two scheduling functions.
//
// IMPORTANT:
// The input array must already be sorted.
//
// Time Complexity: O(log n)
int binary_search_iter(const int sorted[], int n, int target) {
    int lo = 0;
    int hi = n - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;

        if (sorted[mid] == target)
            return mid;

        if (sorted[mid] < target)
            lo = mid + 1;
        else
            hi = mid - 1;
    }

    // Return -1 when the target is not found.
    return -1;
}

// Recursive Binary Search performs the same task
// using function calls instead of a loop.
//
// IMPORTANCE:
// It demonstrates recursion in searching.
//
// Time Complexity: O(log n)
int binary_search_rec(const int sorted[], int left,
                      int right, int target) {
    if (left > right)
        return -1;

    int mid = left + (right - left) / 2;

    if (sorted[mid] == target)
        return mid;

    if (sorted[mid] < target)
        return binary_search_rec(sorted, mid + 1, right, target);

    return binary_search_rec(sorted, left, mid - 1, target);
}

// ======================================================
// 4. ACTIVITY SELECTION - GREEDY ALGORITHM
// ======================================================

// Selects the maximum number of non-overlapping activities.
//
// WHY INCLUDED:
// In a cloud data centre, activities can represent
// maintenance or resource-use time slots.
//
// IMPORTANCE:
// It demonstrates the Greedy technique.
// The activity finishing earliest is selected first.
//
// Time Complexity: O(n^2) in this implementation.
int activity_selection(int start[], int finish[], int n) {
    if (n <= 0 || n > MAX_JOBS)
        return 0;

    int s[MAX_JOBS], f[MAX_JOBS];

    // Copy input so that the original arrays remain unchanged.
    for (int i = 0; i < n; i++) {
        s[i] = start[i];
        f[i] = finish[i];
    }

    // Sort activities according to finishing time.
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (f[j] < f[i]) {
                int temp = f[i];
                f[i] = f[j];
                f[j] = temp;

                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    // Select the first activity.
    int count = 1;
    int last_end = f[0];

    // Select the next activity only if it does not overlap.
    for (int i = 1; i < n; i++) {
        if (s[i] >= last_end) {
            count++;
            last_end = f[i];
        }
    }

    return count;
}

// ======================================================
// 5. HUFFMAN CODING - GREEDY ALGORITHM
// ======================================================

// Calculates the total number of bits required
// by Huffman Coding for the given character frequencies.
//
// WHY INCLUDED:
// It demonstrates how data can be compressed
// by assigning shorter codes to frequent characters.
//
// PROJECT ROLE:
// This is a separate DAA demonstration,
// not part of the actual job scheduling process.
//
// IMPORTANCE:
// It demonstrates Greedy selection using
// the two smallest frequencies at each step.
//
// Time Complexity: O(n^2) in this implementation.
int huffman_total_bits(const int freq[], int n) {
    // This implementation supports at most 64 input frequencies.
    if (n <= 1 || n > 64)
        return 0;

    int nodes[128], active[128];
    int count = n;

    // Store all frequencies as active nodes.
    for (int i = 0; i < n; i++) {
        nodes[i] = freq[i];
        active[i] = 1;
    }

    int total_bits = 0;

    // Combine the two smallest frequencies repeatedly.
    for (int step = 0; step < n - 1; step++) {
        int m1 = -1;
        int m2 = -1;

        // Find the two smallest active frequencies.
        for (int i = 0; i < count; i++) {
            if (!active[i])
                continue;

            if (m1 == -1 || nodes[i] < nodes[m1]) {
                m2 = m1;
                m1 = i;
            }
            else if (m2 == -1 || nodes[i] < nodes[m2]) {
                m2 = i;
            }
        }

        // Combine the two smallest frequencies.
        int combined = nodes[m1] + nodes[m2];

        total_bits += combined;

        // Mark the old nodes as inactive.
        active[m1] = 0;
        active[m2] = 0;

        // Add the combined frequency as a new node.
        nodes[count] = combined;
        active[count] = 1;

        count++;
    }

    return total_bits;
}

// ======================================================
// 6. DIJKSTRA'S SHORTEST PATH - GRAPH ALGORITHM
// ======================================================

// Finds the shortest distance from one source node
// to every other node in a weighted graph.
//
// WHY INCLUDED:
// A cloud network can be represented as a graph,
// where nodes are servers and edges represent connections.
//
// PROJECT ROLE:
// This is a separate graph algorithm demonstration.
// It is not directly used by the current scheduler.
//
// IMPORTANT:
// Dijkstra works with non-negative edge weights.
// A graph value of 0 is treated as no edge here.
//
// Time Complexity: O(V^2)
void dijkstra_shortest_path(int graph[][MAX_NODES],
                            int n, int src, int dist[]) {
    bool visited[MAX_NODES] = {false};

    // Initially, all nodes are considered unreachable.
    for (int i = 0; i < n; i++)
        dist[i] = INF;

    // Distance from the source to itself is zero.
    dist[src] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1;

        // Find the unvisited node with minimum distance.
        for (int i = 0; i < n; i++) {
            if (!visited[i] &&
                (u == -1 || dist[i] < dist[u])) {
                u = i;
            }
        }

        // Stop if no reachable unvisited node remains.
        if (u == -1 || dist[u] == INF)
            break;

        visited[u] = true;

        // Update distances of neighbouring nodes.
        for (int v = 0; v < n; v++) {
            if (graph[u][v] > 0 &&
                dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
            }
        }
    }
}

// ======================================================
// 7. 0/1 KNAPSACK - DYNAMIC PROGRAMMING
// ======================================================

// Finds the maximum value that can fit
// within a given capacity.
//
// WHY INCLUDED:
// Cloud jobs have resource requirements and values.
// Knapsack demonstrates selecting items within a limit.
//
// PROJECT ROLE:
// This is a separate DAA demonstration;
// it is not directly used by the current scheduler.
//
// IMPORTANCE:
// Each item is either selected completely (1)
// or not selected (0).
//
// Time Complexity: O(n * capacity)
int knapsack_01(int n, const int wt[],
                const int val[], int cap) {
    int dp[MAX_JOBS + 1][256] = {0};

    // The DP table supports capacities up to 255.
    if (cap > 255)
        cap = 255;

    // Build the solution using smaller subproblems.
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= cap; w++) {
            // Option 1: Do not select the current item.
            dp[i][w] = dp[i - 1][w];

            // Option 2: Select the item if it fits.
            if (wt[i - 1] <= w) {
                int pick = val[i - 1] +
                           dp[i - 1][w - wt[i - 1]];

                if (pick > dp[i][w])
                    dp[i][w] = pick;
            }
        }
    }

    return dp[n][cap];
}

// ======================================================
// 8. LONGEST COMMON SUBSEQUENCE (LCS)
// ======================================================

// Finds the length of the longest subsequence
// common to two strings.
//
// WHY INCLUDED:
// It demonstrates Dynamic Programming
// by solving smaller matching subproblems.
//
// PROJECT ROLE:
// This is a separate DAA demonstration;
// it is not directly used by the current scheduler.
//
// IMPORTANCE:
// It shows how repeated subproblems can be stored
// to avoid recalculating the same results.
//
// Time Complexity: O(n * m)
int lcs_length(const char *a, const char *b) {
    int n = (int)strlen(a);
    int m = (int)strlen(b);

    // The DP table supports strings up to 63 characters.
    if (n > 63)
        n = 63;

    if (m > 63)
        m = 63;

    int dp[64][64] = {0};

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1])
                dp[i][j] = 1 + dp[i - 1][j - 1];
            else
                dp[i][j] = max_int(dp[i - 1][j],
                                   dp[i][j - 1]);
        }
    }

    return dp[n][m];
}
// ======================================================
// 9. WORKLOAD VALIDATION
// ======================================================

// Checks whether the jobs and virtual machines
// have valid input values before scheduling begins.
//
// WHY IMPORTANT:
// Prevents invalid workloads from entering
// the scheduling algorithms.
//
// Returns true if valid, otherwise false.
bool validate_workload(const CloudJob jobs[], int n_jobs,
                       const VirtualMachine vms[], int n_vms) {

    // Check the allowed number of jobs and VMs.
    if (n_jobs <= 0 || n_jobs > MAX_JOBS ||
        n_vms <= 0 || n_vms > MAX_VMS) {
        return false;
    }

    // Check the resource requirements of every job.
    for (int i = 0; i < n_jobs; i++) {
        if (jobs[i].burst <= 0 ||
            jobs[i].cpu_req <= 0 ||
            jobs[i].ram_gb < 0 ||
            jobs[i].power_w < 0) {
            return false;
        }
    }

    // Check whether every VM has valid resources.
    for (int v = 0; v < n_vms; v++) {
        if (vms[v].total_cpu <= 0 ||
            vms[v].total_ram_gb <= 0) {
            return false;
        }
    }

    return true;
}

// ======================================================
// 10. EDF GREEDY SCHEDULER
// ======================================================

// EDF means Earliest Deadline First.
//
// It schedules jobs according to their deadlines.
// The job with the earliest deadline is considered first.
//
// WHY USED IN THIS PROJECT:
// It helps prioritize jobs that must finish earlier.
//
// IMPORTANCE:
// Demonstrates Greedy scheduling.
// It also calculates makespan, deadline misses,
// and estimated energy consumption.
//
// Sorting Time Complexity: O(n log n)
ScheduleMetrics run_greedy_edf_scheduler(
    CloudJob jobs[], int n_jobs,
    VirtualMachine vms[], int n_vms) {

    // Initialize all scheduling metrics to zero.
    ScheduleMetrics m = {0, 0, 0.0, 0.0};

    // Initially, all VMs are available at time zero.
    for (int v = 0; v < n_vms; v++)
        vms[v].free_at = 0;

    // Sort jobs according to their deadlines.
    // Mode 0 represents deadline-based sorting.
    merge_sort_jobs(jobs, 0, n_jobs - 1, 0);

    // Schedule each job on an available VM.
    for (int i = 0; i < n_jobs; i++) {
        int best_vm = 0;

        // Find the VM that becomes available earliest.
        for (int v = 1; v < n_vms; v++) {
            if (vms[v].free_at < vms[best_vm].free_at)
                best_vm = v;
        }

        // A job can start only after both:
        // its arrival time and VM availability time.
        int start = vms[best_vm].free_at > jobs[i].arrival
                    ? vms[best_vm].free_at
                    : jobs[i].arrival;

        // Calculate job completion time.
        int finish = start + jobs[i].burst;

        // Store scheduling information in the job.
        jobs[i].start_time = start;
        jobs[i].finish_time = finish;
        jobs[i].assigned_vm = best_vm;

        // Update when this VM becomes available again.
        vms[best_vm].free_at = finish;

        // Count jobs that miss their deadlines.
        if (finish > jobs[i].deadline)
            m.deadline_misses++;

        // Update the total completion time.
        if (finish > m.makespan)
            m.makespan = finish;

        // Estimate energy consumption in Wh.
        m.total_energy_wh +=
            (double)(vms[best_vm].busy_power_w + jobs[i].power_w) *
            ((double)jobs[i].burst / 60.0);
    }

    return m;
}

// ======================================================
// 11. SJF + POWER SCHEDULER
// ======================================================

// SJF means Shortest Job First.
//
// It sorts jobs according to their burst time.
// It also considers the power consumption of VMs.
//
// WHY USED IN THIS PROJECT:
// It provides another scheduling strategy
// to compare against the EDF scheduler.
//
// IMPORTANCE:
// Demonstrates sorting and greedy decision-making.
// The VM selection score considers completion time
// and the VM's busy power.
//
// Sorting Time Complexity: O(n log n)
ScheduleMetrics run_sjf_power_scheduler(
    CloudJob jobs[], int n_jobs,
    VirtualMachine vms[], int n_vms) {

    // Initialize scheduling metrics.
    ScheduleMetrics m = {0, 0, 0.0, 0.0};

    // Initially, all VMs are available at time zero.
    for (int v = 0; v < n_vms; v++)
        vms[v].free_at = 0;

    // Sort jobs according to burst time.
    // Mode 1 represents burst-time sorting.
    quick_sort_jobs(jobs, 0, n_jobs - 1, 1);

    // Schedule each job.
    for (int i = 0; i < n_jobs; i++) {
        int best_vm = 0;
        double best_score = 1e18;

        // Find the VM with the lowest scheduling score.
        for (int v = 0; v < n_vms; v++) {

            // Calculate the earliest possible start time.
            int st = vms[v].free_at > jobs[i].arrival
                     ? vms[v].free_at
                     : jobs[i].arrival;

            // Lower score means a better VM choice.
            // The score considers completion time and power.
            double score = (double)(st + jobs[i].burst) +
                           0.05 * (double)vms[v].busy_power_w;

            if (score < best_score) {
                best_score = score;
                best_vm = v;
            }
        }

        // Calculate actual start and finish times.
        int start = vms[best_vm].free_at > jobs[i].arrival
                    ? vms[best_vm].free_at
                    : jobs[i].arrival;

        int finish = start + jobs[i].burst;

        // Store the assigned VM and execution times.
        jobs[i].start_time = start;
        jobs[i].finish_time = finish;
        jobs[i].assigned_vm = best_vm;

        // Update VM availability.
        vms[best_vm].free_at = finish;

        // Check deadline misses.
        if (finish > jobs[i].deadline)
            m.deadline_misses++;

        // Update makespan.
        if (finish > m.makespan)
            m.makespan = finish;

        // Calculate estimated energy consumption.
        m.total_energy_wh +=
            (double)(vms[best_vm].busy_power_w + jobs[i].power_w) *
            ((double)jobs[i].burst / 60.0);
    }

    return m;
}

// ======================================================
// 12. EXPORT RESULTS TO CSV AND JSON
// ======================================================

// Saves the results of both scheduling strategies
// into CSV and JSON files.
//
// WHY USED IN THIS PROJECT:
// Makes it easier to store, compare, and analyze
// the performance of EDF and SJF scheduling.
//
// IMPORTANCE:
// CSV files can be opened in Excel.
// JSON files can be used by other applications.
void export_results_csv_json(const char *scenario,
                             ScheduleMetrics m1,
                             ScheduleMetrics m2) {

    // Create the CSV file.
    FILE *csv = fopen("results.csv", "w");

    if (csv) {
        // Write column headings.
        fprintf(csv,
                "scenario,strategy,makespan,deadline_misses,"
                "energy_wh,runtime_ms\n");

        // Write EDF results.
        fprintf(csv, "%s,EDF_Greedy,%d,%d,%.2f,%.4f\n",
                scenario, m1.makespan, m1.deadline_misses,
                m1.total_energy_wh, m1.elapsed_ms);

        // Write SJF results.
        fprintf(csv, "%s,SJF_Power,%d,%d,%.2f,%.4f\n",
                scenario, m2.makespan, m2.deadline_misses,
                m2.total_energy_wh, m2.elapsed_ms);

        fclose(csv);
    }

    // Create the JSON report.
    FILE *js = fopen("report.json", "w");

    if (js) {
        fprintf(js, "{\n  \"scenario\": \"%s\",\n", scenario);

        // Write EDF scheduling metrics.
        fprintf(js,
                "  \"edf_greedy\": { \"makespan\": %d, "
                "\"deadline_misses\": %d, \"energy_wh\": %.2f, "
                "\"runtime_ms\": %.4f },\n",
                m1.makespan, m1.deadline_misses,
                m1.total_energy_wh, m1.elapsed_ms);

        // Write SJF scheduling metrics.
        fprintf(js,
                "  \"sjf_power\": { \"makespan\": %d, "
                "\"deadline_misses\": %d, \"energy_wh\": %.2f, "
                "\"runtime_ms\": %.4f }\n}\n",
                m2.makespan, m2.deadline_misses,
                m2.total_energy_wh, m2.elapsed_ms);

        fclose(js);
    }
}