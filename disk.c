/* Lab 8: DISK disk scheduling; SCAN variants move right first. */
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
    for (int i = 0; i < n; ++i) move(&head, req[i], &total);
    printf("Total Head Movement = %lld\n", total);
    return 0;
}
