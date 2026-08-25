/*Name:Shaun Varghese*/
#include <stdio.h>
#include "lexer.h"

int main(int argc, char *argv[]) 
{
    //condition checking if enough arguments are passed or not
    if (argc <= 1)
    {
        printf("ERROR : COMMAND LINE ARGUMENT NEEDS TO BE PASSED AS ./a.out <filename>\n");
        return 1;
    }
    FILE * fptr;
    fptr = validate_source_file(argv[1]);
    if(fptr == NULL)
    {
        printf("ERROR: FILE OPENING\n");
        return 0;
    }


    lexer(fptr);
   

    return 0;
}
