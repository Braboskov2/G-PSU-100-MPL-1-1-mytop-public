##
## EPITECH PROJECT, 2026
## G-PSU-100-MPL-1-1-mytop-4
## File description:
## Makefile
##

PARSE_FLDR	=	parsers
SYS_FLDR	=	system

SRC		=	error_handling.c	\
			flags_handler.c		\
			$(PARSE_FLDR)/params_parser.c		\
			$(PARSE_FLDR)/file_parser.c			\
			$(PARSE_FLDR)/proc_parser.c			\
			$(SYS_FLDR)/parse_load.c		\
			$(SYS_FLDR)/parse_tasks.c		\
			$(SYS_FLDR)/parse_times.c		\
			$(SYS_FLDR)/parse_users.c		\
			$(SYS_FLDR)/parse_cpu.c			\
			$(SYS_FLDR)/parse_mem.c			\
			$(SYS_FLDR)/system_parser.c		\

MAIN	=	main.c

LIB		=	./lib/collector.a

OBJ		=	$(SRC:.c=.o)

NAME	=	my_top

TEST_FILES	=	tests/test_sudo.c
TEST_BIN	=	./unit_tests
TEST_FLAGS	=	--coverage -lcriterion

all:		$(NAME)

$(NAME):
	make -f Makefile -C ./lib/garbage_collection/ all clean
	epiclang $(SRC) $(MAIN) -Wall -g3 -I./include/ $(LIB) -lm -lcrypt -o $(NAME)

clean:
	make -f Makefile -C ./lib/garbage_collection/ clean
	rm -f $(OBJ)

fclean:	clean
	make -f Makefile -C ./lib/garbage_collection/ fclean
	rm -f $(NAME)

re:	fclean all

unit_tests:
	gcc $(TEST_FILES) $(SRC) -Iinclude/ $(LIB) $(TEST_FLAGS) -o $(TEST_BIN)

tests_run:	unit_tests
	$(TEST_BIN)

tests_clean: 
	rm -f ./unit_tests*

tests_re: tests_clean tests_run