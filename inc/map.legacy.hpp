/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/23 17:34:24 by msousa            #+#    #+#             */
/*   Updated: 2022/11/06 12:36:26 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __MAP_H__
# define __MAP_H__

# include <memory>
# include <string>

# include "utility.hpp" // pair
# include "iterators/TreeIterator.hpp"
# include "type_traits.hpp"
# include "algorithm.hpp"

namespace ft {

// ************************************************************************** //
//                               map template	                              //
// ************************************************************************** //

template <
    typename Key,
    typename T,
    typename Compare = std::less<Key>,
    typename Allocator = std::allocator< ft::pair<const Key, T> >
>
class map {

public:
	/* Member types */
	typedef Key													key_type;
	typedef T													mapped_type;
	typedef Compare												key_compare;
	typedef Allocator											allocator_type;
	typedef pair<key_type, mapped_type>							value_type;
	typedef typename allocator_type::pointer        			pointer;
	typedef typename allocator_type::const_pointer  			const_pointer;
	typedef typename allocator_type::reference      			reference;
	typedef typename allocator_type::const_reference			const_reference;
	typedef TreeIterator<value_type>							iterator;
	typedef iterator const										const_iterator;
	typedef TreeReverseIterator<iterator>						reverse_iterator;
	typedef TreeReverseIterator<const_iterator>					const_reverse_iterator;
	typedef typename iterator_traits<iterator>::difference_type	difference_type;
	typedef size_t												size_type;

	class value_compare {
	public:
		value_compare( const key_compare & comp = key_compare() ): _comparator(comp) {}
		bool	operator () ( const value_type & lhs, const value_type & rhs ) const {
			return _comparator(lhs.first, rhs.first);
		}
	protected:
		key_compare	_comparator;
	};

private:
	typedef Tree<value_type, value_compare, allocator_type>		tree_type;
	typedef Node<value_type>									node_type;
	typedef node_type *											node_pointer;
	typedef key_type &											key_reference;
	typedef mapped_type &										mapped_reference;
	typedef key_type const &									const_key_reference;
	typedef mapped_type const &									const_mapped_reference;

protected:
	tree_type		tree;

private:
	/* Member variables */
	allocator_type	_allocator;
	key_compare		_comparator;

public:

	// TODO: remove
	std::string		to_str( void ) const { return to_str("", tree.root(), false); }

	/* Constructors */
	explicit map( const key_compare & comp = key_compare(),
				  const allocator_type & alloc = allocator_type() )
		: tree(value_compare(comp), alloc), _allocator(alloc), _comparator(comp) { /* no-op */ } // empty

	template <class InputIterator>
	map( InputIterator first,
		 InputIterator last,
		 const key_compare & comp = key_compare(),
		 const allocator_type & alloc = allocator_type() )
		: tree(value_compare(comp), alloc), _allocator(alloc), _comparator(comp)
		{ insert(first, last); } // range

	map( map const & m ) { *this = m; } // copy

	/* Assignment operator */
	map &	operator = ( map const & m ) {
		if (this != &m) {
			_allocator = m._allocator;
			_comparator = m._comparator;
			tree = m.tree;
		}
		return *this;
	}

	/* Destructor */
	~map( void ) { /* no-op */ }

	/* Iterators */
	iterator			begin( void ) { return iterator(tree.min()); }
	const_iterator		begin( void ) const { return const_iterator(tree.min()); }
	iterator			end( void ) { return iterator(NULL); }
	const_iterator		end( void ) const { return const_iterator(NULL); }
	reverse_iterator		rbegin( void ) { return reverse_iterator(iterator(tree.max())); }
	const_reverse_iterator	rbegin( void ) const { return const_reverse_iterator(const_iterator(tree.max())); }
	reverse_iterator		rend( void ) { return reverse_iterator(end()); }
	const_reverse_iterator	rend( void ) const { return const_reverse_iterator(end()); }

	/* Capacity */
	bool		empty( void ) const { return tree.empty(); }
	size_type	size( void ) const { return tree.size(); }
	size_type	max_size( void ) const { return tree.get_allocator().max_size(); }
	allocator_type	get_allocator( void ) const { return _allocator; }

	/* Element access */
	mapped_reference	at( const key_type& key ) {
		iterator	it = find(key);

		if (it == end()) {
			throw std::out_of_range("map::at:  key not found");
		}
		return it->second;
	}

	const_mapped_reference	at( const_key_reference key ) const { return at(key); }

	mapped_reference	operator [] ( const_key_reference key ) {
		iterator	it = find(key);

		if (it == end()) {
			pair<iterator, bool>	result = insert(value_type(key, mapped_type()));

			return result.first->second;
		}
		return it->second;
	}

	/* Modifiers */
	void	clear( void ) { tree.clear(); }

	pair<iterator, bool>	insert( const_reference val ) {
		iterator	it = find(val.first);

		if (it == end()) {
			tree.insert(val);
			return pair<iterator, bool>(find(val.first), true);
		}
		return pair<iterator, bool>(it, false);
	} // single element

	template <typename InputIterator>
	void		insert( InputIterator first, InputIterator last ) { while (first != last) insert(*first++); } // range
	iterator	insert( iterator position, const_reference val ) { find(position->first); return insert(val).first; } // with hint

	void	erase( iterator position ) { tree.erase(*position); }

	size_type	erase( const_key_reference key ) {
		iterator	it = find(key);

		if (it == end()) {
			return 0;
		}

		erase(it);
		return 1;
	}

	void	erase( iterator first, iterator last ) { while (first != last) erase(first++); }

	void	swap( map & m ) {
		if (this == &m) {
			return ;
		}

		tree_type		tmp_tree = tree;
		allocator_type	tmp_allocator = _allocator;
		key_compare		tmp_comparator = _comparator;

		tree = m.tree;
		_allocator = m._allocator;
		_comparator = m._comparator;

		m.tree = tmp_tree;
		m._allocator = tmp_allocator;
		m._comparator = tmp_comparator;
	}

	/* Lookup */
	size_type		count( const_key_reference key ) const { return tree.find(value_type(key, mapped_type())) ? 1 : 0; }
	iterator		find( const_key_reference key ) { return iterator(tree.find(value_type(key, mapped_type()))); }
	const_iterator	find( const_key_reference key ) const { return const_iterator(find(key)); }

	pair<iterator, iterator>				equal_range( const_key_reference key ) { return pair<iterator, iterator>(lower_bound(key), upper_bound(key)); }
	pair<const_iterator, const_iterator>	equal_range( const_key_reference key ) const { return pair<const_iterator, const_iterator>(lower_bound(key), upper_bound(key)); }

	iterator	lower_bound( const_key_reference key ) {
		node_pointer	node = tree.root();
		node_pointer	result = NULL;

		while (node) {
			if (_comparator(node->data.first, key)) {
				node = node->right;
			} else {
				result = node;
                node = node->left;
			}
		}
		return iterator(result);
	}

	iterator	upper_bound( const_key_reference key ) {
		iterator	it = lower_bound(key);

		if (it != end() && !_comparator(key, it->first)) {
			return ++it;
		}
		return it;
	}

	const_iterator	lower_bound( const_key_reference key ) const { return const_iterator(lower_bound(key)); }
	const_iterator	upper_bound( const_key_reference key ) const { return const_iterator(upper_bound(key)); }

	/* Observers */
	key_compare		key_comp( void ) const { return _comparator; }
	value_compare	value_comp( void ) const { return value_compare(key_comp()); }

