#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"


/* =========================================
   COMMAND INITIALIZATION
   ========================================= */
void command_init(Command *cmd)
{
    cmd->argc = 0;
    cmd->input = NULL;
    cmd->output = NULL;
    cmd->append = 0;
    cmd->background = 0;

    for (int i = 0; i < MAX_ARGS; i++)
    {
        cmd->argv[i] = NULL;
    }
}


/* =========================================
   FREE COMMAND
   ========================================= */
void command_free(Command *cmd)
{
    for (int i = 0; i < cmd->argc; i++)
    {
        free(cmd->argv[i]);
        cmd->argv[i] = NULL;
    }

    if (cmd->input != NULL)
    {
        free(cmd->input);
        cmd->input = NULL;
    }

    if (cmd->output != NULL)
    {
        free(cmd->output);
        cmd->output = NULL;
    }

    cmd->argc = 0;
}


/* =========================================
   FREE PIPELINE
   ========================================= */
void pipeline_free(Pipeline *pipeline)
{
    for (int i = 0;
         i < pipeline->command_count;
         i++)
    {
        command_free(&pipeline->commands[i]);
    }

    pipeline->command_count = 0;
}


/* =========================================
   DUPLICATE STRING
   ========================================= */
static char *copy_string(const char *str)
{
    if (str == NULL)
        return NULL;

    char *copy = malloc(strlen(str) + 1);

    if (copy == NULL)
        return NULL;

    strcpy(copy, str);

    return copy;
}


/* =========================================
   PARSER
   ========================================= */
int parse(Token tokens[],
          int token_count,
          Pipeline *pipeline)
{
    pipeline->command_count = 0;

    if (token_count <= 0)
        return 0;


    Command *current = NULL;

    /* Start first command */
    if (pipeline->command_count >= MAX_COMMANDS)
    {
        printf("Error: too many commands in pipeline\n");
        return 0;
    }

    current =
        &pipeline->commands[pipeline->command_count];

    command_init(current);

    pipeline->command_count++;


    int i = 0;

    while (i < token_count)
    {
        Token *token = &tokens[i];


        /* =================================
           END TOKEN
           ================================= */
        if (token->type == TOKEN_EOF)
        {
            break;
        }


        /* =================================
           PIPE
           ================================= */
        if (token->type == TOKEN_PIPE)
        {
            if (current->argc == 0)
            {
                printf("Error: empty command before pipe\n");

                pipeline_free(pipeline);
                return 0;
            }

            if (pipeline->command_count >= MAX_COMMANDS)
            {
                printf("Error: too many commands in pipeline\n");

                pipeline_free(pipeline);
                return 0;
            }


            current =
                &pipeline->commands[pipeline->command_count];

            command_init(current);

            pipeline->command_count++;

            i++;

            continue;
        }


        /* =================================
           INPUT REDIRECTION <
           ================================= */
        if (token->type == TOKEN_REDIRECT_IN)
        {
            i++;

            if (i >= token_count ||
                tokens[i].type == TOKEN_EOF ||
                tokens[i].type == TOKEN_PIPE)
            {
                printf("Error: filename expected after <\n");

                pipeline_free(pipeline);
                return 0;
            }

            current->input =
                copy_string(tokens[i].value);

            if (current->input == NULL)
            {
                pipeline_free(pipeline);
                return 0;
            }

            i++;

            continue;
        }


        /* =================================
           OUTPUT REDIRECTION >
           ================================= */
        if (token->type == TOKEN_REDIRECT_OUT)
        {
            i++;

            if (i >= token_count ||
                tokens[i].type == TOKEN_EOF ||
                tokens[i].type == TOKEN_PIPE)
            {
                printf("Error: filename expected after >\n");

                pipeline_free(pipeline);
                return 0;
            }

            current->output =
                copy_string(tokens[i].value);

            current->append = 0;

            if (current->output == NULL)
            {
                pipeline_free(pipeline);
                return 0;
            }

            i++;

            continue;
        }


        /* =================================
           APPEND REDIRECTION >>
           ================================= */
        if (token->type == TOKEN_REDIRECT_APPEND)
        {
            i++;

            if (i >= token_count ||
                tokens[i].type == TOKEN_EOF ||
                tokens[i].type == TOKEN_PIPE)
            {
                printf("Error: filename expected after >>\n");

                pipeline_free(pipeline);
                return 0;
            }

            current->output =
                copy_string(tokens[i].value);

            current->append = 1;

            if (current->output == NULL)
            {
                pipeline_free(pipeline);
                return 0;
            }

            i++;

            continue;
        }


        /* =================================
           BACKGROUND &
           ================================= */
        if (token->type == TOKEN_OPERATOR &&
            strcmp(token->value, "&") == 0)
        {
            current->background = 1;

            i++;

            continue;
        }


        /* =================================
           NORMAL ARGUMENT
           ================================= */
        if (token->type == TOKEN_WORD ||
            token->type == TOKEN_NUMBER ||
            token->type == TOKEN_STRING)
        {
            if (current->argc >= MAX_ARGS - 1)
            {
                printf("Error: too many arguments\n");

                pipeline_free(pipeline);
                return 0;
            }

            current->argv[current->argc] =
                copy_string(token->value);

            if (current->argv[current->argc] == NULL)
            {
                pipeline_free(pipeline);
                return 0;
            }

            current->argc++;

            i++;

            continue;
        }


        /* =================================
           UNKNOWN TOKEN
           ================================= */
        i++;
    }


    /* NULL terminate argv */
    for (int c = 0;
         c < pipeline->command_count;
         c++)
    {
        pipeline->commands[c].argv[
            pipeline->commands[c].argc
        ] = NULL;
    }


    /* Remove empty final command */
    if (pipeline->command_count > 0)
    {
        Command *last =
            &pipeline->commands[
                pipeline->command_count - 1
            ];

        if (last->argc == 0 &&
            last->input == NULL &&
            last->output == NULL)
        {
            pipeline->command_count--;

            command_free(last);
        }
    }


    return 1;
}


/* =========================================
   PIPELINE PRINT
   ========================================= */
void pipeline_print(const Pipeline *pipeline)
{
    printf("\n========== PIPELINE ==========\n");


    for (int i = 0;
         i < pipeline->command_count;
         i++)
    {
        const Command *cmd =
            &pipeline->commands[i];


        printf("\nCommand %d\n", i + 1);

        printf("------------------------------\n");

        printf("Arguments\n");


        for (int j = 0;
             j < cmd->argc;
             j++)
        {
            printf("argv[%d] = %s\n",
                   j,
                   cmd->argv[j]);
        }


        printf("Input    : %s\n",
               cmd->input ?
               cmd->input :
               "None");


        printf("Output   : %s\n",
               cmd->output ?
               cmd->output :
               "None");


        printf("Append   : %s\n",
               cmd->append ?
               "Yes" :
               "No");


        printf("Background : %s\n",
               cmd->background ?
               "Yes" :
               "No");


        printf("==============================\n");
    }
}
