/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RandomAccessIterator.hpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/26 15:55:05 by msousa            #+#    #+#             */
/*   Updated: 2022/09/27 16:18:17 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __RANDOM_ACCESS_ITERATOR_H__
# define __RANDOM_ACCESS_ITERATOR_H__

# include "iterator.hpp"

namespace ft {

// ************************************************************************** //
//                      RandomAccessIterator template                         //
// ************************************************************************** //

template <typename T>
class RandomAccessIterator : public ft::iterator<ft::random_access_iterator_tag, T> {

	typedef RandomAccessIterator	type;

	/* Inherited from ft::iterator */
	typedef typename RandomAccessIterator::pointer			pointer;
	typedef typename RandomAccessIterator::reference		reference;
	typedef typename RandomAccessIterator::value_type		value_type;
	typedef typename RandomAccessIterator::difference_type	difference_type;

public:

	RandomAccessIterator( pointer p ) : _p(p) { /* no-op */ }

	/* Getters */
	pointer	p( void ) { return _p; }

	/*
	**	Based on https://cplusplus.com/reference/iterator/
	*/

	/* All iterators */
	RandomAccessIterator( type const & src ) { *this = src; }
	~RandomAccessIterator( void ) { /* no-op */ }
	RandomAccessIterator &	operator = ( type const & rhs ) { _p = rhs._p; return *this; }
	RandomAccessIterator & operator ++ ( void ) { ++_p; return *this; }
  	RandomAccessIterator operator ++ ( int ) { type tmp(*this); operator++(); return tmp; }

	/* Input iterators */
	bool operator == ( type const & rhs ) const { return _p == rhs._p; }
	bool operator != ( type const & rhs ) const { return _p != rhs._p; }
	reference operator * ( void ) const { return *_p; }
	pointer operator -> ( void ) const { return _p; }

	/* Output iterators */

	/* Forward iterators */
	RandomAccessIterator( void ) : _p(NULL) { /* no-op */ }

	/* Bidirectional iterators */
	RandomAccessIterator & operator -- ( void ) { --_p; return *this; }
  	RandomAccessIterator operator -- ( int ) { type tmp(*this); operator--(); return tmp; }

private:

	pointer _p;

};

}

#endif /* __RANDOM_ACCESS_ITERATOR_H__ */
