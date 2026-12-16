#include <stdio.h>
#include <stdlib.h>

int main()
{
   int req[20], n, head, size;
   int i, j, total = 0, temp, initial;

  printf("Enter number of requests: ");
  scanf("%d", &n);

  printf("Enter request queue:\n");
  for(i = 0; i < n; i++)
     scanf("%d", &req[i]);

  printf("Enter initial head position: ");
  scanf("%d", &head);
  initial = head;

  printf("Enter disk size: ");
  scanf("%d", &size);

  // Sort requests
  for(i = 0; i < n-1; i++)
  {
     for(j = i+1; j < n; j++)
     {
        if(req[i] > req[j])
        {
           temp = req[i];
           req[i] = req[j];
           req[j] = temp;
        }
     }
  }

  printf("\nC-SCAN Disk Scheduling\n");

  // Service requests greater than or equal to head
  for(i = 0; i < n; i++)
  {
     if(req[i] >= head)
     {
        total += abs(head - req[i]);
        printf("%d -> %d\n", head, req[i]);
          head = req[i];
      }
  }

  // Move to last cylinder
  total += abs(head - (size - 1));
  printf("%d -> %d\n", head, size - 1);
  head = size - 1;
  printf("%d -> %d\n", head, 0);

  // Jump to cylinder 0
  total += size - 1;
  head = 0;

  // Service remaining requests
  for(i = 0; i < n; i++)
  {
     if(req[i] < initial) // requests before initial head
     {
        total += abs(head - req[i]);
        printf("%d -> %d\n", head, req[i]);
        head = req[i];
     }
  }

  printf("\nTotal Head Movement = %d\n", total);

  return 0;
}
