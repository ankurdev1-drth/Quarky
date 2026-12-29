//----- THIS WILL BE THE MAIN FILE -----

#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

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
		//Printing the words so that we can test the parser
		for( int j = 0; j<args; j++){
			printf("argv[%d] = \"%s\"\n", j, argv[j]);
		}
	}
	free(line);
	return 0;
}

