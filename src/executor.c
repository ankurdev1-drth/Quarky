#include <sys/wait.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include "executor.h"
#include "parser.h"
#include <fcntl.h>

//prototype:
static void apply_redirects(struct redirect *r);
int execute_pipeline(char **cmds[], struct redirect rs[], int n);


int execute(char **argv, struct redirect *r) {
	int status;
		pid_t pid = fork();   //created a child porcess	
	
	
	    if (pid == -1) {                    // fork failed
	        perror("fork");
	        return -1;
	    }
	
	    if (pid == 0) {                     // child: become the command
	
		if(r->outfile !=NULL){
			int flags = O_WRONLY | O_CREAT | (r->append?O_APPEND : O_TRUNC);
			int fd = open(r->outfile, flags, 0644);
			if (fd == -1){ 
					perror(r->outfile); 
					_exit(1); 
				}
			dup2(fd, STDOUT_FILENO);
			close(fd);
		}
			
		if (r->infile != NULL) {
			int fd = open(r->infile, O_RDONLY);
			if (fd == -1) { perror(r->infile);_exit(1); }
			dup2(fd, STDIN_FILENO);
			close(fd);
		}

	        execvp(argv[0], argv);
	        perror(argv[0]);                // only reached if execvp failed
	        _exit(127);                     // 127 = "command not found" by convention
	    }
	
	    // parent: wait for the child to finish
	    if (waitpid(pid, &status, 0) == -1) {
	        perror("waitpid");
	        return -1;
	    }

	    if (WIFEXITED(status))              // exited normally
	        return WEXITSTATUS(status);
	    return 1;                           // killed by a signal
}

static void apply_redirects(struct redirect *r) {
	if (r->infile != NULL){
		int fd = open(r->infile, O_RDONLY);
		if (fd == -1) { perror(r->infile); _exit(1); }
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	if (r->outfile != NULL){
		int flags = O_WRONLY | O_CREAT | (r->append? O_APPEND; O_TRUNIC);
		int fd = open(r->outfile, flags, 0644);
		if (fd == -1) {perror(r->outfile);_exit(1);}
		dup2(fd, STDOUT_FILENO);
		close(fd);
	 }
}
