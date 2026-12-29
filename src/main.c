//----- THIS WILL BE THE MAIN FILE -----

#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
int main(void){ 
	char *line = NULL; size_t len = 0;  ssize_t n;
	while(1){
	printf("Quarky>");
	fflush(stdout);
	n = getline(&line, &len, stdin);	//Here n is ssize_t which signed size type hence allowing to hold negative values 
	if( n == -1){
		printf("\n");
		break;
	}
	printf("%s", &line); //WARNING here line is a string!!
	}
	free(line);
	return 0;
}

