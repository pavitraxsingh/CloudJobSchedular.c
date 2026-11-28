
#include "scheduler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/*
 * Returns the current CPU time in milliseconds.
 * Used to measure how long each scheduling strategy takes.
 */
static double now_ms(void) {
    return (double)clock() * 1000.0 / (double)CLOCKS_PER_SEC;
}

/*
 * SCENARIO BUILDER
 * Creates sample cloud jobs and virtual machines.
 * Three scenarios help us test the scheduler under
 * normal, limited-capacity and large workloads.
 */
static void build_scenario(
    int mode,
    CloudJob jobs[],
    int *n_jobs,
    VirtualMachine vms[],
    int *n_vms
) {
    *n_vms = 4;

    for (int v = 0; v < *n_vms; v++) {
        vms[v] = (VirtualMachine){
            v, 16, 64, 80 + v * 10, 200 + v * 25, 0
        };
    }

    if (mode == 1) {
        *n_jobs = 8;

        int bursts[8] = {6, 10, 4, 8, 5, 12, 7, 3};
        int deadlines[8] = {18, 25, 12, 24, 20, 35, 28, 15};
        int powers[8] = {120, 180, 90, 150, 110, 210, 140, 80};

        for (int i = 0; i < *n_jobs; i++) {
            jobs[i] = (CloudJob){
                i + 1, i * 2, bursts[i], deadlines[i],
                4, 16, powers[i], 50 + i * 10, 0, 0, -1
            };
        }
    }
    else if (mode == 2) {
        *n_jobs = 10;
        *n_vms = 2;

        vms[0] = (VirtualMachine){0, 16, 64, 90, 260, 0};
        vms[1] = (VirtualMachine){1, 16, 64, 100, 290, 0};

        for (int i = 0; i < *n_jobs; i++) {
            int b = 7 + (i % 4) * 3;
            int dl = 12 + (i % 3) * 5;

            jobs[i] = (CloudJob){
                i + 1, 0, b, dl, 8, 32,
                220 + i * 15, 80 + (i % 5) * 15, 0, 0, -1
            };
        }
    }
    else {
        *n_jobs = MAX_JOBS;

        for (int i = 0; i < *n_jobs; i++) {
            int b = 2 + (i * 7) % 15;
            int dl = 20 + (i * 11) % 80;
            int p = 70 + (i * 13) % 190;

            jobs[i] = (CloudJob){
                i + 1, i % 10, b, dl,
                2 + (i % 6), 8 + (i % 24),
                p, 20 + (i * 17) % 100, 0, 0, -1
            };
        }
    }
}

/*
 * SCHEDULER COMPARISON
 * Runs both scheduling strategies on the same workload.
 * Separate copies of jobs are used so that sorting in one
 * strategy does not affect the other strategy.
 *
 * Metrics such as makespan, deadline misses and energy
 * help us compare scheduling performance.
 */
static void run_scenario_comparison(int mode) {
    const char *name =
        (mode == 1) ? "Normal_Operation" :
        (mode == 2) ? "Capacity_Shock" : "Large_Stress";

    CloudJob base_jobs[MAX_JOBS], j1[MAX_JOBS], j2[MAX_JOBS];
    VirtualMachine vms[MAX_VMS];

    int n_jobs = 0, n_vms = 0;

    build_scenario(mode, base_jobs, &n_jobs, vms, &n_vms);

    // Validate input before starting the schedulers.
    if (!validate_workload(base_jobs, n_jobs, vms, n_vms)) {
        printf("Invalid workload input!\n");
        return;
    }

    memcpy(j1, base_jobs, sizeof(CloudJob) * (size_t)n_jobs);
    memcpy(j2, base_jobs, sizeof(CloudJob) * (size_t)n_jobs);

    // Run Earliest Deadline First scheduling.
    double t0 = now_ms();

    ScheduleMetrics m1 =
        run_greedy_edf_scheduler(j1, n_jobs, vms, n_vms);

    m1.elapsed_ms = now_ms() - t0;

    // Run Shortest Job First with power consideration.
    t0 = now_ms();

    ScheduleMetrics m2 =
        run_sjf_power_scheduler(j2, n_jobs, vms, n_vms);

    m2.elapsed_ms = now_ms() - t0;

    // Display comparison of both strategies.
    printf("\n=== Scenario: %s (Jobs=%d, VMs=%d) ===\n",
           name, n_jobs, n_vms);

    printf("Strategy       | Makespan | Deadline Misses | Energy (Wh) | Time (ms)\n");

    printf("EDF Greedy     | %-8d | %-15d | %-11.2f | %-9.4f\n",
           m1.makespan, m1.deadline_misses,
           m1.total_energy_wh, m1.elapsed_ms);

    printf("SJF + Power    | %-8d | %-15d | %-11.2f | %-9.4f\n",
           m2.makespan, m2.deadline_misses,
           m2.total_energy_wh, m2.elapsed_ms);

    // Save results for further analysis.
    export_results_csv_json(name, m1, m2);

    printf("Exported 'results.csv' and 'report.json'.\n");
}

