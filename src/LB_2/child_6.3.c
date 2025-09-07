//Программа для проверки наследования обработки сигналов fork() и exec(), потомок

#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <signal.h>

int main() {
    printf("Child PID=%d after exec()\n", getpid());

    raise(SIGUSR1); 
    raise(SIGUSR2); 
    
    printf("No message if killed\n");
    return 0;
}
