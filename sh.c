#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>

#define MAXLINE 256

static void sig_int(int);

int
main(void)
{
	char buf[MAXLINE];
	pid_t pid;
	int status;
	
	struct sigaction sa;
	sa.sa_handler = sig_int;
	sigfillset(&sa.sa_mask);
	sa.sa_flags = SA_RESTART;
	if(sigaction(SIGINT, &sa, NULL) < 0) {
		perror("sh");
		return 1;
	}
	
	printf("%% ");
	fflush(stdout);
	while(fgets(buf, MAXLINE, stdin) != NULL) {
		if(buf[strlen(buf) - 1] == '\n')
			buf[strlen(buf) - 1] = '\0';
		
		if(strcmp(buf, "exit") == 0)
			return 0;
		
		if((pid = fork()) < 0) {
			fprintf(stderr, "fork error\n");
			return 1;
		} else if(pid == 0) {
			execlp(buf, buf, (char *) 0);
			fprintf(stderr, "couldn't execute: %s\n", buf);
			return 127;
		}
		
		if((pid = waitpid(pid, &status, 0)) < 0) {
			fprintf(stderr, "waitpid error\n");
			return 1;
		}
		printf("%% ");
		fflush(stdout);
	}
	return 0;
}

void
sig_int(int signo)
{
	(void)signo;
	printf("\n%% ");
	fflush(stdout);
}
