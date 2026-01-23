##
## EPITECH PROJECT, 2026
## G-PSU-100-MPL-1-1-mytop-4
## File description:
## Makefile
##

CC			=	epiclang

CFLAGS		=	-Wall -g3 $(INCLUDE) -o $(NAME)

PARSE_FLDR	=	./parsers
SYS_FLDR	=	./system
PCS_FLDR	=	./processes
LIB_FLDR	=	./lib/

ifdef BONUS

MAIN		=	./Bonus/main.c
GRAPH_FLDR	=	./Bonus/graphical
CFLAGS		+=	-DBONUS

else

MAIN		=	./main.c
GRAPH_FLDR	=	./graphical

endif

INCLUDE		=	-I./include/

SRC			+=	error_handling.c					\
				flags_handler.c						\
				$(PARSE_FLDR)/params_parser.c		\
				$(PARSE_FLDR)/file_parser.c			\
				$(PARSE_FLDR)/proc_parser.c			\
				$(SYS_FLDR)/parse_load.c			\
				$(SYS_FLDR)/parse_tasks.c			\
				$(SYS_FLDR)/parse_times.c			\
				$(SYS_FLDR)/parse_cpu.c				\
				$(SYS_FLDR)/parse_mem.c				\
				$(SYS_FLDR)/system_parser.c			\
				$(PCS_FLDR)/parse_usages.c			\
				$(PCS_FLDR)/parse_status.c			\
				$(PCS_FLDR)/process_parser.c		\
				$(PCS_FLDR)/parse_stats.c			\
				$(PCS_FLDR)/parse_username.c		\
				$(PCS_FLDR)/send_signals.c			\
				$(GRAPH_FLDR)/ncurses_on_off.c		\
				$(GRAPH_FLDR)/update_terminal.c		\
				$(GRAPH_FLDR)/init_specs.c			\
				$(GRAPH_FLDR)/print_sysinfo.c		\
				$(GRAPH_FLDR)/print_processes.c		\
				$(GRAPH_FLDR)/print_cmd_line.c		\

ifdef BONUS

SRC			+=	$(GRAPH_FLDR)/init_elements.c

endif

LIBA		=	$(LIB_FLDR)collector.a

LIB			=	-lm -lncursesw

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

bonus:
	make BONUS=1

re_bonus:
	make re BONUS=1

clean_bonus:
	make clean BONUS=1

fclean_bonus:
	make fclean BONUS=1

re:			fclean all