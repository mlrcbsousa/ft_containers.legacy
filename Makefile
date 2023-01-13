# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/09/22 17:40:13 by msousa            #+#    #+#              #
#    Updated: 2023/01/11 01:00:39 by msousa           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CFLAGS	:= -Wall -Wextra -Werror -std=c++98 -fsanitize=address -g
CC			:= clang++
RM			= rm -rf
SRC			:= main.cpp vector.cpp stack.cpp # intra_main.cpp map.cpp
VPATH		= src/
OBJ_DIR	:= obj/
OBJ			:= ${SRC:%.cpp=${OBJ_DIR}%.o}
INC			:= -Iinc

NAME		= containers_ft


##---  Defaults  ---##
all:					${NAME}

${OBJ_DIR}: ; mkdir -p $@

${NAME}:			${OBJ}
							${CC} ${CFLAGS} ${OBJ} -o $@

${OBJ_DIR}%.o:%.cpp	${OBJ_DIR}
							${CC} ${CFLAGS} ${INC} -c $< -o $@

clean:
							${RM} ${OBJ_DIR}

fclean:				clean
							${RM} ${NAME}

re: 					fclean all


##---  Compare  ---##
stl:					CFLAGS += -DSTL
stl:					clean ${OBJ_DIR} ${OBJ}
							${CC} ${CFLAGS} ${OBJ} -o containers_stl

diff:					diff_re
							./scripts/run_tests.sh

diff_re:
							./scripts/clear_tests.sh

run_ft: 			all
							./${NAME}

run_stl: 			stl
							./containers_stl


##---  Testing  ---##
test: 				# compiles and runs unit tests
							${MAKE} -C test

test_vector:
							${MAKE} vector -C test

test_map:
							${MAKE} map -C test

test_stack:
							${MAKE} stack -C test

leaks:				${NAME}
							-leaks -atExit -- ./${NAME} | grep LEAK:


.PHONY : 			all clean fclean re stl diff test test_vector test_map test_stack \
							test_set leaks
