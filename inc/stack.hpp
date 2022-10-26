/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/22 00:49:12 by msousa            #+#    #+#             */
/*   Updated: 2022/10/26 18:22:57 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __STACK_H__
# define __STACK_H__

# include "vector.hpp"

namespace ft {

// ************************************************************************** //
//                               stack template                            	  //
// ************************************************************************** //

template< typename T, typename Container = ft::vector<T> >
class stack {

public:
	typedef Container							container_type;
	typedef typename Container::value_type		value_type;
	typedef typename Container::size_type		size_type;
	typedef typename Container::reference		reference;
	typedef typename Container::const_reference	const_reference;

	explicit stack( const container_type & cont = container_type() ) : c(cont) { /* no-op */ }
	stack( const stack & other ) : c(other.c) { /* no-op */ }
	~stack( void ) { /* no-op */ }
	stack &	operator = ( const stack & other ) { c = other.c; return *this; }

	// Element access
	reference 		top( void ) { return c.back(); }
	const_reference	top( void ) const { return c.back(); }

	// Capacity
	bool		empty( void ) const { return c.size() == 0; }
	size_type	size( void ) const { return c.size(); }

	// Modifiers
	void	push( const_reference value ) { c.push_back(value); }
	void	pop( void ) { c.pop_back(); }

	// Operators (non-member)
	template <typename U>
	friend bool	operator == ( const stack<U> & lhs, const stack<U> & rhs );
	template <typename U>
	friend bool	operator != ( const stack<U> & lhs, const stack<U> & rhs );
	template <typename U>
	friend bool	operator < ( const stack<U> & lhs, const stack<U> & rhs );
	template <typename U>
	friend bool	operator <= ( const stack<U> & lhs, const stack<U> & rhs );
	template <typename U>
	friend bool	operator > ( const stack<U> & lhs, const stack<U> & rhs );
	template <typename U>
	friend bool	operator >= ( const stack<U> & lhs, const stack<U> & rhs );
	// https://en.cppreference.com/w/cpp/language/friend
protected:
	container_type	c;

};

template <typename T>
bool	operator == ( const stack<T> & lhs, const stack<T> & rhs ) { return lhs.c == rhs.c; }

template <typename T>
bool	operator != ( const stack<T> & lhs, const stack<T> & rhs ) { return lhs.c != rhs.c; }

template <typename T>
bool	operator < ( const stack<T> & lhs, const stack<T> & rhs ) { return lhs.c < rhs.c; }

template <typename T>
bool	operator <= ( const stack<T> & lhs, const stack<T> & rhs ) { return lhs.c <= rhs.c; }

template <typename T>
bool	operator > ( const stack<T> & lhs, const stack<T> & rhs ) { return lhs.c > rhs.c; }

template <typename T>
bool	operator >= ( const stack<T> & lhs, const stack<T> & rhs ) { return lhs.c >= rhs.c; }

}

#endif /* __STACK_H__ */