/*
 * DAA ALGORITHM SHOWCASE
 * Demonstrates the eight selected algorithms.
 * These examples help us understand sorting, searching,
 * greedy algorithms, graphs and dynamic programming.
 */
static void run_all_daa_demos(void) {
    printf("\n--- Simplified DAA Algorithm Showcase ---\n");

    // 1. Binary Search
    // Searches for a value in a sorted array.
    // Time Complexity: O(log n)
    int sorted_ids[6] = {10, 20, 30, 40, 50, 60};

    printf("\n1. Binary Search (iterative / recursive): %d / %d\n",
           binary_search_iter(sorted_ids, 6, 40),
           binary_search_rec(sorted_ids, 0, 5, 40));

    // 2. Merge Sort and 3. Quick Sort
    // Both sort cloud jobs according to burst time.
    // Merge Sort: O(n log n)
    // Quick Sort: Average O(n log n)
    CloudJob merge_jobs[4] = {
        {1, 0, 9, 20, 2, 4, 100, 10, 0, 0, -1},
        {2, 0, 2, 20, 2, 4, 100, 10, 0, 0, -1},
        {3, 0, 7, 20, 2, 4, 100, 10, 0, 0, -1},
        {4, 0, 4, 20, 2, 4, 100, 10, 0, 0, -1}
    };

    CloudJob quick_jobs[4];
    memcpy(quick_jobs, merge_jobs, sizeof(merge_jobs));

    merge_sort_jobs(merge_jobs, 0, 3, 1);
    quick_sort_jobs(quick_jobs, 0, 3, 1);

    printf("\n2. Merge Sort first burst: %d\n", merge_jobs[0].burst);
    printf("3. Quick Sort first burst: %d\n", quick_jobs[0].burst);

    // 4. Activity Selection
    // Selects the maximum number of non-overlapping activities.
    // Greedy approach: O(n^2) in this implementation.
    int start[5] = {1, 3, 0, 5, 8};
    int finish[5] = {4, 5, 6, 7, 9};

    printf("\n4. Activity Selection: %d activities\n",
           activity_selection(start, finish, 5));

    // 5. Huffman Coding
    // Calculates total encoded bits using frequencies.
    // Greedy approach: O(n^2) in this implementation.
    int freq[4] = {5, 9, 12, 13};

    printf("5. Huffman Total Bits: %d\n",
           huffman_total_bits(freq, 4));

    // 6. Dijkstra's Algorithm
    // Finds shortest distances from source node 0.
    // Time Complexity: O(V^2) in this implementation.
    int graph[4][MAX_NODES] = {
        {0, 4, 1, 0},
        {4, 0, 2, 5},
        {1, 2, 0, 8},
        {0, 5, 8, 0}
    };

    int dist[MAX_NODES];

    dijkstra_shortest_path(graph, 4, 0, dist);

    printf("\n6. Dijkstra distance from node 0 to node 3: %d\n",
           dist[3]);

    // 7. 0/1 Knapsack
    // Maximizes value within a given capacity.
    // Dynamic Programming: O(n * capacity).
    int wt[3] = {2, 3, 4};
    int val[3] = {40, 50, 100};

    printf("7. 0/1 Knapsack (capacity 5): %d\n",
           knapsack_01(3, wt, val, 5));

    // 8. Longest Common Subsequence
    // Finds the length of the longest common subsequence.
    // Dynamic Programming: O(n * m).
    printf("8. LCS length: %d\n",
           lcs_length("CLOUDJOB", "CLOUDSCH"));
}

/*
 * BASIC TESTING
 * Checks whether important algorithms give expected results.
 * Also checks whether invalid workload data is rejected.
 */

