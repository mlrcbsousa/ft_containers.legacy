/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BidirectionalIterator.hpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/26 15:55:05 by msousa            #+#    #+#             */
/*   Updated: 2022/09/27 16:17:03 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __BIDIRECTIONAL_ITERATOR_H__
# define __BIDIRECTIONAL_ITERATOR_H__

# include "iterator.hpp"

namespace ft {

// ************************************************************************** //
//                      BidirectionalIterator template                        //
// ************************************************************************** //

template <typename T>
class BidirectionalIterator : public ft::iterator<ft::bidirectional_iterator_tag, T> {

	typedef BidirectionalIterator	type;

	/* Inherited from ft::iterator */
	typedef typename BidirectionalIterator::pointer			pointer;
	typedef typename BidirectionalIterator::reference		reference;
	typedef typename BidirectionalIterator::value_type		value_type;
	typedef typename BidirectionalIterator::difference_type	difference_type;

public:

	BidirectionalIterator( pointer p ) : _p(p) { /* no-op */ }

	/* Getters */
	pointer	p( void ) { return _p; }

	/*
	**	Based on https://cplusplus.com/reference/iterator/
	*/

	/* All iterators */
	BidirectionalIterator( type const & src ) { *this = src; }
	~BidirectionalIterator( void ) { /* no-op */ }
	BidirectionalIterator &	operator = ( type const & rhs ) { _p = rhs._p; return *this; }
	BidirectionalIterator & operator ++ ( void ) { ++_p; return *this; }
  	BidirectionalIterator operator ++ ( int ) { type tmp(*this); operator++(); return tmp; }

	/* Input iterators */
	bool operator == ( type const & rhs ) const { return _p == rhs._p; }
	bool operator != ( type const & rhs ) const { return _p != rhs._p; }
	reference operator * ( void ) const { return *_p; }
	pointer operator -> ( void ) const { return _p; }

	/* Output iterators */

	/* Forward iterators */
	BidirectionalIterator( void ) : _p(NULL) { /* no-op */ }

	/* Bidirectional iterators */
	BidirectionalIterator & operator -- ( void ) { --_p; return *this; }
  	BidirectionalIterator operator -- ( int ) { type tmp(*this); operator--(); return tmp; }

private:

	pointer _p;

};

}

#endif /* __BIDIRECTIONAL_ITERATOR_H__ */
