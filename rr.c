/* Lab 3c: Round Robin. Arrival times may be unsorted; ties use input order. */
#include <stdio.h>
#include <limits.h>
int main(void)
{
    int n, at[20], bt[20], rt[20], order[20], queue[20];
    int quantum, front = 0, count = 0, next = 0, done = 0;
    long long time = 0, waiting = 0, turnaround = 0;
    printf("Enter number of processes (1..20): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 20) return 1;
    for (int i = 0; i < n; ++i) {
        printf("P%d arrival and burst time: ", i + 1);
        if (scanf("%d%d", &at[i], &bt[i]) != 2 || at[i] < 0 || bt[i] < 1) return 1;
        rt[i] = bt[i]; order[i] = i;
    }
    printf("Enter time quantum: ");
    if (scanf("%d", &quantum) != 1 || quantum < 1) return 1;
    for (int i = 1; i < n; ++i) {
        int key = order[i], j = i;
        while (j > 0 && at[order[j - 1]] > at[key]) {
            order[j] = order[j - 1]; --j;
        }
        order[j] = key;
    }
    puts("Process\tTurnaround\tWaiting");
    while (done < n) {
        if (count == 0 && next < n && time < at[order[next]]) time = at[order[next]];
        while (next < n && at[order[next]] <= time) {
            queue[(front + count) % 20] = order[next++]; ++count;
        }
        int i = queue[front]; front = (front + 1) % 20; --count;
        int slice = rt[i] < quantum ? rt[i] : quantum;
        rt[i] -= slice; time += slice;
        while (next < n && at[order[next]] <= time) {
            queue[(front + count) % 20] = order[next++]; ++count;
        }
        if (rt[i]) { queue[(front + count) % 20] = i; ++count; }
        else {
            long long tat = time - at[i], wt = tat - bt[i];
            printf("P%d\t%lld\t%lld\n", i + 1, tat, wt);
            waiting += wt; turnaround += tat; ++done;
        }
    }
    printf("Average Waiting Time = %.2f\nAverage Turnaround Time = %.2f\n",
           (double)waiting / n, (double)turnaround / n);
    return 0;
}
