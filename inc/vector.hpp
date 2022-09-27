/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/23 18:35:26 by msousa            #+#    #+#             */
/*   Updated: 2022/09/27 18:40:58 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __VECTOR_H__
# define __VECTOR_H__

// # include <iostream>
# include <memory>

# include "iterators/RandomAccessIterator.hpp"
# include "iterator_traits.hpp"

namespace ft {

// ************************************************************************** //
//                               vector template                           	  //
// ************************************************************************** //

template< typename T, typename Allocator = std::allocator<T> >
class vector {

public:
	/* Member types */
	typedef T													value_type;
	typedef Allocator											allocator_type;
	typedef typename allocator_type::reference					reference;
	typedef typename allocator_type::const_reference			const_reference;
	typedef typename allocator_type::pointer					pointer;
	typedef typename allocator_type::const_pointer				const_pointer;
	typedef RandomAccessIterator<value_type>					iterator;
	typedef RandomAccessIterator<const value_type>				const_iterator;
	// typedef reverse_iterator<iterator>						reverse_iterator;
	// typedef reverse_iterator<const_iterator>					const_reverse_iterator;
	typedef typename iterator_traits<iterator>::difference_type	difference_type;
	typedef size_t												size_type;

protected:
	T*	c;

private:
	/* Member variables */
	size_type		_size;
	size_type		_capacity;
	allocator_type	_allocator;

public:
	/* Constructors */
	explicit vector ( const allocator_type & alloc = allocator_type() )
		: _size(0), _capacity(0), _allocator(alloc) { /* no-op */ } // default

	explicit vector ( size_type n,
					  const value_type & val = value_type(),
					  const allocator_type & alloc = allocator_type() ) {

	} // fill

	template <class InputIterator>
	vector ( InputIterator first,
			 InputIterator last,
			 const allocator_type & alloc = allocator_type() ) {

	} // range

	vector ( const vector & x ) {

	} // copy

	/* Destructor */
	~vector( void ) {}

	/* Assignment operator */
	vector &	operator = ( const vector & x ) { return *this; }

	/* Iterators */
	// begin
	// end
	// rbegin
	// rend
	// cbegin
	// cend
	// crbegin
	// crend

	/* Capacity */
	size_type	size( void ) const { return _size; }
	// max_size
	// resize
	size_type	capacity( void ) const { return _capacity; }
	// empty
	// reserve
	// shrink_to_fit

	/* Element access */
	// operator[]
	// at
	// front
	// back
	// data

	/* Modifiers */
	// assign
	// push_back
	// pop_back
	// insert
	// erase
	// swap
	// clear
	// emplace
	// emplace_back

	/* Allocator */
	allocator_type	get_allocator( void ) const { return _allocator; }

private:


};

// relational operators
// swap

}

#endif /* __VECTOR_H__ */
