/* Lab 6: optimal. */
#include <stdio.h>

int main(void)
{
   int pages[20], frames[10];
   int n, f, i, j, k;
   int faults = 0, found, pos, farthest, next;

  printf("Enter number of pages: ");
  if (scanf("%d", &n) != 1) { fprintf(stderr, "Invalid input.\n"); return 1; }
if (n < 1 || n > 20) { fprintf(stderr, "Count must be 1..20.\n"); return 1; }

  printf("Enter reference string: ");
  for(i = 0; i < n; i++)
     if (scanf("%d", &pages[i]) != 1 || pages[i] < 0 || pages[i] > 1000000) { fprintf(stderr, "Invalid input.\n"); return 1; }

  printf("Enter number of frames: ");
  if (scanf("%d", &f) != 1) { fprintf(stderr, "Invalid input.\n"); return 1; }
if (f < 1 || f > 10) { fprintf(stderr, "Frames must be 1..10.\n"); return 1; }

  for(i = 0; i < f; i++)
     frames[i] = -1;

  for(i = 0; i < n; i++)
  {
     found = 0;

     for(j = 0; j < f; j++)
     {
        if(frames[j] == pages[i])
        {
           found = 1;
           break;
        }
     }

     if(found == 0)
     {
        pos = -1;
        farthest = -1;

        for(j = 0; j < f; j++)
        {
           if(frames[j] == -1)
           {
              pos = j;
                      break;
                  }

                  next = n;

                  for(k = i + 1; k < n; k++)
                  {
                     if(frames[j] == pages[k])
                     {
                        next = k;
                        break;
                     }
                  }

                  if(next > farthest)
                  {
                     farthest = next;
                     pos = j;
                  }
              }

              frames[pos] = pages[i];
              faults++;
          }
     }

                  printf("Total Page Faults = %d", faults);

     return 0;
       }
