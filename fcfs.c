/* Lab 3: fcfs. */
#include<stdio.h>
int main(void)
{
int n,bt[20],wt[20],tat[20],i,j;
float avwt=0.0,avtat=0.0;
printf("Enter total number of processes(maximum 20): ");
if (scanf("%d",&n) != 1) { fprintf(stderr, "Invalid input.\n"); return 1; }
if (n < 1 || n > 20) { fprintf(stderr, "Count must be 1..20.\n"); return 1; }
printf("\nEnter Process Burst Time:\n");
for(i=0;i<n;i++)
{
printf("P[%d]: ", i+1);
if (scanf("%d",&bt[i]) != 1 || bt[i] < 0 || bt[i] > 1000000) { fprintf(stderr, "Invalid input.\n"); return 1; }
}
wt[0]=0;
for(i=1;i<n;i++)
{
wt[i]=0;
for(j=0;j<i;j++)
wt[i]+=bt[j];
}

printf("\nProcess\t\tBurst Time\tWaiting Time\tTurnaround Time");
//calculating turnaround time
for(i=0;i<n;i++)
{
tat[i]=bt[i]+wt[i];
avwt+=wt[i];
avtat+=tat[i];
printf("\nP[%d]\t\t%d\t\t%d\t\t%d",i+1,bt[i],wt[i],tat[i]);
}
avwt/=n;
avtat/=n;
printf("\n\nAverage Waiting Time:%f",avwt);
printf("\nAverage Turnaround Time:%f\n",avtat);
return 0;
}
