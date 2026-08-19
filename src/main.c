#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "token.h"
#include "parser.h"
#include "expand.h"


/* =========================================
   TOKEN PRINT
   ========================================= */
void token_print(Token tokens[], int count)
{
    printf("\n------------ TOKENS ------------\n");

    for (int i = 0; i < count; i++)
    {
        printf("%d : %-10s %s\n",
               i,
               token_type_name(tokens[i].type),
               tokens[i].value);

        if (tokens[i].type == TOKEN_EOF)
            break;
    }

    printf("--------------------------------\n");
}


/* =========================================
   MAIN
   ========================================= */
int main()
{
    char *line = NULL;

    size_t line_size = 0;

    Token tokens[MAX_TOKENS];

    Pipeline pipeline;


    /* =====================================
       WELCOME BANNER
       ===================================== */
    printf("====================================\n");
    printf("          Shellforge\n");
    printf("   A Unix Style Shell written in C\n");
    printf("====================================\n");


    /* =====================================
       MAIN LOOP
       ===================================== */
    while (1)
    {
        printf("shellforge$ ");

        fflush(stdout);


        /* Read complete line */
        ssize_t length =
            getline(&line, &line_size, stdin);


        /* EOF / Ctrl+D */
        if (length == -1)
        {
            printf("\nGoodbye!\n");

            break;
        }


        /* Remove newline */
        if (length > 0 &&
            line[length - 1] == '\n')
        {
            line[length - 1] = '\0';
        }


        /* Empty line */
        if (strlen(line) == 0)
            continue;


        /* =================================
           EXIT
           ================================= */
        if (strcmp(line, "exit") == 0)
        {
            printf("Exiting...\n");

            break;
        }


        /* =================================
           LEXER
           ================================= */
        int token_count =
            tokenize(line, tokens);


        /* =================================
           PRINT TOKENS
           ================================= */
        token_print(tokens, token_count);


        /* =================================
           PARSER
           ================================= */
        if (!parse(tokens,
                   token_count,
                   &pipeline))
        {
            continue;
        }


        /* =================================
           EXPAND VARIABLES
           ================================= */
        expand_variables(&pipeline);


        /* =================================
           PRINT PIPELINE
           ================================= */
        pipeline_print(&pipeline);


        /* =================================
           FREE PIPELINE
           ================================= */
        pipeline_free(&pipeline);
    }


    free(line);

    return 0;
}