private:

	bool	has_key( const_key_reference key ) const { return find(key) != end(); }

	/* Print */
	std::string		to_str( std::string const & prefix, const node_pointer node, bool is_left ) const {
		if (!node) {
			return "";
		}

		std::stringstream	stream;

		stream << prefix;
		stream << (is_left ? "├──" : "└──");

		stream << node->data.first << ": " << node->data.second << std::endl;

		stream << to_str(prefix + (is_left ? "│   " : "    "), node->left, true);
		stream << to_str(prefix + (is_left ? "│   " : "    "), node->right, false);

		return stream.str();
	}

};

/* Non-member functions */
template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator == ( const map<Key, T, Compare, Alloc> & lhs, const map<Key, T, Compare, Alloc> & rhs ) {
	return lhs.size() == rhs.size() && ft::equal(lhs.begin(), lhs.end(), rhs.begin());
}

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator != ( const map<Key, T, Compare, Alloc> & lhs, const map<Key, T, Compare, Alloc> & rhs ) {
	return !(lhs == rhs);
}

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator < ( const map<Key, T, Compare, Alloc> & lhs, const map<Key, T, Compare, Alloc> & rhs ) {
	return ft::lexicographical_compare(lhs.begin(), lhs.end(), rhs.begin(), rhs.end());
}

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator <= ( const map<Key, T, Compare, Alloc> & lhs, const map<Key, T, Compare, Alloc> & rhs ) {
	return !(rhs < lhs);
}

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator > ( const map<Key, T, Compare, Alloc> & lhs, const map<Key, T, Compare, Alloc> & rhs ) {
	return rhs < lhs;
}

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator >= ( const map<Key, T, Compare, Alloc> & lhs, const map<Key, T, Compare, Alloc> & rhs ) {
	return !(lhs < rhs);
}

// swap
template <typename Key, typename T, typename Compare, typename Alloc>
void	swap( map<Key, T, Compare, Alloc> & lhs, map<Key, T, Compare, Alloc> & rhs ) { lhs.swap(rhs); }


// TODO: remove
template <typename Key, typename T, typename Compare, typename Alloc>
std::ostream &	operator << ( std::ostream & o, map<Key, T, Compare, Alloc> const & m ) {
	o << m.to_str();
	return o;
}

}

#endif /* __MAP_H__ */
