
#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdbool.h>
#include <stddef.h>

#define MAX_JOBS 64
#define MAX_VMS 16
#define MAX_NODES 16
#define INF 1000000000

// Stores information about each cloud job.
typedef struct {
    int id;
    int arrival;
    int burst;
    int deadline;
    int cpu_req;
    int ram_gb;
    int power_w;
    int value;
    int start_time;
    int finish_time;
    int assigned_vm;
} CloudJob;

// Stores virtual machine resources and availability.
typedef struct {
    int id;
    int total_cpu;
    int total_ram_gb;
    int idle_power_w;
    int busy_power_w;
    int free_at;
} VirtualMachine;

// Stores scheduling performance metrics.
typedef struct {
    int makespan;
    int deadline_misses;
    double total_energy_wh;
    double elapsed_ms;
} ScheduleMetrics;

// Sorting and searching
void merge_sort_jobs(CloudJob arr[], int left, int right, int mode);
void quick_sort_jobs(CloudJob arr[], int left, int right, int mode);

int binary_search_iter(const int sorted[], int n, int target);
int binary_search_rec(const int sorted[], int left, int right, int target);

// Greedy algorithms
int activity_selection(int start[], int finish[], int n);
int huffman_total_bits(const int freq[], int n);

// Graph algorithm
void dijkstra_shortest_path(
    int graph[][MAX_NODES], int n, int src, int dist[]
);

// Dynamic Programming
int knapsack_01(int n, const int wt[], const int val[], int cap);
int lcs_length(const char *a, const char *b);

// Actual scheduler functions
bool validate_workload(
    const CloudJob jobs[], int n_jobs,
    const VirtualMachine vms[], int n_vms
);

ScheduleMetrics run_greedy_edf_scheduler(
    CloudJob jobs[], int n_jobs,
    VirtualMachine vms[], int n_vms
);

ScheduleMetrics run_sjf_power_scheduler(
    CloudJob jobs[], int n_jobs,
    VirtualMachine vms[], int n_vms
);

void export_results_csv_json(
    const char *scenario,
    ScheduleMetrics m1,
    ScheduleMetrics m2
);

#endif