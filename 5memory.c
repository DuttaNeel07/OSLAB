/* Lab 5: mmap/munmap, with free and pmap snapshots on Linux. */
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
static void usage(const char *stage)
{
    printf("\n%s (PID %ld)\n", stage, (long)getpid());
    fflush(stdout);
#ifdef __linux__
    char cmd[128];
    if (system("free -h") != 0) fputs("free unavailable or failed.\n", stderr);
    snprintf(cmd, sizeof cmd, "pmap %ld", (long)getpid());
    if (system(cmd) != 0) fputs("pmap unavailable or failed.\n", stderr);
#else
    puts("Run on Linux for free/pmap memory snapshots.");
#endif
}
int main(void)
{
    const size_t size = 1024;
    usage("Before allocation");
    char *ptr = mmap(NULL, size, PROT_READ | PROT_WRITE,
                     MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (ptr == MAP_FAILED) { perror("mmap"); return 1; }
    printf("Memory allocated. Enter a string: ");
    if (!fgets(ptr, (int)size, stdin)) {
        munmap(ptr, size); fputs("No input.\n", stderr); return 1;
    }
    printf("Stored data: %s\n", ptr);
    usage("After allocation and write");
    if (munmap(ptr, size)) { perror("munmap"); return 1; }
    puts("Memory released successfully.");
    usage("After release");
    return 0;
}
