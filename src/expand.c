#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "expand.h"


/* =========================================
   EXPAND ONE STRING
   ========================================= */
static char *expand_string(const char *input)
{
    if (input == NULL)
        return NULL;


    char result[4096];

    int r = 0;

    int i = 0;


    while (input[i] != '\0' &&
           r < (int)sizeof(result) - 1)
    {
        /* ---------------------------------
           Environment variable
           --------------------------------- */
        if (input[i] == '$')
        {
            i++;


            char variable[256];

            int v = 0;


            /* ${HOME} format */
            if (input[i] == '{')
            {
                i++;


                while (input[i] != '\0' &&
                       input[i] != '}' &&
                       v < 255)
                {
                    variable[v++] =
                        input[i++];

                }


                if (input[i] == '}')
                    i++;
            }


            /* $HOME format */
            else
            {
                while (
                    input[i] != '\0' &&
                    (
                        (input[i] >= 'A' &&
                         input[i] <= 'Z') ||

                        (input[i] >= 'a' &&
                         input[i] <= 'z') ||

                        (input[i] >= '0' &&
                         input[i] <= '9') ||

                        input[i] == '_'
                    ) &&
                    v < 255)
                {
                    variable[v++] =
                        input[i++];

                }
            }


            variable[v] = '\0';


            /* Just '$' */
            if (v == 0)
            {
                result[r++] = '$';

                continue;
            }


            char *value =
                getenv(variable);


            if (value != NULL)
            {
                int j = 0;

                while (value[j] != '\0' &&
                       r < (int)sizeof(result) - 1)
                {
                    result[r++] =
                        value[j++];
                }
            }


            continue;
        }


        /* ---------------------------------
           Normal character
           --------------------------------- */
        result[r++] =
            input[i++];
    }


    result[r] = '\0';


    char *output =
        malloc(strlen(result) + 1);


    if (output != NULL)
        strcpy(output, result);


    return output;
}


/* =========================================
   EXPAND PIPELINE VARIABLES
   ========================================= */
void expand_variables(Pipeline *pipeline)
{
    if (pipeline == NULL)
        return;


    for (int i = 0;
         i < pipeline->command_count;
         i++)
    {
        Command *cmd =
            &pipeline->commands[i];


        /* Arguments */
        for (int j = 0;
             j < cmd->argc;
             j++)
        {
            char *expanded =
                expand_string(cmd->argv[j]);


            if (expanded != NULL)
            {
                free(cmd->argv[j]);

                cmd->argv[j] =
                    expanded;
            }
        }


        /* Input */
        if (cmd->input != NULL)
        {
            char *expanded =
                expand_string(cmd->input);


            if (expanded != NULL)
            {
                free(cmd->input);

                cmd->input =
                    expanded;
            }
        }


        /* Output */
        if (cmd->output != NULL)
        {
            char *expanded =
                expand_string(cmd->output);


            if (expanded != NULL)
            {
                free(cmd->output);

                cmd->output =
                    expanded;
            }
        }
    }
}
