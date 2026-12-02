#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

/* sigaction()을 이용한 사용자 정의 signal() 구현 */
void (*signal(int signo, void (*func)(int)))(int)
{
    struct sigaction act, oact;

    act.sa_handler = func;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    if (sigaction(signo, &act, &oact) < 0)
        return SIG_ERR;

    return oact.sa_handler;
}

void alarmHandler(int signo)
{
    printf("Wake up\n");
    exit(0);
}

/* 알람 시그널을 처리한다. */
int main()
{
    signal(SIGALRM, alarmHandler);
    alarm(5);   /* 알람 시간 설정 */
    short i = 0;
    while (1) {
        sleep(1);
        i++;
        printf("%d second\n", i);
    }
    printf("end\n");
}
