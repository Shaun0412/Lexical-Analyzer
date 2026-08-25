#ifndef LEXER_H
#define LEXER_H

#define MAX_KEYWORDS 20
#define MAX_TOKEN_SIZE 500

#include <stdio.h>

typedef enum {
    KEYWORD,
    OPERATOR,
    CHARACTER_LITERAL,
    STRING_LITERAL,
    NUMBER,
    IDENTIFIER,
    PRE_PROCCESSOR,
    SINGLE_LINE_COMMENT,
    MULTI_LINE_COMMENT
} TokenType;

typedef enum
{
    s_idle,
    s_word,
    s_preproccessor,
    s_character,
    s_string,
    s_single_comment,
    s_multi_comment, 
    s_number
}lexer_state;



typedef struct 
{
    char lexeme[MAX_TOKEN_SIZE];
    TokenType type;
    int line;
} Token;




typedef enum{
    e_success,
    e_failure
}Status;


void lexer(FILE* fp);


FILE* validate_source_file(const char* filename);



//util function of lexer
Status check_if_keyword(char * buf);
Status check_if_word_start(int ch);
Status check_if_identifier(int ch);
Status check_if_number(int ch);
Status check_if_two_char_operator(char* buf);
Status check_if_single_char_operator(int ch);

void print_token(const Token* tok);


#endif
