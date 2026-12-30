#ifndef PARSER_H
#define PARSER_H
struct redirect{
	char *infile;	
	char *outfile;
	int append;
};
int parse_line(char *line, char **argv, int max_args);

#endif
