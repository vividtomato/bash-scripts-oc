// Программа для демонстрации наследования через fork(). Родитель открывает файл, затем порождает потомка

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main() {
    FILE *file = fopen("test.txt", "w+");
    fprintf(file, "parent\n");
    fflush(file);

    pid_t pid = fork();
    if (pid == 0) {
        fprintf(file, "child before exec\n");
        fflush(file); 
        execl("/bin/echo", "echo", "child after exec", NULL);
        perror("exec failed");
        return 1;
    } else {
        wait(NULL);
        fseek(file, 0, SEEK_SET);
        char buf[100];
        fread(buf, 1, 100, file);
        printf("File:\n%s", buf);
        fclose(file);
    }
    return 0;
}
