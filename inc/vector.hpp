/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/23 18:35:26 by msousa            #+#    #+#             */
/*   Updated: 2022/09/28 13:10:21 by msousa           ###   ########.fr       */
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
	pointer	c;

private:
	/* Member variables */
	size_type		_size;
	size_type		_capacity;
	allocator_type	_allocator;

public:
	/* Constructors */
	explicit vector ( const allocator_type & alloc = allocator_type() )
		: c(NULL), _size(0), _capacity(0), _allocator(alloc) { /* no-op */ } // default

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
	~vector( void ) { _allocator.deallocate(c, _capacity); }

	/* Assignment operator */
	vector &	operator = ( const vector & x ) { return *this; }

	/* Iterators */
	iterator			begin( void ) { return iterator(c); }
	const_iterator		begin( void ) const { return const_iterator(c); }
	iterator			end( void ) { return iterator(c + _size); }
	const_iterator		end( void ) const { return const_iterator(c + _size); }
	// reverse_iterator		rbegin(void) { return reverse_iterator(end()); }
	// const_reverse_iterator	rbegin(void) const { return const_reverse_iterator(end()); }
	// reverse_iterator		rend(void) { return reverse_iterator(begin()); }
	// const_reverse_iterator	rend(void) const { return const_reverse_iterator(begin()); }

	/* Capacity */
	size_type	size( void ) const { return _size; }
	size_type	max_size( void ) const;
	void		resize( size_type n, value_type val = value_type() );
	size_type	capacity( void ) const { return _capacity; }
	bool		empty( void ) const { return !_size; }
	void		reserve( size_type n );

	/* Element access */
	reference			operator [] ( size_type n );
	const_reference		operator [] ( size_type n ) const;
	reference			at( size_type n );
	const_reference		at( size_type n ) const;
	reference			front( void );
	const_reference		front( void ) const;
	reference			back( void );
	const_reference		back( void ) const;
	value_type *		data( void );
	const value_type *	data( void ) const;

	/* Modifiers */
	template <typename InputIterator>
	void		assign( InputIterator first, InputIterator last ); // range
	void		assign( size_type n, const value_type & val ); // fill
	void		push_back( const value_type & val );
	void		pop_back( void );
	iterator	insert( iterator position, const value_type & val ); // single element
    void		insert( iterator position, size_type n, const value_type & val ); // fill
	template <typename InputIterator>
	void 		insert( iterator position, InputIterator first, InputIterator last ); // range
	iterator	erase( iterator position );
	iterator	erase( iterator first, iterator last );
	void		swap( vector & x );
	void		clear( void );

	/* Allocator */
	allocator_type	get_allocator( void ) const { return _allocator; }

private:


};

/* Non-member functions */

// relational operators
template <typename T, typename Alloc>
bool	operator == ( const ft::vector<T, Alloc> & lhs, const ft::vector<T, Alloc> & rhs );
template <typename T, typename Alloc>
bool	operator != ( const ft::vector<T, Alloc> & lhs, const ft::vector<T, Alloc> & rhs );
template <typename T, typename Alloc>
bool	operator < ( const ft::vector<T, Alloc> & lhs, const ft::vector<T, Alloc> & rhs );
template <typename T, typename Alloc>
bool	operator <= ( const ft::vector<T, Alloc> & lhs, const ft::vector<T, Alloc> & rhs );
template <typename T, typename Alloc>
bool	operator > ( const ft::vector<T, Alloc> & lhs, const ft::vector<T, Alloc> & rhs );
template <typename T, typename Alloc>
bool	operator >= ( const ft::vector<T, Alloc> & lhs, const ft::vector<T, Alloc> & rhs );

// swap
template <typename T, typename Alloc>
void	swap( ft::vector<T, Alloc> & lhs, ft::vector<T, Alloc> & rhs );

}

#endif /* __VECTOR_H__ */
