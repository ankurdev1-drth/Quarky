#include <sys/wait.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include "executor.h"
int execute(char **argv) {
	int status;
		pid_t pid = fork();   //created a child porcess	
	
	
	    if (pid == -1) {                    // fork failed
	        perror("fork");
	        return -1;
	    }
	
	    if (pid == 0) {                     // child: become the command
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
