/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   iterator.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/25 21:37:51 by msousa            #+#    #+#             */
/*   Updated: 2022/09/26 17:04:34 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __ITERATOR_H__
# define __ITERATOR_H__

# include <cstddef> // ptrdiff_t

namespace ft {

// ************************************************************************** //
//                               iterator template                            //
// ************************************************************************** //

template <typename Category,
		  typename T,
		  typename Distance = ptrdiff_t,
		  typename Pointer = T*,
		  typename Reference = T& >
struct iterator {
	typedef Pointer   pointer;
	typedef Reference reference;
	typedef T         value_type;
	typedef Distance  difference_type;
	typedef Category  iterator_category;
};

struct bidirectional_iterator_tag { /* no-op */ };
struct random_access_iterator_tag { /* no-op */ };

}

#endif /* __ITERATOR_H__ */
