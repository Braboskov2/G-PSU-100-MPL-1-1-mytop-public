##
## EPITECH PROJECT, 2026
## G-PSU-100-MPL-1-1-mytop-4
## File description:
## Makefile
##

PARSE_FLDR = parsers

SRC		=	error_handling.c	\
			flags_handler.c		\
			$(PARSE_FLDR)/params_parser.c		\
			$(PARSE_FLDR)/file_parser.c			\

MAIN	=	main.c

OBJ		=	$(SRC:.c=.o)

NAME	=	my_top

TEST_FILES	=	tests/test_sudo.c
TEST_BIN	=	./unit_tests
TEST_FLAGS	=	--coverage -lcriterion

all:		$(NAME)

$(NAME):
	epiclang $(SRC) $(MAIN) -Wall -I./include/ -lm -lcrypt -o $(NAME)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all

unit_tests:
	gcc $(TEST_FILES) $(SRC) -Iinclude/ $(LIB) $(TEST_FLAGS) -o $(TEST_BIN)

tests_run:	unit_tests
	$(TEST_BIN)

tests_clean: 
	rm -f ./unit_tests*

tests_re: tests_clean tests_run