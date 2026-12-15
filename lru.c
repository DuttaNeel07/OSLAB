/* Lab 6: lru. */
#include<stdio.h>
#include<limits.h>

int checkHit(int incomingPage, int queue[], int occupied){
  for(int i = 0; i < occupied; i++){
      if(incomingPage == queue[i])
         return 1;
   }
   return 0;
}

void printFrame(int queue[], int occupied)
{
  for(int i = 0; i < occupied; i++)
     printf("%d\t",queue[i]);
}

int main(void)
{
   int incomingStream[] = {7,0,1,2,0,3,0,4,2,3,0,3,2,1,2,0,1,7,0,1};
   int n = sizeof(incomingStream)/sizeof(incomingStream[0]);
   int frames = 3;
   int queue[n];
   int distance[n];
   int occupied = 0;
   int pagefault = 0;

  printf("Page Frame1 Frame2 Frame3\n");

  for(int i = 0;i < n; i++)
  {
     printf("%d: \t",incomingStream[i]);
     if(checkHit(incomingStream[i], queue, occupied)){
        printFrame(queue, occupied);
     }
     else if(occupied < frames){
        queue[occupied] = incomingStream[i];
        pagefault++;
        occupied++;
        printFrame(queue, occupied);
     }
     else{

       int max = INT_MIN;
       int index = 0;
       for (int j = 0; j < frames; j++)
       {
          distance[j] = 0;
          for(int k = i - 1; k >= 0; k--)
          {
             ++distance[j];

             if(queue[j] == incomingStream[k])
                break;
          }
           if(distance[j] > max){
             max = distance[j];
             index = j;
          }
       }
       queue[index] = incomingStream[i];
       printFrame(queue, occupied);
       pagefault++;
     }
     printf("\n");
   }
   printf("Page Fault: %d",pagefault);
 return 0;
}
