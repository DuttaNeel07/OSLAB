/* Lab 1: file management using Linux commands, with literal argument passing. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>
static int line(const char *prompt, char *buf, size_t size)
{
    printf("%s", prompt);
    if (!fgets(buf, (int)size, stdin)) return 0;
    size_t n = strcspn(buf, "\n");
    if (buf[n] != '\n' && !feof(stdin)) {
        int c; while ((c = getchar()) != '\n' && c != EOF) {}
        fputs("Input too long.\n", stderr); return 0;
    }
    buf[n] = '\0'; return 1;
}
static void command(char *const args[])
{
    fflush(stdout);
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return; }
    if (pid == 0) { execvp(args[0], args); perror(args[0]); _exit(127); }
    int status;
    if (waitpid(pid, &status, 0) < 0) perror("waitpid");
    else if (!WIFEXITED(status) || WEXITSTATUS(status)) fputs("Command failed.\n", stderr);
}
int main(void)
{
    char choice[32], a[1024], b[1024], content[4096];
    for (;;) {
        puts("\n1. pwd\n2. ls\n3. cd\n4. Create file and contents\n5. cp\n6. mv\n7. cat\n8. rm\n9. echo\n10. Exit");
        if (!line("Choice: ", choice, sizeof choice)) return 0;
        char *end; errno = 0; long c = strtol(choice, &end, 10);
        if (errno || end == choice || *end) { puts("Invalid choice."); continue; }
        if (c == 10) return 0;
        if (c == 1) { char *args[] = {"pwd", NULL}; command(args); }
        else if (c == 2) { char *args[] = {"ls", NULL}; command(args); }
        else if (c == 3) {
            if (!line("Directory: ", a, sizeof a)) return 1;
            if (chdir(a)) perror("chdir");
            else { char *args[] = {"pwd", NULL}; command(args); }
        } else if (c == 4) {
            if (!line("Filename: ", a, sizeof a) || !line("Contents: ", content, sizeof content)) return 1;
            FILE *f = fopen(a, "w");
            if (!f) { perror("fopen"); continue; }
            int failed = fprintf(f, "%s\n", content) < 0;
            if (fclose(f)) failed = 1;
            if (failed) fputs("Write failed.\n", stderr);
            else puts("File written successfully.");
        } else if (c == 5 || c == 6) {
            if (!line("Source: ", a, sizeof a) || !line("Destination: ", b, sizeof b)) return 1;
            char *args[] = {c == 5 ? "cp" : "mv", "--", a, b, NULL}; command(args);
        } else if (c == 7 || c == 8) {
            if (!line("Filename: ", a, sizeof a)) return 1;
            char *args[] = {c == 7 ? "cat" : "rm", "--", a, NULL}; command(args);
        } else if (c == 9) {
            if (!line("Message: ", a, sizeof a)) return 1;
            /* printf keeps messages beginning with - literal, like echo output. */
            char *args[] = {"printf", "%s\n", a, NULL}; command(args);
        } else puts("Invalid choice.");
    }
}
