#include "lexer.h"
#include "string.h"

FILE* validate_source_file(const char* filename)
{
    if(filename == NULL)
        return NULL;
    FILE* fp;
    char *ext = NULL;
    ext = strrchr(filename,'.');

    
    if(ext == NULL || ((strcmp(ext,".c")) != 0))
    {
        printf("ERROR : enter a valid .c filename\n");
        return NULL;
    }
    fp = fopen(filename,"r");
    if(fp == NULL)
    {
        perror("fopen");
        return NULL;
    }

    return fp;

}


void print_token(const Token* tok)
{
    switch(tok->type)
    {
        case OPERATOR:
        {

            printf("Line Number: %-3d %-15s : %s\n",tok->line,"Operator",tok->lexeme);
            break;
        }
        case KEYWORD:
        {
            printf("Line Number: %-3d %-15s : %s\n",tok->line,"Keyword",tok->lexeme);
            break;
        }
        case STRING_LITERAL:
        {
            printf("Line Number: %-3d %-15s : %s\n",tok->line,"String Literal",tok->lexeme);
            break;
        }
        case CHARACTER_LITERAL:
        {
            printf("Line Number: %-3d %-15s : %s\n",tok->line,"Character Literal",tok->lexeme);
            break;
        }
        case IDENTIFIER:
        {
            printf("Line Number: %-3d %-15s : %s\n",tok->line,"Identifier",tok->lexeme);
            break;
        }
        case NUMBER:
        {
            printf("Line Number: %-3d %-15s : %s\n",tok->line,"Number",tok->lexeme);
            break;
        }
        
        case PRE_PROCCESSOR:
        {
            printf("Line Number: %-3d %-15s : %s\n",tok->line,"Pre-Proccessor",tok->lexeme);
            break;
        }
        case SINGLE_LINE_COMMENT:
        {
            printf("Line Number: %-3d %-15s : %s\n",tok->line,"Single Line Comment",tok->lexeme);
            break;
        }
        case MULTI_LINE_COMMENT:
        {
            printf("Line Number: %-3d %-15s : %s\n",tok->line,"Multi Line Comment",tok->lexeme);
            break;
        }
    }
}


