/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/28 22:35:23 by msousa            #+#    #+#             */
/*   Updated: 2022/11/02 13:24:29 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __TREE_H__
# define __TREE_H__

# include <memory>

# include "macros.hpp"

namespace ft {

enum color { black, red };

// ************************************************************************** //
//                               Node template	                              //
// ************************************************************************** //

template <typename T>
struct Node {
	typedef	T					value_type;
	typedef	value_type *		value_pointer;
	typedef	Node<value_type> *	pointer;

	value_pointer	data;
	pointer			left;
	pointer			right;
	int				height;

	Node( value_pointer data ): data(data), left(NULL), right(NULL), height(1) { /* no-op */ };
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
	typedef Tree<value_type, key_compare, allocator_type>		tree_type;
	typedef Node<value_type>									node_type;
	typedef node_type *											node_pointer;
	typedef const node_pointer									const_node_pointer;
	typedef node_type &											node_reference;
	typedef value_type &										value_reference;
	typedef value_type *										value_pointer;
	typedef const value_pointer									const_value_pointer;

public:
	/* Constructors */
	explicit Tree( const key_compare & comp = key_compare(),
				   const allocator_type & alloc = allocator_type() )
		: _root(NULL) { /* no-op */ } // empty

	Tree( tree_type const & tree ) { *this = tree; } // copy

	/* Assignment operator */
	Tree &	operator = ( tree_type const & tree ) {
		if (this != &tree) {
			// copy
		}
		return *this;
	}

	/* Destructor */
	~Tree( void ) { /* no-op */ }

	/* Getters */
	const_node_pointer	root( void ) const { return _root; }
	const_value_pointer	max( void ) { if (empty()) return NULL; return max(_root); }
	const_value_pointer	min( void ) { if (empty()) return NULL; return min(_root); }

	/* Accessors */
	tree_type &	insert( value_reference data ) { _root = insert(data, _root); return *this; } // optional to chain inserts
	void		erase( value_reference data ) { _root = erase(data, _root); }
	void		traverse( void ) { traverse(_root); }
	bool		empty( void ) { return !_root; }

	/* Print */
	std::string	to_str( void ) { return to_str("", _root, false); }

private:
	node_pointer	_root;

	// In Order
	void		traverse( node_pointer node ) {
		if (node) {
			traverse(node->left);
			LOG(*node->data);
			traverse(node->right);
		}
	}

	value_pointer	max( node_pointer node ) {
		if (node->right) {
			return max(node->right);
		}
		return node->data;
	}

	value_pointer	min( node_pointer node ) {
		if (node->left) {
			return min(node->left);
		}
		return node->data;
	}

	node_pointer	insert( value_reference data, node_pointer node ) {
		if (!node) {
			return new node_type(&data);
		}
		if (data < *node->data) {
			node->left = insert(data, node->left);
		} else if (data > *node->data) {
			node->right = insert(data, node->right);
		} else {
			return node;
		}
		update_height(node);
		return apply_rotation(node);
	}

	node_pointer	erase( value_reference data, node_pointer node ) {
		if (!node) {
			return NULL;
		}
		if (data < *node->data) {
			node->left = erase(data, node->left);
		} else if (data > *node->data) {
			node->right = erase(data, node->right);
		} else {
			// One child or Leaf node
			if (!node->left) {
				return node->right;
			} else if (!node->right) {
				return node->left;
			}
			// Two children
			node->data = max(node->left);
			node->left = erase(*node->data, node->left);
		}
		update_height(node);
		return apply_rotation(node);
	}

	void        update_height( node_pointer node ) {
		int	left_height = height(node->left);
		int	right_height = height(node->right);
		int	max_height;

		if (left_height > right_height) {
			max_height = left_height;
		} else {
			max_height = right_height;
		}

		node->height = max_height + 1;
	}

	node_pointer	apply_rotation( node_pointer node ) {
		int	node_balance = balance(node);

		if (node_balance > 1) {
			if (balance(node->left) < 0) {
				node->left = rotate_left(node->left);
			}
			return rotate_right(node);
		}

		if (node_balance < -1) {
			if (balance(node->right) > 0) {
				node->right = rotate_right(node->right);
			}
			return rotate_left(node);
		}

		return node;
	}

	node_pointer	rotate_right( node_pointer node ) {
		node_pointer	left_node = node->left;
		node_pointer	center_node = left_node->right;

		left_node->right = node;
		node->left = center_node;
		update_height(node);
		update_height(left_node);
		return left_node;
	}

	node_pointer	rotate_left( node_pointer node ) {
		node_pointer	right_node = node->right;
		node_pointer	center_node = right_node->left;

		right_node->left = node;
		node->right = center_node;
		update_height(node);
		update_height(right_node);
		return right_node;
	}

	/* Helpers */
	int	height( node_pointer node ) { return !node ? 0 : node->height; }
	int	balance( node_pointer node ) { return !node ? 0 : height(node->left) - height(node->right); }

	/* Print */
	std::string	to_str( const std::string & prefix, const_node_pointer node, bool is_left ) {
		if (!node) {
			return "";
		}

		std::stringstream	stream;

		stream << prefix;
		stream << (is_left ? "├──" : "└──");

		stream << *node->data << std::endl;

		stream << to_str(prefix + (is_left ? "│   " : "    "), node->left, true);
		stream << to_str(prefix + (is_left ? "│   " : "    "), node->right, false);

		return stream.str();
	}
};

}

#endif /* __TREE_H__ */
