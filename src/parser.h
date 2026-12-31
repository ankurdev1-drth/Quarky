#ifndef PARSER_H
#define PARSER_H
#define MAX_CMDS 16

struct redirect{
	char *infile;	
	char *outfile;
	int append;
};

int parse_line(char *line, char **argv, int max_args);
int parse_redirect(char **argv, struct redirect *r);



// Replaces each "|" with NULL and records where each command starts.
// Returns the number of commands, or -1 on a syntax err
int split_pipeline(char **argv, char **cmds[], int max_cmds);


#endif
