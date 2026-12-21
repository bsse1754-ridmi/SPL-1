#ifndef LEARNING22_CLI_H
#define LEARNING22_CLI_H
#include <stddef.h>
#define CLI_FILES 16
#define CLI_NAME 32
#define CLI_LINE 256
#define CLI_ARGS 4
typedef struct { char names[CLI_FILES][CLI_NAME]; int used[CLI_FILES]; } CliState;
void cli_init(CliState *state);
/* Returns 0 for success, -1 for an invalid command, 1 for exit. */
int cli_execute(CliState *state,const char *line,char *output,size_t capacity);
#endif
