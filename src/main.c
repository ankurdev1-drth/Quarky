//----- THIS WILL BE THE MAIN FILE -----

#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "parser.h"
#include "executor.h"


#define MAX_ARGS 64
int main(void){ 
	char *line = NULL; 
	size_t len = 0;  
	ssize_t n;
	char *argv[MAX_ARGS];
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
		if (parse_redirects(argv, &r) == -1)
			continue;
		
		execute(argv, &r);
	}
	free(line);
	return 0;
}