static void run_unit_oracle_tests(void) {
    printf("\n--- Running Oracle & Edge-Case Tests ---\n");

   int passed = 0;
   int total = 7;
   int skipped = 0;

    // Test 1: Merge Sort and Quick Sort
    CloudJob a[4] = {
        {1, 0, 9, 20, 2, 4, 100, 10, 0, 0, -1},
        {2, 0, 2, 20, 2, 4, 100, 10, 0, 0, -1},
        {3, 0, 7, 20, 2, 4, 100, 10, 0, 0, -1},
        {4, 0, 4, 20, 2, 4, 100, 10, 0, 0, -1}
    };

    CloudJob b[4];
    memcpy(b, a, sizeof(a));

    merge_sort_jobs(a, 0, 3, 1);
    quick_sort_jobs(b, 0, 3, 1);

    if (a[0].burst == 2 && a[3].burst == 9 &&
        b[0].burst == 2 && b[3].burst == 9) {
        printf("Test 1: PASS - Sorting\n");
        passed++;
    } else {
        printf("Test 1: FAIL - Sorting\n");
    }

    // Test 2: Binary Search
    int numbers[5] = {10, 20, 30, 40, 50};

    if (binary_search_iter(numbers, 5, 30) == 2 &&
        binary_search_rec(numbers, 0, 4, 30) == 2) {
        printf("Test 2: PASS - Binary Search\n");
        passed++;
    } else {
        printf("Test 2: FAIL - Binary Search\n");
    }

    // Test 3: Activity Selection
    int s[5] = {1, 3, 0, 5, 8};
    int f[5] = {4, 5, 6, 7, 9};

    if (activity_selection(s, f, 5) == 3) {
        printf("Test 3: PASS - Activity Selection\n");
        passed++;
    } else {
        printf("Test 3: FAIL - Activity Selection\n");
    }

    // Test 4: Huffman Coding
    int frequencies[4] = {5, 9, 12, 13};

    if (huffman_total_bits(frequencies, 4) == 78) {
        printf("Test 4: PASS - Huffman Coding\n");
        passed++;
    } else {
        printf("Test 4: FAIL - Huffman Coding\n");
    }

    // Test 5: Dijkstra
    int graph[3][MAX_NODES] = {
        {0, 4, 1},
        {4, 0, 2},
        {1, 2, 0}
    };

    int distances[MAX_NODES];
    dijkstra_shortest_path(graph, 3, 0, distances);

    if (distances[2] == 1) {
        printf("Test 5: PASS - Dijkstra\n");
        passed++;
    } else {
        printf("Test 5: FAIL - Dijkstra\n");
    }

        // Test 6: Knapsack and LCS temporarily skipped.
    printf("Test 6: SKIPPED - Knapsack and LCS\n");
    skipped++;

    // Test 7: Invalid Workload Validation.
    CloudJob bad_job[1] = {
        {1, 0, -5, 10, 2, 4, 100, 10, 0, 0, -1}
    };

    VirtualMachine vm[1] = {
        {0, 4, 8, 50, 120, 0}
    };

    if (!validate_workload(bad_job, 1, vm, 1)) {
        printf("Test 7: PASS - Invalid Workload Rejection\n");
        passed++;
    } else {
        printf("Test 7: FAIL - Invalid Workload Rejection\n");
    }

    printf("\nTests Passed: %d / %d executed\n",
           passed, total - skipped);
    printf("Tests Skipped: %d\n", skipped);
}
/*
 * MAIN FUNCTION
 * Displays the menu and allows the user to select
 * a scheduling scenario or DAA demonstration.
 */
int main(void) {
    int choice = -1;

    while (choice != 0) {
        printf("\n==============================================\n");
        printf(" Cloud Data Centre Job Scheduler (C / DAA)\n");
        printf("==============================================\n");

        printf("1. Scenario 1: Normal Operation\n");
        printf("2. Scenario 2: Capacity / Constraint Shock\n");
        printf("3. Scenario 3: Large-Data Stress Case\n");
        printf("4. Run Simplified DAA Algorithm Demos\n");
        printf("5. Run Oracle & Edge-Case Tests\n");
        printf("0. Exit\n");

        printf("Select option: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            break;
        }

        switch (choice) {
            case 1:
                run_scenario_comparison(1);
                break;

            case 2:
                run_scenario_comparison(2);
                break;

            case 3:
                run_scenario_comparison(3);
                break;

            case 4:
                run_all_daa_demos();
                break;

            case 5:
                run_unit_oracle_tests();
                break;

            case 0:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice. Try again.\n");
                break;
        }
    }

    return 0;
}
