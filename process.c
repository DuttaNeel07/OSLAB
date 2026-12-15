/* Lab 2: process. */
#include<stdio.h>
#include<sys/types.h>
#include<stdlib.h>
#include<unistd.h>
#include<sys/wait.h>
int main(void)
{
    printf("Main Function: \n");
    int retval;
    fflush(stdout);
    pid_t pid=fork();
    if(pid<0){
    perror("fork"); return 1;

}
if(pid==0)
{
   printf("PID for Child process: %d\nPID of its parent process: %d\n",getpid(),getppid());
   fflush(stdout);
   execl("/bin/ls","ls","-l",(char *)NULL);
   perror("execl"); _exit(127);
}
else
{
  printf("PID of parent process: %d\n",getpid());
  if (waitpid(pid, &retval, 0) < 0) { perror("waitpid"); return 1; }
  if(WIFEXITED(retval)==1)
 {
   printf("Child terminated normally\n"); }
   else{
printf("Child terminated abnormally\n");
exit(0);
}
}
return 0;
}
