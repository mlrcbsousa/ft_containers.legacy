/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tree.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/28 22:35:23 by msousa            #+#    #+#             */
/*   Updated: 2022/11/06 14:09:05 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __TREE_H__
# define __TREE_H__

# include <memory>

# include "macros.hpp"
# include "trees/node.hpp"

namespace ft {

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
	typedef Tree<value_type, value_compare, Allocator>			tree_type;
	typedef Node<value_type>									node_type;
	typedef node_type *											node_pointer;
	typedef const node_pointer									const_node_pointer;
	typedef node_type &											node_reference;
	typedef value_type &										value_reference;
	typedef value_type *										value_pointer;
	typedef const value_pointer									const_value_pointer;
	typedef size_t 												size_type;
	typedef value_type const &									const_value_reference;

	typedef typename Allocator::template rebind<node_type>::other		allocator_type;

private:
	/* Member variables */
	node_pointer		_root;
	value_compare		_compare;
	allocator_type		_allocator;

public:
	/* Constructors */
	explicit Tree( const value_compare & comp = value_compare(),
				   const allocator_type & alloc = allocator_type() )
		: _root(NULL), _compare(comp), _allocator(alloc) { /* no-op */ } // empty

	Tree( tree_type const & tree ): _root(NULL) { *this = tree; } // copy

	/* Assignment operator */
	Tree &	operator = ( tree_type const & tree ) {
		if (this != &tree) {
			clear();
			_compare = tree._compare;
			_allocator = tree._allocator;

			if (tree.root()) {
				node_pointer	node = tree.min();
				node_pointer	end = NULL;

				for (; node != end; node = node->next()) {
					insert(node->data);
				}
			}
		}
		return *this;
	}

	/* Destructor */
	~Tree( void ) { clear(); }

	/* Getters */
	const_node_pointer	root( void ) const { return _root; }
	node_pointer	max( void ) const { if (empty()) return NULL; return _root->max(); }
	node_pointer	min( void ) const { if (empty()) return NULL; return _root->min(); }
	allocator_type	get_allocator( void ) const { return _allocator; }

	/* Modifier */
	tree_type &	insert( const_value_reference data ) { _root = insert(data, _root); update_parent(_root, NULL); return *this; } // optional to chain inserts
	void		erase( value_reference data ) { _root = erase(data, _root); update_parent(_root, NULL); }
	bool		empty( void ) const { return !_root; }
	void		clear( void ) {
		// if (_root) {
		// 	node_pointer	node = min();
		// 	node_pointer	end = NULL;
		// 	node_pointer	next = NULL;

		// 	while (node != end) {
		// 		next = node->next();
		// 		erase(node->data);
		// 		node = next;
		// 	}
		// 	_root = NULL;
		// }
		// if (_root) post_order(_root, &tree_type::node_destroy); _root = NULL;
		// post_order_destroy(_root); _root = NULL;
		delete_tree(&_root);
	}

	/* Traversal */
	void	post_order( void (*function)(node_pointer) ) { post_order(_root, function); }

	/* Size */
	size_type	size( void ) const { return size(_root); }

	/* Access */
	node_pointer	find( const_value_reference data ) const { return find(_root, data); }

	/* Print */
	std::string		to_str( void ) const { return to_str("", _root, false); }

