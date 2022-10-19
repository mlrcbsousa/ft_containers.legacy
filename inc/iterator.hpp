/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   iterator.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/25 21:37:51 by msousa            #+#    #+#             */
/*   Updated: 2022/10/19 16:40:37 by msousa           ###   ########.fr       */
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


// ************************************************************************** //
//                         iterator_traits template                           //
// ************************************************************************** //

template <typename Iterator>
struct	iterator_traits {

	typedef typename Iterator::difference_type		difference_type;
	typedef typename Iterator::value_type			value_type;
	typedef typename Iterator::pointer				pointer;
	typedef typename Iterator::reference			reference;
	typedef typename Iterator::iterator_category	iterator_category;

};

template <typename T>
struct	iterator_traits<T*> {

	typedef ptrdiff_t						difference_type;
	typedef T								value_type;
	typedef T*								pointer;
	typedef T&								reference;
	typedef random_access_iterator_tag		iterator_category;

};

template <typename T>
struct	iterator_traits<const T*> {

	typedef ptrdiff_t						difference_type;
	typedef T								value_type;
	typedef const T*						pointer;
	typedef const T&						reference;
	typedef random_access_iterator_tag		iterator_category;

};


// ************************************************************************** //
//                          reverse_iterator template                         //
// ************************************************************************** //

template <class Iterator>
class reverse_iterator {

public:

	reverse_iterator( void );
	reverse_iterator( reverse_iterator const & src );
	~reverse_iterator( void );
	reverse_iterator &	operator = ( reverse_iterator const & rhs );

private:



};

}

#endif /* __ITERATOR_H__ */
