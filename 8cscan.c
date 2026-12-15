/* Lab 8: CSCAN disk scheduling; SCAN variants move right first. */
#include <stdio.h>
#include <stdlib.h>
static void move(int *head, int target, long long *total)
{
    printf("%d -> %d\n", *head, target);
    *total += llabs((long long)*head - target);
    *head = target;
}
int main(void)
{
    int req[20], n, head;
    long long total = 0;
    printf("Enter number of requests (1..20): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 20) return 1;
    puts("Enter request queue:");
    for (int i = 0; i < n; ++i)
        if (scanf("%d", &req[i]) != 1 || req[i] < 0) return 1;
    printf("Enter initial head position: ");
    if (scanf("%d", &head) != 1 || head < 0) return 1;
    int size;
    printf("Enter disk size: ");
    if (scanf("%d", &size) != 1 || size < 1 || head >= size) return 1;
    for (int i = 0; i < n; ++i) if (req[i] >= size) return 1;
    for (int i = 1; i < n; ++i) {
        int key = req[i], j = i;
        while (j > 0 && req[j - 1] > key) { req[j] = req[j - 1]; --j; }
        req[j] = key;
    }
    int split = 0;
    while (split < n && req[split] < head) ++split;
    for (int i = split; i < n; ++i) move(&head, req[i], &total);
    /* Only travel to the endpoint when requests remain on the other side. */
    if (split > 0) {
        move(&head, size - 1, &total);
        move(&head, 0, &total);
        for (int i = 0; i < split; ++i) move(&head, req[i], &total);
    }
    printf("Total Head Movement = %lld\n", total);
    return 0;
}
