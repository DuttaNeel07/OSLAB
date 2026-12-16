#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

int main()
{
   char *ptr;
   int size = 1024;

    // Allocate memory using mmap( )
    ptr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS,
           -1, 0);

    if (ptr == MAP_FAILED)
    {
       printf("Memory allocation failed\n");
       return 1;
    }

    printf("Memory allocated successfully!\n");

    // Get input from user
    printf("Enter a string: ");
    fgets(ptr, size, stdin);

    // Display stored data
    printf("Stored data: %s", ptr);

    // Release allocated memory
    if (munmap(ptr, size) == 0)
       printf("\nMemory released successfully!\n");
    else
       printf("\nMemory release failed!\n");

    return 0;
}
