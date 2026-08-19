#ifndef PARSER_H
#define PARSER_H

#include "token.h"

#define MAX_COMMANDS 20
#define MAX_ARGS 50

typedef struct
{
    char *argv[MAX_ARGS];

    int argc;

    char *input;
    char *output;

    int append;
    int background;

} Command;


typedef struct
{
    Command commands[MAX_COMMANDS];

    int command_count;

} Pipeline;


/* Initialize a command */
void command_init(Command *cmd);


/* Free memory used by a command */
void command_free(Command *cmd);


/* Free memory used by pipeline */
void pipeline_free(Pipeline *pipeline);


/* Parse tokens into pipeline */
int parse(Token tokens[], int token_count, Pipeline *pipeline);


/* Print pipeline information */
void pipeline_print(const Pipeline *pipeline);

#endif
