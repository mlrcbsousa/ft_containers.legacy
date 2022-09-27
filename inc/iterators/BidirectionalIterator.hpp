/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BidirectionalIterator.hpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/26 15:55:05 by msousa            #+#    #+#             */
/*   Updated: 2022/09/27 11:27:53 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __BIDIRECTIONAL_ITERATOR_H__
# define __BIDIRECTIONAL_ITERATOR_H__

# include "iterator.hpp"

namespace ft {

// ************************************************************************** //
//                      BidirectionalIterator template                        //
// ************************************************************************** //

//   int& operator*() {return *p;}

// };

template <typename T>
class BidirectionalIterator : public ft::iterator<ft::bidirectional_iterator_tag, T> {

	typedef typename BidirectionalIterator::pointer			pointer;
	typedef typename BidirectionalIterator::reference		reference;
	typedef typename BidirectionalIterator::value_type		value_type;
	typedef typename BidirectionalIterator::difference_type	difference_type;

public:

	BidirectionalIterator( void ) : _p(NULL) { /* no-op */ }
	BidirectionalIterator( pointer p ) : _p(p) { /* no-op */ }
	BidirectionalIterator( BidirectionalIterator const & src ) { *this = src; }
	~BidirectionalIterator( void ) { /* no-op */ }
	BidirectionalIterator &	operator = ( BidirectionalIterator const & rhs ) { _p = rhs._p; return *this; }

	/* Getters */
	pointer	p( void ) { return _p; }

	/* All iterators */
	BidirectionalIterator & operator ++ ( void ) { ++_p; return *this; }
  	BidirectionalIterator operator ++ ( int ) { BidirectionalIterator tmp(*this); operator++(); return tmp; }

	/* Input iterators */
	bool operator == ( BidirectionalIterator const & rhs ) const { return _p == rhs._p; }
	bool operator != ( BidirectionalIterator const & rhs ) const { return _p != rhs._p; }
	reference operator * ( void ) const { return *_p; }
	pointer operator -> ( void ) const { return _p; }

private:

	pointer _p;

};

}

#endif /* __BIDIRECTIONAL_ITERATOR_H__ */
