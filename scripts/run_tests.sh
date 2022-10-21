# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    run_tests.sh                                       :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2022/10/21 17:39:54 by msousa            #+#    #+#              #
#    Updated: 2022/10/22 00:42:16 by msousa           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

#!/bin/bash

# clear previous attempts if any
rm -f containers_ft containers_stl containers_ft.log containers_stl.log

# compile binaries for ft and stl versions
make && make stl

# run each binary and save output to file
./containers_ft > containers_ft.log
./containers_stl > containers_stl.log

# compare both ft and stl output files
diff -u containers_ft.log containers_stl.log
