##
## EPITECH PROJECT, 2025
## Makelib
## File description:
## Makefile for mylib
##

SRC		=	garbage_collector.c

HEADER	=	garbage_collector.h

OBJ		=	$(SRC:.c=.o)

NAME	=	collector.a

all:		$(NAME)

$(NAME):	$(OBJ)
	ar rc $(NAME) $(OBJ)
	cp $(NAME) ../
	cp $(HEADER) ../../include/

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)
	rm -f ../$(NAME)

re:	fclean all
