#include <string.h>
#include "parser.h"

int parse_line(char *line, char **argv, int max_args){
	int count = 0;
	char *tik;
	tik = strtok(line, " \t\n");
	while (tik != NULL && count < max_args-1)
	{
	        argv[count] = tik;
        	count++;

        	tik = strtok(NULL, " \t\n");
    	}
	argv[count] = NULL;		//execvp needs this

    return count;
}
