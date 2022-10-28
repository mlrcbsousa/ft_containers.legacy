/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/28 22:35:23 by msousa            #+#    #+#             */
/*   Updated: 2022/10/28 23:12:54 by msousa           ###   ########.fr       */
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
	typedef	Node<value_type> *	reference;

	value_type	data;
	reference	left;
	reference	right;
	reference	parent;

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

	Tree( void );
	Tree( Tree const & src );
	~Tree( void );
	Tree &	operator = ( Tree const & rhs );

private:



};

}

#endif /* __TREE_H__ */
