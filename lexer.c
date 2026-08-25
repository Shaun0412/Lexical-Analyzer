
#include <stdio.h>
#include <string.h>
#include "lexer.h"

char *keywords[] =
{
    "int","char","float","double","void",
    "if","else","switch","case","default",
    "for","while","do","break","continue",
    "return",
    "struct","typedef","enum","union",
    "const","static","extern", "signed","unsigned",
    "short","long",
    "sizeof",
    NULL
};

char *two_char_operators[] =
{
    "++", "--",
    "==", "!=",
    "<=", ">=",
    "&&", "||",
    "+=", "-=",
    "*=", "/=",
    "%=",
    NULL
};
char single_char_operators[] =
{
    '+', '-', '*', '/', '%',
    '=',
    '<', '>',
    '!',
    '&', '|',
    '(' , ')',
    '{', '}',
    '[', ']',
    ';', ',',
    '\0'
};


void lexer(FILE* fp)
{
    Token tok;
    int line = 1;

    lexer_state state = s_idle;
    int ch,i=0;

    char buf[MAX_TOKEN_SIZE];
    int decimal_count = 0;
    while((ch = fgetc(fp)) != EOF)
    {
        if(state == s_idle)
        {
            i = 0; 
            if((check_if_word_start(ch))==e_success)
            {
                buf[i++]=ch;
                state = s_word;
                continue;
            }
            else if((check_if_number(ch)) == e_success)
            {
                decimal_count = 0;
                buf[i++] = ch;
                state = s_number;
                continue;
            }
            //string
            else if(ch == '"')
            {
                buf[i++] =ch;
                state = s_string;
                continue;

            }
            //character
            else if(ch == '\'')
            {
                buf[i++] =ch;
                state = s_character;
                continue;

            }
            //checks if it is comment
            else if(ch == '/')
            {
                buf[i++] = ch;
                int next = fgetc(fp);
                if(next == '/')
                {
                    buf[i++] = next;
                    state = s_single_comment;
                    continue;
                }
                else if(next == '*')
                {
                    buf[i++] = next;
                    state = s_multi_comment;
                    continue;
                }
                else
                {
                    //slash is divide operator in this case
                    strcpy(tok.lexeme,"/");
                    tok.line = line;
                    tok.type = OPERATOR;
                    print_token(&tok);
                    
                    ungetc(next,fp);
                }
            }
            else if(ch == '#')
            {
                buf[i++] =ch;
                state = s_preproccessor;
                continue;
                
            }
            else if((check_if_single_char_operator(ch)) == e_success)
            {
                buf[i++] = ch;
                int next = fgetc(fp);
                if(check_if_single_char_operator(next) == e_success)
                {
                    buf[i++] = next;
                    buf[i] = '\0';
                    if(check_if_two_char_operator(buf) == e_success)
                    {
                        //save it as an operator
                        strcpy(tok.lexeme,buf);
                        tok.line = line;
                        tok.type = OPERATOR;
                        print_token(&tok);
                    }
                    else
                    {
                        buf[--i] = '\0';
                        ungetc(next,fp);
                        strcpy(tok.lexeme,buf);
                        tok.line = line;
                        tok.type = OPERATOR;
                        print_token(&tok);
                    }


                }
                else
                {
                    //ch alone is operator
                    buf[i] = '\0';
                    strcpy(tok.lexeme,buf);
                    tok.line = line;
                    tok.type = OPERATOR;
                    print_token(&tok);
                    if(next != EOF)
                        ungetc(next,fp);
                }

            }
            
        }    
        switch(state)
        {
            case s_idle : break;
            case s_word :
            {
                if((check_if_identifier(ch)) == e_failure)
                {
                    buf[i] = '\0';
                    state = s_idle;
                    ungetc(ch,fp);
                    if((check_if_keyword(buf)) == e_success)
                    {
                        //it is keyword
                        tok.type = KEYWORD;
                    }
                    else
                    {
                        //it is identifier
                        tok.type = IDENTIFIER;
                    }
                    strcpy(tok.lexeme,buf);
                    tok.line = line;
                    print_token(&tok);
                }
                else
                {
                    buf[i++] = ch;
                }
                break;
            }
            case s_number :
            {
                if(ch == '.')
                {
                    buf[i++] = ch;
                    decimal_count++;
                    
                }
                else if((check_if_number(ch)) == e_failure)
                {
                    buf[i] = '\0';
                    ungetc(ch,fp);
                    if(decimal_count)
                    {
                        //it is float
                        tok.type = NUMBER;
                    }
                    else
                    {
                        //it is int
                        tok.type = NUMBER;
                    }
                    strcpy(tok.lexeme,buf);
                    tok.line = line;
                    print_token(&tok);
                    state = s_idle;

                }
                else
                {
                    buf[i++] = ch;
                }
                break;
            }
            case s_character:
            {
                if(ch == '\'')
                {
                    buf[i++] = ch;
                    buf[i] = '\0';
                    strcpy(tok.lexeme,buf);
                    tok.line = line;
                    tok.type = CHARACTER_LITERAL;
                    print_token(&tok);
                    state = s_idle;

                    
                }
                else
                    buf[i++] = ch;
                break;
            }
            case s_string:
            {
                if(ch == '"')
                {
                    buf[i++] = ch;
                    buf[i] = '\0';
                    strcpy(tok.lexeme,buf);
                    tok.line = line;
                    tok.type = STRING_LITERAL;
                    print_token(&tok);
                    state = s_idle;

                    
                }
                else
                    buf[i++] = ch;
                break;
            }
    
            case s_preproccessor:
            {
                if(ch == '\n')
                {
                    buf[i] ='\0';
                    strcpy(tok.lexeme,buf);
                    tok.line = line;
                    tok.type =PRE_PROCCESSOR;
                    print_token(&tok);
                    state = s_idle;
                    //save it as preproccessor
                }
                else
                {
                    buf[i++] = ch;
                }
                break;
            }
            case s_multi_comment:
            {
                if(ch == '*')
                {
                    buf[i++] = ch;
                    int next = fgetc(fp);
                    if(next == '/')
                    {
                        buf[i++] = next;
                        buf[i] = '\0';
                        strcpy(tok.lexeme,buf);
                        tok.line = line;
                        tok.type = MULTI_LINE_COMMENT;
                        state = s_idle;
                        print_token(&tok);
                        //save it as multiline comment
                    }
                    else
                    {
                        buf[i++] = next;
                        
                    }
                }
                else
                {
                    buf[i++] = ch;
                }
                break;
            }
            case s_single_comment:
            {
                if(ch == '\n')
                {
                    buf[i] = '\0';
                    //save it as single line comment
                    strcpy(tok.lexeme,buf);
                    tok.line = line;
                    tok.type =SINGLE_LINE_COMMENT;
                    print_token(&tok);
                    state = s_idle;
                    

                }
                else
                {
                    buf[i++] = ch;
                }
                break;
            }
            
        }
        if(ch == '\n')
            ++line; 
    }


}

Status check_if_single_char_operator(int ch)
{   
    int i = 0;
    while(single_char_operators[i] != '\0')
    {
        if(ch == single_char_operators[i])
        {
            return e_success;
        }
        ++i;
    }
    return e_failure;
}

Status check_if_two_char_operator(char* buf)
{
    int i = 0;
    while(two_char_operators[i] !=NULL)
    {
        if(strcmp(two_char_operators[i],buf) == 0)
        {
            return e_success;
        }
        ++i;
    }
    return e_failure;
}


Status check_if_number(int ch)
{
    if(ch>= '0' && ch <= '9')
    {
        return e_success;
    }
    return e_failure;
}

Status check_if_identifier(int ch)
{
    if((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_')
    {
        return e_success;       
    }
    return e_failure;
}


Status check_if_word_start(int ch)
{
    if((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || ch == '_')
    {
        return e_success;
    }
    return e_failure;
    
}

Status check_if_keyword(char * buf)
{
    int i=0;
    while(keywords[i]!=NULL)
    {
        if(strcmp(keywords[i],buf)==0)
        {
            return e_success;
        }
        ++i;
    }
    return e_failure;
}