private:
	/* Traversal */
	void	post_order( node_pointer node, void (tree_type::*function)(node_pointer) ) {
		if (!node) {
			return;
		}

		post_order(node->left, function);
		post_order(node->right, function);
		CALL(*this, function)(node);
	}

	void	post_order_destroy( node_pointer node ) {
		if (!node) {
			return;
		}

		post_order_destroy(node->left); node->left = NULL;
		post_order_destroy(node->right); node->right = NULL;
		node_destroy(node);
	}

	void	delete_tree( node_type ** node ) {
		post_order_destroy(*node);
		*node = NULL;
	}

	/* Modifier */
	node_pointer	insert( const_value_reference data, node_pointer node ) {
		if (!node) {
			node_pointer	new_node = _allocator.allocate(1);

			_allocator.construct(new_node, value_reference(data));
			return new_node;
		}

		if (_compare(data, node->data)) {
			node->left = insert(data, node->left);
			update_parent(node->left, node);
		}
		else if (_compare(node->data, data)) {
			node->right = insert(data, node->right);
			update_parent(node->right, node);
		}
		else {
			return node;
		}

		node->update_height();
		return apply_rotation(node);
	}

	node_pointer	erase( value_reference data, node_pointer node ) {
		if (!node) {
			return NULL;
		}

		if (_compare(data, node->data)) {
			node->left = erase(data, node->left);
			update_parent(node->left, node);
		}
		else if (_compare(node->data, data)) {
			node->right = erase(data, node->right);
			update_parent(node->right, node);
		}
		else {
			if (!node->left || !node->right) {
				node_pointer	temp = node->left ? node->left : node->right;

				if (!temp) {
					temp = node;
					node = NULL;
				} else {
					*node = *temp;
				}
				node_destroy(temp);
			} else {
				node_pointer	temp = node->right->min();

				node->data = temp->data;
				node->right = erase(temp->data, node->right);
				update_parent(node->right, node);
			}
		}
		if (!node) {
			return NULL;
		}

		node->update_height();
		return apply_rotation(node);
	}

	void	node_destroy( node_pointer node ) {
		if (!node) {
			return;
		}

		node->right = NULL;
		node->left = NULL;
		node->parent = NULL;

		_allocator.destroy(node);
		_allocator.deallocate(node, 1);
		node = NULL;
	}

	node_pointer	apply_rotation( node_pointer node ) {
		int	node_balance = balance(node);

		if (node_balance > 1) {
			if (balance(node->left) < 0) {
				node->left = rotate_left(node->left);
				update_parent(node->left, node);
			}
			return rotate_right(node);
		}

		if (node_balance < -1) {
			if (balance(node->right) > 0) {
				node->right = rotate_right(node->right);
				update_parent(node->right, node);
			}
			return rotate_left(node);
		}

		return node;
	}

	node_pointer	rotate_right( node_pointer node ) {
		node_pointer	left_node = node->left;
		node_pointer	center_node = left_node->right;

		left_node->right = node;
		update_parent(left_node->right, left_node);

		node->left = center_node;
		update_parent(node->left, node);

		node->update_height();
		left_node->update_height();
		return left_node;
	}

	node_pointer	rotate_left( node_pointer node ) {
		node_pointer	right_node = node->right;
		node_pointer	center_node = right_node->left;

		right_node->left = node;
		update_parent(right_node->left, right_node);

		node->right = center_node;
		update_parent(node->right, node);

		node->update_height();
		right_node->update_height();
		return right_node;
	}

	/* Helpers */
	int		height( node_pointer node ) { return !node ? 0 : node->height; }
	int		balance( node_pointer node ) { return !node ? 0 : height(node->left) - height(node->right); }
	void	update_parent( node_pointer node, node_pointer parent) { if (node) node->set_parent(parent); }

	/* Size */
	size_type	size( node_pointer node ) const {
		if (!node) {
			return 0;
		}

		size_type	result = 1; // Current node

		result += size(node->left);
		result += size(node->right);
		return result;
	}

	/* Access */
	node_pointer	find( node_pointer node, const_value_reference data ) const {
		if (!node) {
			return NULL;
		}

		if (!_compare(data, node->data) && !_compare(node->data, data)) {
			return node;
		} else if (!_compare(data, node->data)) {
			return find(node->right, data);
		} else {
			return find(node->left, data);
		}
	}

	/* Print */
	std::string		to_str( std::string const & prefix, const_node_pointer node, bool is_left ) const {
		if (!node) {
			return "";
		}

		std::stringstream	stream;

		stream << prefix;
		stream << (is_left ? "├──" : "└──");

		stream << node->data << std::endl;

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
