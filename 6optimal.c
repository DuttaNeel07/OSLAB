#include <stdio.h>

int main()
{
   int pages[20], frames[10];
   int n, f, i, j, k;
   int faults = 0, found, pos, farthest, next;

  printf("Enter number of pages: ");
  scanf("%d", &n);

  printf("Enter reference string: ");
  for(i = 0; i < n; i++)
     scanf("%d", &pages[i]);

  printf("Enter number of frames: ");
  scanf("%d", &f);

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
