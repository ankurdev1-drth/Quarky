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


int split_pipeline(char **argv, char **cmds[], int max_cmds) {
	int n = 0;
	cmds[n++] = argv; // first command starts at argv[0]
	for(int i =0; argv[i] != NULL; i++){
		if (strcmp(argv[i], "|") == 0) {
		     argv[i] = NULL; // ends the current command
		     
		     if (cmds[n-1][0] == NULL){
				fprintf(stderr, "quarky: syntax error: exepcted command before '|'\n");
		    		return -1;
		     }
		     if (argv[i+1] == NULL){
				fprintf(stderr, "quarky: syntax error: expected command after '|'\n");
				return -1;
		     }
		     if (n >= max_cmds) {
			fprintf(stderr, "quark:too many commands in pipeline\n");
			return -1;
		     } 
			cmds[n++] = &argv[i+1]; 	//next command starts after the '|'
		}
	}
	return n; 
}
