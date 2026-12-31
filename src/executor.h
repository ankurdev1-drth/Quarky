#include "parser.h"
#ifndef EXECUTOR_H
#define EXECUTOR_H

int execute(char **argv, struct redirect *r);
int execute_pipeline(char **cmds[], struct redirect rs[], int n);
#endif
