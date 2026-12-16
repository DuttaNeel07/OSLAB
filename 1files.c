#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int main()
{
   int choice;
   char command[500];
   while (1)
   {
      printf("\n===== Linux File Management =====\n");
      printf("1. Display current directory (pwd)\n");
      printf("2. List files and directories (ls)\n");
      printf("3. Change directory (cd)\n");
      printf("4. Create a new file and enter contents\n");
      printf("5. Copy file (cp)\n");
      printf("6. Move/Rename file (mv)\n");
      printf("7. Display file contents (cat)\n");
      printf("8. Remove file (rm)\n");
      printf("9. Display message (echo)\n");
      printf("10. Exit\n");

    printf("\nEnter your choice: ");
    scanf("%d", &choice);
    switch (choice)
    {
       case 1:
         system("pwd");
         break;

      case 2:
        system("ls");
        break;

      case 3:
      {
        char directory[100];

         printf("Enter directory path: ");
         scanf("%s", directory);

         if (chdir(directory) == -1)
             perror("cd");
         else
             system("pwd");

         break;
}

case 4:
{
  char filename[100];
  char content[400];

    printf("Enter new file name: ");
    scanf("%s", filename);

    /* Create the file */
    sprintf(command, "touch %s", filename);
    system(command);

    printf("File created successfully.\n");
    getchar();

    /* Enter file contents */
    printf("Enter file contents: ");
    fgets(content, sizeof(content), stdin);

    content[strcspn(content, "\n")] = '\0';
    sprintf(command, "echo \"%s\" > %s", content, filename);
    system(command);

    printf("Contents written to the file successfully.\n");

    break;
}


case 5:
{
  char source[100], destination[100];
  printf("Enter source file: ");
  scanf("%s", source);
  printf("Enter destination file: ");
  scanf("%s", destination);
  sprintf(command, "cp %s %s", source, destination);
  system(command);
  printf("File copied successfully.\n");
  break;
}
case 6:
{
  char oldname[100], newname[100];
    printf("Enter old file name: ");
    scanf("%s", oldname);

    printf("Enter new file name: ");
    scanf("%s", newname);

    sprintf(command, "mv %s %s", oldname, newname);
    system(command);

    printf("File moved/renamed successfully.\n");

    break;
}

 case 7:
 {
   char filename[100];
   printf("Enter file name: ");
   scanf("%s", filename);
   sprintf(command, "cat %s", filename);
   system(command);
   break;
 }
case 8:
 {
   char filename[100];

    printf("Enter file name to remove: ");
    scanf("%s", filename);

    sprintf(command, "rm %s", filename);
    system(command);

    printf("File removed successfully.\n");

    break;
}

case 9:
{
  char message[400];
  getchar();
  printf("Enter message: ");
  fgets(message, sizeof(message), stdin);
  message[strcspn(message, "\n")] = '\0';
           sprintf(command, "echo \"%s\"", message);
           system(command);
           break;
        }
        case 10:
          printf("Exiting program...\n");
          exit(0);
        default:
          printf("Invalid choice!\n");
    }
  }
  return 0;
}
