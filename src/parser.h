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
int split_pipeline(char **argv, char **cmds[], int max_cmds);


#endif
