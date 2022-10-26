# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/09/22 17:40:13 by msousa            #+#    #+#              #
#    Updated: 2022/10/25 21:35:15 by msousa           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CFLAGS	:= -Wall -Wextra -Werror -std=c++98 -fsanitize=address -g
CC			:= c++
RM			= rm -rf
SRC			:= main.cpp stack.cpp #vector.cpp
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

diff:
							./scripts/run_tests.sh

run_ft: all
	./${NAME}
run_stl: stl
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

# test_set:
# 							${MAKE} set -C test

leaks:				${NAME}
							-leaks -atExit -- ./${NAME} | grep LEAK:


##---  Docker  ---##
vm: 					# runs the app in a container
							docker run -it --rm --name ft_containers ft_containers

vm_build: 		# build the app in a container
							docker build --no-cache -t ft_containers .

vm_re: 				vm_build vm # re-builds and runs the app container

vm_clean: 		# stops docker and deletes images, and processes
							docker stop $${docker ps -qa}; \
							docker rm $${docker ps -qa}; \
							docker rmi -f $${docker images -qa}; \
							docker system prune --force


.PHONY : 			all clean fclean re stl diff test test_vector test_map test_stack \
							test_set leaks vm vm_build vm_re vm_clean
