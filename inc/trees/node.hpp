/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/04 16:35:41 by msousa            #+#    #+#             */
/*   Updated: 2022/11/06 01:50:40 by msousa           ###   ########.fr       */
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

	Node( Node const & p )
		: data(p.data), left(p.left), right(p.right), parent(p.parent), height(p.height) { /* no-op */ };

	Node &	operator = ( Node const & other ) {
		if (this != &other) {
			data = other.data;
			left = other.left;
			right = other.right;
			parent = other.parent;
			height = other.height;
		}
		return *this;
	}

	/* Getters */
	node_pointer	max( void ) { if (right) return right->max(); return this; }
	node_pointer	min( void ) { if (left) return left->min(); return this; }

	/* Setters */
	void	set_parent( node_pointer node ) { parent = node; }

	/* Equality */
	bool		operator == ( node_type const & rhs ) const {
		return data == rhs.data
			&& left == rhs.left
			&& right == rhs.right
			&& parent == rhs.parent
            && height == rhs.height;
	}

	/* Iterators */
	node_pointer	next( void ) const {
		if (right) {
			// find the smallest node on the right subtree
			return right->min();
		} else {
			// finished with right subtree and there is no right
			// search up for first parent with a non-null right child
			// or nullptr,
			node_pointer	temp = parent;
			node_pointer	node = node_pointer(this);

			while (temp && node == temp->right) {
				node = temp;
				temp = temp->parent;
			}
			return temp;
		}
	}
	// https://daveparillo.github.io/cisc187-reader/trees/bst-iterator.html

	node_pointer	previous( void ) const {
		if (left) {
			// find the biggest node on the left subtree
			return left->max();
		} else {
			// finished with left subtree and there is no left
			// search up for first parent with a non-null left child
			// or nullptr,
			node_pointer	temp = parent;
			node_pointer	node = node_pointer(this);

			while (temp && node == temp->left) {
				node = temp;
				temp = temp->parent;
			}
			return temp;
		}
	}

	/* Height */
	void        update_height( void ) {
		int	left_height = left ? left->height : 0;
		int	right_height = right ? right->height : 0;
		int	max_height;


		if (left_height > right_height) {
			max_height = left_height;
		} else {
			max_height = right_height;
		}

		height = max_height + 1;
	}

};

}

#endif /* __NODE_H__ */
