#include <stdio.h>              
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <readline/readline.h>
#include <readline/history.h>
#include "parser.h"
#include "executor.h"

#define MAX_ARGS 64

static void sigint_prompt(int sig) {
    (void)sig;
    write(STDOUT_FILENO, "\n", 1);
    rl_on_new_line();               // tell readline we're on a fresh line
    rl_replace_line("", 0);         // discard what was typed
    rl_redisplay();                 // redraw the prompt
}

static void set_sigint(void (*handler)(int)) {
    struct sigaction sa;
    sa.sa_handler = handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);
}

// Handles one line. Returns 1 if the shell should exit, otherwise 0.
static int run_line(char *line) {
    char *argv[MAX_ARGS];

    int argc = parse_line(line, argv, MAX_ARGS);
    if (argc == 0)
        return 0;

    char **cmds[MAX_CMDS];
    int ncmds = split_pipeline(argv, cmds, MAX_CMDS);
    if (ncmds == -1)
        return 0;

    struct redirect rs[MAX_CMDS];
    for (int i = 0; i < ncmds; i++) {
        if (parse_redirect(cmds[i], &rs[i]) == -1)
            return 0;
        if (cmds[i][0] == NULL) {
            fprintf(stderr, "quarky: syntax error: missing command\n");
            return 0;
        }
    }

    if (ncmds == 1 && strcmp(cmds[0][0], "exit") == 0)
        return 1;

    if (ncmds == 1 && strcmp(cmds[0][0], "cd") == 0) {
        const char *dir = cmds[0][1] ? cmds[0][1] : getenv("HOME");
        if (dir == NULL || chdir(dir) == -1)
            perror("cd");
        return 0;
    }

    set_sigint(SIG_IGN);            // shell ignores Ctrl+C while a command runs
    if (ncmds == 1)
        execute(cmds[0], &rs[0]);
    else
        execute_pipeline(cmds, rs, ncmds);
    set_sigint(sigint_prompt);      // back to the prompt behavior
    return 0;
}

int main(void) {
    rl_catch_signals = 0;           // we handle SIGINT ourselves
    set_sigint(sigint_prompt);

    while (1) {
        char *line = readline("quarky> ");
        if (line == NULL) {         // Ctrl+D on an empty line
            printf("exit\n");
            break;
        }
        if (*line)                  // don't store empty lines
            add_history(line);

        int quit = run_line(line);
        free(line);                 // the only free, every iteration
        if (quit)
            break;
    }
    return 0;
}
