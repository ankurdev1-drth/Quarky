//----- THIS WILL BE THE MAIN FILE -----

#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>

int main(void){ 
	char *line = NULL; size_t len = 0;  ssize_t n;
	while(1){
	printf("Quarky>");
	fflush(stdout);
	n = getline(&line, &len, stdin);	//Here n is ssize_t which signed size type hence allowing to hold negative values 
	if ( n == -1){
		 printf("\n");
		break;
	}
	printf("%s", line); //WARNING here line is a string!!
	}
	free(line);

	//Turning the lines into argument vectors
	char *argv[64]; int i = 0;
	char *token = strtok(line, " \t\n"); //strtoq replaces delimiters(spaces, tabs, newlines) with `\0` and doesn't allocate separate memory for each word
	while (token != NULL && i < 64)
	{
		argv[i] = token;
		i++;
		
		token = strtok(NULL, "	\t\n");
	}
	for (int j = 0; j < i; j++)
    	{
        	printf("argv[d] = \"%s\"\n", j, argv[j]);
    	}
	free(line);
		
	


	return 0;
}

