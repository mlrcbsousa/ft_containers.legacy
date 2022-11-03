/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/28 22:35:23 by msousa            #+#    #+#             */
/*   Updated: 2022/11/03 14:37:26 by msousa           ###   ########.fr       */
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
	typedef	Node<value_type>	node_type;
	typedef	node_type *			node_pointer;

	value_pointer	data;
	node_pointer	left;
	node_pointer	right;
	int				height;

	Node( value_pointer data ): data(data), left(NULL), right(NULL), height(1) { /* no-op */ };
	// Node( node_type const & n ) { *this = n; };

	// Node &	operator = ( node_type const & n ) {
	// 	if (this != &n) {

	// 		left = n.left;
	// 		right = n.right;
	// 		height = n.height;
	// 	}
	// 	return *this;
	// }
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
	typedef Compare												value_compare;
	typedef Allocator											allocator_type;
	typedef Tree<value_type, value_compare, allocator_type>		tree_type;
	typedef Node<value_type>									node_type;
	typedef node_type *											node_pointer;
	typedef const node_pointer									const_node_pointer;
	typedef node_type &											node_reference;
	typedef value_type &										value_reference;
	typedef value_type *										value_pointer;
	typedef const value_pointer									const_value_pointer;
	typedef size_t 												size_type;

	// https://stackoverflow.com/questions/14148756/what-does-template-rebind-do
	typedef typename allocator_type::template rebind<node_type>::other	node_allocator_type;

private:
	/* Member variables */
	node_pointer		_root;
	value_compare		_compare;
	allocator_type		_allocator;
	node_allocator_type	_node_allocator;

public:
	/* Constructors */
	explicit Tree( const value_compare & comp = value_compare(),
				   const allocator_type & alloc = allocator_type() )
		: _root(NULL), _compare(comp), _allocator(alloc) { /* no-op */ } // empty

	Tree( tree_type const & tree ) { *this = tree; } // copy

	/* Assignment operator */
	Tree &	operator = ( tree_type const & tree ) {
		if (this != &tree) {
			_root = NULL;
			_compare = tree._compare;
			_allocator = tree._allocator;
			_node_allocator = tree._node_allocator;

			// nodes_destroy(_root);

			// node_pointer	last = tree.max(tree._root);

			// for (node_pointer current = tree.min(tree._root); current != last; current = findSuccessor(current)) {
			// 	insert(*(current->data));
			// }

			// if (!last) {
			// 	insert(*(last->data));
			// }
		}
		return *this;
	}

	/* Destructor */
	~Tree( void ) { clear(); }

	/* Getters */
	const_node_pointer	root( void ) const { return _root; }
	const_value_pointer	max( void ) { if (empty()) return NULL; return max(_root); }
	const_value_pointer	min( void ) { if (empty()) return NULL; return min(_root); }

	/* Modifier */
	tree_type &	insert( value_reference data ) { _root = insert(data, _root); return *this; } // optional to chain inserts
	void		erase( value_reference data ) { _root = erase(data, _root); }
	bool		empty( void ) { return !_root; }
	void		clear( void ) { post_order(_root, &tree_type::node_destroy); }

	// /* Traversal */
	void	pre_order( void (*function)(node_pointer) ) { pre_order(_root, function); }
	void	in_order( void (*function)(node_pointer) ) { in_order(_root, function); }
	void	post_order( void (*function)(node_pointer) ) { post_order(_root, function); }

	/* Print */
	std::string	to_str( void ) const { return to_str("", _root, false); }

private:
	/* Traversal */
	void	pre_order( node_pointer node, void (tree_type::*function)(node_pointer) ) {
		if (!node) {
			return;
		}

		CALL(*this, function)(node);
		pre_order(node->left, function);
		pre_order(node->right, function);
	}

	void	in_order( node_pointer node, void (tree_type::*function)(node_pointer) ) {
		if (!node) {
			return;
		}

		in_order(node->left, function);
		CALL(*this, function)(node);
		in_order(node->right, function);
	}

	void	post_order( node_pointer node, void (tree_type::*function)(node_pointer) ) {
		if (!node) {
			return;
		}

		post_order(node->left, function);
		post_order(node->right, function);
		CALL(*this, function)(node);
	}

	/* Getters */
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

	/* Modifier */
	node_pointer	insert( value_reference data, node_pointer node ) {
		if (!node) {
			value_pointer	new_data = _allocator.allocate(1);
			node_pointer	new_node = _node_allocator.allocate(1);

			_allocator.construct(new_data, data);
			_node_allocator.construct(new_node, new_data);
			return new_node;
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
			// if (!node->left || !node->right) {
			// 	node_pointer	temp = node->left ? node->left : node->right;

			// 	if (!temp) { 		// No child case
			// 		// temp = node;
			// 		// node = NULL;
			// 		node_destroy(node);
			// 		return NULL;
			// 	} else { 			// One child case
			// 		LOG("HERE");
			// 		value_pointer	temp_data = _allocator.allocate(1);

			// 		_allocator.construct(temp_data, *temp->data);
			// 		*node = *temp;
			// 		node->data = temp_data;
			// 		node_destroy(temp);
			// 		return node;
			// 	}
			// }
			if (!node->left) {
				node_pointer	node_right = node->right;
				// node_destroy(node);
				return node_right;
			} else if (!node->right) {
				node_pointer	node_left = node->left;
				// node_destroy(node);
				return node_left;
			}
			// Two children
			node->data = max(node->left);
			node->left = erase(*node->data, node->left);
		}
		update_height(node);
		return apply_rotation(node);
	}

	void	node_destroy( node_pointer node ) {
		if (!node) {
			return;
		}

		_allocator.destroy(node->data);
		_allocator.deallocate(node->data, 1);
		node->data = NULL;

		_node_allocator.destroy(node);
		_node_allocator.deallocate(node, 1);
		node = NULL;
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

template <typename T, typename Compare, typename Allocator>
std::ostream &	operator << ( std::ostream & o, Tree<T, Compare, Allocator> const & tree ) {
	o << tree.to_str();
	return o;
}

}

#endif /* __TREE_H__ */
