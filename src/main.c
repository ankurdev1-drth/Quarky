//----- THIS WILL BE THE MAIN FILE -----

#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "parser.h"
#include "executor.h"
#include <signal.h>
#include <readline/readline.h>
#include <readline/history.h>

#define MAX_ARGS 64





int main(void){ 
	char *line = NULL; 
	size_t len = 0;  
	ssize_t n;
	char *argv[MAX_ARGS];
	
	//To ignore the behaviour of Ctrl+C
	struct sigaction sa;
	sa.sa_handler = SIG_IGN;		//for ignoring the signal
	sigemptyset(&sa.sa_mask); // block no extra signals while handling	or simply initializer the signalmask to empty
	sa.sa_flags = 0;	
	sigaction(SIGINT, &sa, NULL);		//apply it to SIGINT	

	while (1) {
		printf("quarky>");
		fflush(stdout);
	
				
		n = getline(&line, &len, stdin);	//Here n is ssize_t which signed size type hence allowing to hold negative values 
		if ( n == -1){  //Ctrl+D
		 printf("\n");
		break;
		}
		
		int args = parse_line(line, argv, MAX_ARGS);
		if (args == 0)	//blank line: just show the prompt again
			continue; 
		
		//Seperate commands, cut at each '|'
		char **cmds[MAX_CMDS];
		int ncmds = split_pipeline(argv, cmds, MAX_CMDS);
		if (ncmds == -1)
			continue;
		
	
		//Strip < > >> out of each command
		struct redirect rs[MAX_CMDS];
		int bad = 0;
		for (int i = 0; i < ncmds; i++) {
			if (parse_redirect(cmds[i], &rs[i]) == -1) {
				bad = 1;
				break;
			}
			if (cmds[i][0] == NULL) {
				fprintf(stderr, "quarky:syntax error: missing command\n");
			bad = 1;
			break;
			}
		}
		if (bad)
			continue;

		//built-ins:
		if (strcmp(argv[0], "exit") == 0)
			break;
		
		if (strcmp(argv[0], "cd") == 0) {
			const char *dir = argv[1]? argv[1] : getenv("HOME");
		if (dir == NULL || chdir(dir) == -1)
			perror("cd");	
		continue;
		}

		struct redirect r;
		if (parse_redirect(argv, &r) == -1)
			continue;
		
		//runing it
		if (ncmds == 1)
			execute(cmds[0], &rs[0]);
		else
			execute_pipeline(cmds, rs, ncmds);
	}
	free(line);
	return 0;
}

