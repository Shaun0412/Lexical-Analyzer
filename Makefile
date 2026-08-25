SRC:= $(wildcard *.c)
SRC := $(filter-out source.c,$(SRC))
OBJ:=$(patsubst %.c,%.o,$(SRC))
lexer.out:$(OBJ)
	gcc -o $@ $(OBJ) -Wall

clear:
	rm *.o *.out