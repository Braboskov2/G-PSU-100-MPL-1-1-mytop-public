##
## EPITECH PROJECT, 2026
## G-PSU-100-MPL-1-1-mytop-4
## File description:
## Makefile
##

CC			=	epiclang

PARSE_FLDR	=	./parsers
SYS_FLDR	=	./system
PCS_FLDR	=	./processes
GRAPH_FLDR	=	./graphical
LIB_FLDR	=	./lib/

INCLUDE		=	-I./include/

SRC			=	error_handling.c					\
				flags_handler.c						\
				$(PARSE_FLDR)/params_parser.c		\
				$(PARSE_FLDR)/file_parser.c			\
				$(PARSE_FLDR)/proc_parser.c			\
				$(SYS_FLDR)/parse_load.c			\
				$(SYS_FLDR)/parse_tasks.c			\
				$(SYS_FLDR)/parse_times.c			\
				$(SYS_FLDR)/parse_users.c			\
				$(SYS_FLDR)/parse_cpu.c				\
				$(SYS_FLDR)/parse_mem.c				\
				$(SYS_FLDR)/system_parser.c			\
				$(PCS_FLDR)/parse_status.c			\
				$(PCS_FLDR)/process_parser.c		\
				$(PCS_FLDR)/parse_stats.c			\
				$(GRAPH_FLDR)/init_elements.c 		\
				$(GRAPH_FLDR)/ncurses_on_off.c		\
				$(GRAPH_FLDR)/update_terminal.c		\
				$(GRAPH_FLDR)/init_specs.c			\
				$(GRAPH_FLDR)/print_sysinfo.c

MAIN		=	main.c

LIBA		=	$(LIB_FLDR)collector.a

LIB			=	-lm -lcrypt -lncursesw

CFLAGS		=	-Wall -g3 $(INCLUDE) -o $(NAME)

OBJ			=	$(SRC:.c=.o)

NAME		=	./my_top

MAKEFC		=	make -f Makefile -C

RMF			=	rm -f

all:		$(NAME)

$(NAME):	liba $(OBJ)
	$(CC) $(SRC) $(MAIN) $(LIBA) $(LIB) $(CFLAGS)

liba:
	$(MAKEFC) $(LIB_FLDR)garbage_collection/ re

%o:			%.c
	$(CC) $(LIB) -o $< -c $@

clean:
	$(MAKEFC) $(LIB_FLDR)garbage_collection/ clean
	$(RMF) $(OBJ)

fclean:		clean
	$(MAKEFC) $(LIB_FLDR)garbage_collection/ fclean
	$(RMF) $(NAME)

re:			fclean all