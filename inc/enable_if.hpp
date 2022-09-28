/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enable_if.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/28 14:55:48 by msousa            #+#    #+#             */
/*   Updated: 2022/09/28 15:00:51 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __ENABLE_IF_H__
# define __ENABLE_IF_H__

namespace ft {

// ************************************************************************** //
//                            enable_if template                              //
// ************************************************************************** //

/*
**	https://en.cppreference.com/w/cpp/types/enable_if
*/

template<bool B, typename T = void>
struct enable_if {};

template<typename T>
struct enable_if<true, T> { typedef T type; };

}

#endif /* __ENABLE_IF_H__ */
