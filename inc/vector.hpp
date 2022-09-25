/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/23 18:35:26 by msousa            #+#    #+#             */
/*   Updated: 2022/09/25 20:50:25 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __VECTOR_H__
# define __VECTOR_H__

// # include <iostream>
# include <memory>

namespace ft {

// ************************************************************************** //
//                               vector template                           	  //
// ************************************************************************** //

template< typename T, typename Allocator = std::allocator<T> >
class vector {

public:
	/* Member types */
	typedef T											value_type;
	typedef Allocator									allocator_type;
	typedef typename allocator_type::reference			reference;
	typedef typename allocator_type::const_reference	const_reference;
	typedef typename allocator_type::pointer			pointer;
	typedef typename allocator_type::const_pointer		const_pointer;

	// typedef random_access_iterator<value_type>			iterator;
	// typedef random_access_iterator<const value_type>	const_iterator;
	// typedef reverse_iterator<iterator>					reverse_iterator;
	// typedef reverse_iterator<const_iterator>			const_reverse_iterator;
	typedef std::ptrdiff_t								difference_type;
	typedef std::size_t									size_type;

protected:
	T*	c;

private:
	/* Member variables */
	size_type		_size;
	size_type		_capacity;
	allocator_type	_allocator;

public:
	/* Constructors */
	explicit vector (const allocator_type& alloc = allocator_type()) {

	} // default

	explicit vector (size_type n,
					 const value_type& val = value_type(),
					 const allocator_type& alloc = allocator_type()) {

	} // fill

	template <class InputIterator>
	vector (InputIterator first,
			InputIterator last,
			const allocator_type& alloc = allocator_type()) {

	} // range

	vector (const vector& x) {

	} // copy

	/* Destructor */
	~vector() {}

	/* Assignment operator */
	vector& operator= (const vector& x) { return *this; }


	/* Member functions */


private:


protected:


};

}

#endif /* __VECTOR_H__ */
