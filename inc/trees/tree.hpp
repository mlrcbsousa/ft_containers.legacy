/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/28 22:35:23 by msousa            #+#    #+#             */
/*   Updated: 2022/10/29 18:28:17 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __TREE_H__
# define __TREE_H__

# include <memory>

namespace ft {

enum color { black, red };

// ************************************************************************** //
//                               Node template	                              //
// ************************************************************************** //

template <typename T>
struct Node {
	typedef	T					value_type;
	typedef	Node<value_type> *	pointer;

	value_type	data;
	pointer		left;
	pointer		right;
	pointer		parent;
	size_t		depth;

	Node( value_type data ): data(data), left(NULL), right(NULL), parent(NULL) { /* no-op */ };
};


// ************************************************************************** //
//                               Tree template	                              //
// ************************************************************************** //

template <
	typename T,
	typename Compare = std::less<T>,
	typename Allocator = std::allocator<T>
>
class Tree {

public:
	/* Member types */
	typedef T													value_type;
	typedef Compare												key_compare;
	typedef Allocator											allocator_type;

public:
	/* Constructors */
	explicit Tree( const key_compare & comp = key_compare(),
				   const allocator_type & alloc = allocator_type() )
		{ /* no-op */ } // empty

	Tree( Tree const & m ) { *this = m; } // copy

	/* Assignment operator */
	Tree &	operator = ( Tree const & m ) {
		if (this != &m) {

		}
		return *this;
	}

	/* Destructor */
	~Tree( void ) { /* no-op */ }

private:



};

}

#endif /* __TREE_H__ */
