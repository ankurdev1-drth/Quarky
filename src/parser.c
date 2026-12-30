#include <string.h>
#include "parser.h"
#include <stdio.h>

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

int parse_redirect(char **argv, struct redirect *r){
	r->infile = NULL;
	r->outfile = NULL;
	r->append = 0;
	
	int j = 0;
	for (int i = 0; argv[i] != NULL; i++){
		if (strcmp(argv[i], ">") == 0){
			if(argv[i+1] == NULL){
				fprintf(stderr, "quarky: syntax error: expected filename after '>'\n");
				return -1;
			} else {
				r->outfile = argv[i+1];
				r-> append = 0;
				i++;
			}
		} else if (strcmp(argv[i], ">>") == 0){    
                        if(argv[i+1] == NULL){ 
                                fprintf(stderr, "quarky: syntax error: expected filename after '>'\n");
                                return -1; 
                        } else { 
                                r->outfile = argv[i+1]; 
                                r-> append = 1; 
                                i++; 
                        }
			
		} else if (strcmp(argv[i], "<") == 0){    
                        if(argv[i+1] == NULL){
                                fprintf(stderr, "quarky: syntax error: expected filename after '>'\n");
                                return -1;
                        } else {
                                r->infile = argv[i+1];
                                i++;			//We are not using append here because append is only applied to the outfile not the infile
                        }
		} else { 
			argv[j++] = argv[i]; 
		}
	}
	argv[j] = NULL;
	return 0;
}
