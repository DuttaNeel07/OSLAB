/* Lab 7: worst. */
#include <stdio.h>

int main(void)
{
   int b[20], p[20], i, j, worst, nb, np;

    printf("Enter number of memory blocks: ");
    if (scanf("%d", &nb) != 1) { fprintf(stderr, "Invalid input.\n"); return 1; }
if (nb < 1 || nb > 20) { fprintf(stderr, "Count must be 1..20.\n"); return 1; }

    printf("Enter block sizes:\n");
    for(i = 0; i < nb; i++)
       if (scanf("%d", &b[i]) != 1 || b[i] < 0 || b[i] > 1000000) { fprintf(stderr, "Invalid input.\n"); return 1; }

    printf("Enter number of processes: ");
    if (scanf("%d", &np) != 1) { fprintf(stderr, "Invalid input.\n"); return 1; }
if (np < 1 || np > 20) { fprintf(stderr, "Count must be 1..20.\n"); return 1; }

    printf("Enter process sizes:\n");
    for(i = 0; i < np; i++)
       if (scanf("%d", &p[i]) != 1 || p[i] < 0 || p[i] > 1000000) { fprintf(stderr, "Invalid input.\n"); return 1; }

    for(i = 0; i < np; i++)
    {
       worst = -1;

        for(j = 0; j < nb; j++)
        {
           if(b[j] >= p[i])
           {
              if(worst == -1 || b[j] > b[worst])
                 worst = j;
           }
        }

        if(worst != -1)
        {
           printf("Process %d allocated to Block %d\n",
               i + 1, worst + 1);

          b[worst] = b[worst] - p[i];
        }
        else
           printf("Process %d not allocated\n", i + 1);
    }

    return 0;
}
