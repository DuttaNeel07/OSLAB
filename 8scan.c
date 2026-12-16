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

  // Sort requests in ascending order
  for(i = 0; i < n - 1; i++)
  {
     for(j = i + 1; j < n; j++)
     {
        if(req[i] > req[j])
        {
           temp = req[i];
           req[i] = req[j];
           req[j] = temp;
        }
     }
  }

  printf("\nSCAN Disk Scheduling\n");

  // Service requests to the right
  for(i = 0; i < n; i++)
  {
     if(req[i] >= head)
     {
        total += abs(head - req[i]);
        printf("%d -> %d\n", head, req[i]);
            head = req[i];
        }
    }

    // Move to the last cylinder
    total += abs(head - (size - 1));
    printf("%d -> %d\n", head, size - 1);
    head = size - 1;

    // Reverse direction and service remaining requests
    for(i = n - 1; i >= 0; i--)
    {
       if(req[i] < initial)
       {
          total += abs(head - req[i]);
          printf("%d -> %d\n", head, req[i]);
          head = req[i];
       }
    }

    printf("Total Head Movement = %d\n", total);

    return 0;
}
