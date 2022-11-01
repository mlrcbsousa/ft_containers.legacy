/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/28 22:35:23 by msousa            #+#    #+#             */
/*   Updated: 2022/11/01 18:48:29 by msousa           ###   ########.fr       */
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
	// pointer		parent;
	// size_t		depth;

	Node( value_pointer data ): data(data), left(NULL), right(NULL) { /* no-op */ };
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
	tree_type &		insert( value_reference data ) {
		_root = insert(data, _root);
		return *this; // optional to chain inserts
	}

	void	erase( value_reference data ) { _root = erase(data, _root); }
	void	traverse( void ) { traverse(_root); }
	bool	empty( void ) { return !_root; }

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
		}
		return node;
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
		return node;
	}

};

}

#endif /* __TREE_H__ */
