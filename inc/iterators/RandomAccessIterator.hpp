/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RandomAccessIterator.hpp                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/26 15:55:05 by msousa            #+#    #+#             */
/*   Updated: 2022/09/30 12:44:23 by msousa           ###   ########.fr       */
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

public:

	/* Inherited from ft::iterator */
	typedef typename RandomAccessIterator::pointer			pointer;
	typedef typename RandomAccessIterator::reference		reference;
	typedef typename RandomAccessIterator::value_type		value_type;
	typedef typename RandomAccessIterator::difference_type	difference_type;

	RandomAccessIterator( pointer p ) : _p(p) { /* no-op */ }

	/* Getters */
	pointer	p( void ) { return _p; }

	/*
	**	Based on https://cplusplus.com/reference/iterator/
	*/

	/* All iterators */
	RandomAccessIterator( type const & src ) { *this = src; }
	~RandomAccessIterator( void ) { /* no-op */ }
	type &	operator = ( type const & rhs ) { _p = rhs._p; return *this; }
	type &	operator ++ ( void ) { ++_p; return *this; }
  	type	operator ++ ( int ) { type tmp(*this); operator++(); return tmp; }

	/* Input iterators */
	bool		operator == ( type const & rhs ) const { return _p == rhs._p; }
	bool		operator != ( type const & rhs ) const { return _p != rhs._p; }
	pointer		operator -> ( void ) const { return _p; }

	/* Output iterators */
	reference	operator * ( void ) const { return *_p; }

	/* Forward iterators */
	RandomAccessIterator( void ) : _p(NULL) { /* no-op */ }

	/* Bidirectional iterators */
	type &	operator -- ( void ) { --_p; return *this; }
  	type	operator -- ( int ) { type tmp(*this); operator--(); return tmp; }

	/* Random Access iterators */
	type			operator + ( difference_type n ) const { return type(_p + n); }
	difference_type	operator + ( type const & rhs ) const { return _p + rhs._p; }
	type			operator - ( difference_type n ) const { return type(_p - n); }
	difference_type operator - ( type const & rhs ) const { return _p - rhs._p; }

	bool	operator < ( const type & rhs ) const { return _p < rhs._p; }
	bool	operator > ( const type & rhs ) const { return _p > rhs._p; }
	bool	operator <= ( const type & rhs ) const { return _p <= rhs._p; }
	bool	operator >= ( const type & rhs ) const { return _p >= rhs._p; }

	type &	operator += ( difference_type n ) { _p += n; return *this; }
	type &	operator -= ( difference_type n ) { _p -= n; return *this; }

	reference	operator [] ( difference_type n ) const { return _p[n]; }

private:

	pointer _p;

};

template <typename T>
ft::RandomAccessIterator<T>	operator + ( const typename ft::RandomAccessIterator<T>::difference_type & lhs,
					 					 const ft::RandomAccessIterator<T> & rhs )
{ return rhs + lhs; }

}

#endif /* __RANDOM_ACCESS_ITERATOR_H__ */
