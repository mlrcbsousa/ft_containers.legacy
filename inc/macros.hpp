/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   macros.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/06/07 21:17:52 by gleal             #+#    #+#             */
/*   Updated: 2023/01/11 15:04:10 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MACROS_HPP
# define MACROS_HPP

#include <iostream>
#include <sstream>
#include <string>

# define LOG(x) std::cout << x << std::endl
# define ERROR(x) std::cerr << x << std::endl
# define COUT(x) std::cout << x

# define CASE(x) LOG("➤➤ " << x)
# define SPEC(x) ((x) ? "✔️ " : "❌ ")

# define CALL(object, member_pointer) ((object).*(member_pointer))

#endif
