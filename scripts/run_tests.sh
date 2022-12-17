# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    run_tests.sh                                       :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/10/21 17:39:54 by msousa            #+#    #+#              #
#    Updated: 2022/12/17 02:25:32 by msousa           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#!/bin/bash

# compile binaries for ft and stl versions
make && make stl

# run each binary and save output to file
./containers_ft 3 > containers_ft.log
./containers_stl 3 > containers_stl.log

# compare both ft and stl output files
diff -u containers_ft.log containers_stl.log
