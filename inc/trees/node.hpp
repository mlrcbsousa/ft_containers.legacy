/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/04 16:35:41 by msousa            #+#    #+#             */
/*   Updated: 2022/11/04 18:55:22 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __NODE_H__
# define __NODE_H__

namespace ft {

// ************************************************************************** //
//                               Node template	                              //
// ************************************************************************** //

template <typename T>
struct Node {
	typedef	T					value_type;
	typedef	value_type &		value_reference;
	typedef	Node<value_type>	node_type;
	typedef	node_type *			node_pointer;

	value_type		data;
	node_pointer	left;
	node_pointer	right;
	node_pointer	parent;
	int				height;

	Node( value_reference data )
		: data(data), left(NULL), right(NULL), parent(NULL), height(1) { /* no-op */ };

	// Equality operators
	bool		operator == ( node_type const & rhs ) const {
		return data == rhs.data
			&& left == rhs.left
			&& right == rhs.right
			&& parent == rhs.parent
            && height == rhs.height;
	}

	// Iterator helpers
	node_pointer	next( void ) const { return left; }
	node_pointer	previous( void ) const { return left; }
};

}

#endif /* __NODE_H__ */
