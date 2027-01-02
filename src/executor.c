#include <sys/wait.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include "executor.h"
#include "parser.h"
#include <fcntl.h>
#include <signal.h>

//prototype:
static void apply_redirects(struct redirect *r);
int execute_pipeline(char **cmds[], struct redirect rs[], int n);
static void reset_signals(void);
static int decode_status (int status);

int execute(char **argv, struct redirect *r) {
	int status;
		pid_t pid = fork();   //created a child porcess	
			
		
	    if (pid == -1) {                    // fork failed
	        perror("fork");
	        return -1;
	    }
	
	    if (pid == 0) {              
	
		apply_redirects(r);	
		
		reset_signals();	
	        execvp(argv[0], argv);
	        perror(argv[0]);                // only reached if execvp failed
	        _exit(127);                     // 127 = "command not found" by convention
	    }
	
	    // parent: wait for the child to finish
	    if (waitpid(pid, &status, 0) == -1) {
	        perror("waitpid");
	        return -1;
	    }

	    if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)              // exited normally
	        write(STDOUT_FILENO, "\n", 1);			
	    return decode_status(status);
}

static void apply_redirects(struct redirect *r) {
	if (r->infile != NULL){
		int fd = open(r->infile, O_RDONLY);
		if (fd == -1) { perror(r->infile); _exit(1); }
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	if (r->outfile != NULL){
		int flags = O_WRONLY | O_CREAT | (r->append? O_APPEND: O_TRUNC);
		int fd = open(r->outfile, flags, 0644);
		if (fd == -1) {perror(r->outfile);_exit(1);}
		dup2(fd, STDOUT_FILENO);
		close(fd);
	 }
}



int execute_pipeline(char **cmds[], struct redirect rs[], int n) {
	pid_t pids[MAX_CMDS];
	int started = 0;
	int prev_read = -1;
	int failed = 0;
	for (int i = 0; i < n; i++) {
	int fds[2] = {-1, -1};
	
	if (i < n -1 && pipe(fds) == -1) {
		perror("pipe");
		failed = 1;
		break;
	}
	
	pid_t pid = fork();
	if (pid == -1) {
		perror("fork");
		if (fds[0] != -1) { close(fds[0]); close(fds[1]);}
		failed = 1;
		break;
	}
	
	if (pid == 0) {
		if (prev_read != -1) {
			dup2(prev_read, STDIN_FILENO);
			close(prev_read);
		}
		if (fds[1] != -1) {
			dup2(fds[1], STDIN_FILENO);
			close(fds[0]);
			close(fds[1]);
		}
		
		apply_redirects(&rs[i]);  // a > or < overrides the pipe

		reset_signals();	
		execvp(cmds[i][0], cmds[1]);
		perror(cmds[i][0]);
		_exit(127);
	}
	
	//parent
	pids[started++] = pid;
	if (prev_read != -1) close (prev_read); 	//done with the old read end
	if (fds[1] != -1) close(fds[1]);	// the parent never writes
	prev_read = fds[0];			//keep for the next child
	}
	
	if (prev_read != -1)  close (prev_read);
	
	int interrupted = 0;
	int last_status = 1;
	for (int i = 0; i < started; i++){
		int status;
		waitpid(pids[i], &status, 0);
		if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
			interrupted = 1;
		if ( i == started -1)
			last_status = decode_status(status);
	 }	
	if (interrupted)
		write(STDOUT_FILENO, "\n", 1);
	
	return failed? -1 : last_status;
}


static void reset_signals(void) {
	struct sigaction san;
	san.sa_handler = SIG_DFL;
	sigemptyset(&san.sa_mask);
	san.sa_flags = 0;
		
	sigaction(SIGINT, &san,  NULL); //applied!
}



static int decode_status(int status) {
	if (WIFEXITED(status))
		return WEXITSTATUS(status);
	if (WIFSIGNALED(status))
		return 128 + WTERMSIG(status);		//130 for Ctrl+C
	return 1;
}
