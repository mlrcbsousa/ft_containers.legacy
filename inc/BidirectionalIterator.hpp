/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BidirectionalIterator.hpp                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/26 15:55:05 by msousa            #+#    #+#             */
/*   Updated: 2022/09/27 10:36:16 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __BIDIRECTIONAL_ITERATOR_H__
# define __BIDIRECTIONAL_ITERATOR_H__

# include "iterator.hpp"

namespace ft {

// ************************************************************************** //
//                      BidirectionalIterator template                        //
// ************************************************************************** //

// class MyIterator : public std::iterator<std::input_iterator_tag, int> {

//   int* p;

// public:

// 	// typedef Pointer   pointer;
// 	// typedef Reference reference;
// 	// typedef T         value_type;
// 	// typedef Distance  difference_type;
// 	// typedef Category  iterator_category;

//   MyIterator(int* x) :p(x) {}
//   MyIterator(const MyIterator& mit) : p(mit.p) {}
//   MyIterator& operator++() {++p;return *this;}
//   MyIterator operator++(int) {MyIterator tmp(*this); operator++(); return tmp;}
//   bool operator==(const MyIterator& rhs) const {return p==rhs.p;}
//   bool operator!=(const MyIterator& rhs) const {return p!=rhs.p;}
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

	/* Input iterator */
	bool operator == (const BidirectionalIterator & rhs) const { return _p == rhs._p; }
	bool operator != (const BidirectionalIterator & rhs) const { return _p != rhs._p; }


private:

	pointer _p;

};

}

#endif /* __BIDIRECTIONAL_ITERATOR_H__ */
