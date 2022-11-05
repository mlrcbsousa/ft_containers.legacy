/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/23 17:34:24 by msousa            #+#    #+#             */
/*   Updated: 2022/11/05 01:25:54 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __MAP_H__
# define __MAP_H__

# include <memory>

# include "utility.hpp" // pair
# include "trees/tree.hpp"
# include "iterators/TreeIterator.hpp"
# include "iterator.hpp"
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
	typedef pair<const key_type, mapped_type>					value_type;
	typedef typename allocator_type::pointer        			pointer;
	typedef typename allocator_type::const_pointer  			const_pointer;
	typedef typename allocator_type::reference      			reference;
	typedef typename allocator_type::const_reference			const_reference;
	typedef const TreeIterator<const value_type>				iterator;
	typedef iterator											const_iterator;
	typedef ft::reverse_iterator<iterator>						reverse_iterator;
	typedef ft::reverse_iterator<const_iterator>				const_reverse_iterator;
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
	typedef const key_reference									const_key_reference;
	typedef mapped_type &										mapped_reference;
	typedef const mapped_reference								const_mapped_reference;

protected:
	tree_type		tree;

private:
	/* Member variables */
	allocator_type	_allocator;
	key_compare		_comparator;

public:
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
			clear();
			_allocator = m._allocator;
			_comparator = m._comparator;
			tree = m.tree;
		}
		return *this;
	}

	/* Destructor */
	~map( void ) { clear(); }

	/* Iterators */
	iterator			begin( void ) { return iterator(tree.min()); }
	const_iterator		begin( void ) const { return const_iterator(tree.min()); }
	iterator			end( void ) { return iterator(NULL); }
	const_iterator		end( void ) const { return const_iterator(NULL); }
	reverse_iterator		rbegin( void ) { return reverse_iterator(end()); }
	const_reverse_iterator	rbegin( void ) const { return const_reverse_iterator(end()); }
	reverse_iterator		rend( void ) { return reverse_iterator(begin()); }
	const_reverse_iterator	rend( void ) const { return const_reverse_iterator(begin()); }

	/* Capacity */
	bool		empty( void ) const { return tree.empty(); }
	size_type	size( void ) const { return tree.size(); }
	size_type	max_size( void ) const { return _allocator.max_size(); }
	allocator_type	get_allocator( void ) const { return _allocator; }

	/* Element access */
	mapped_reference	at( const_key_reference key ) {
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
			pair<iterator, bool>	result = insert(make_pair(key, mapped_type()));

			return result.first->second;
		}
		return it->second;
	}

	/* Modifiers */
	void	clear( void ) { tree.clear(); }

	pair<iterator, bool>	insert( const_reference val ) {
		// iterator
		// node_pointer	node = tree.find(val);

		// if (!node) {
		// 	tree.insert(val);
		// 	return (pair<iterator, bool>(iterator(tree.search(val)), true));
		// }
		return pair<iterator, bool>(iterator(tree.root()), false);
	} // single element

	iterator	insert( iterator position, const_reference val ); // with hint

	template <typename InputIterator>
	void	insert( InputIterator first, InputIterator last ) {
		for (InputIterator it = first; it != last; it++) {
			insert(*it);
		}
	} // range

	void		erase( iterator position ) { tree.erase(position.p()); }
	size_type	erase( const_key_reference key );
	void		erase( iterator first, iterator last ) { while (first != last) erase(first++); }

	void	swap( map & m ) {
		if (this == &m) {
			return ;
		}

		tree_type		tmp_tree = tree;
		allocator_type	tmp_allocator = _allocator;
		size_type		tmp_comparator = _comparator;

		tree = m.tree;
		_allocator = m._allocator;
		_comparator = m._comparator;

		m.tree = tmp_tree;
		m._allocator = tmp_allocator;
		m._comparator = tmp_comparator;
	}

	/* Lookup */
	size_type		count( const_key_reference key ) const;
	iterator		find( const_key_reference key ) { return iterator(tree.find(make_pair(key, mapped_type()))); }
	const_iterator	find( const_key_reference key ) const { return const_iterator(find(key)); }

	pair<iterator, iterator>				equal_range( const_key_reference key ) { return pair<iterator, iterator>(lower_bound(key), upper_bound(key)); }
	pair<const_iterator, const_iterator>	equal_range( const_key_reference key ) const { return pair<const_iterator, const_iterator>(lower_bound(key), upper_bound(key)); }

	iterator		lower_bound( const_key_reference key );
	const_iterator	lower_bound( const_key_reference key ) const { return const_iterator(lower_bound(key); }
	iterator		upper_bound( const_key_reference key );
	const_iterator	upper_bound( const_key_reference key ) const { return const_iterator(upper_bound(key); }

	/* Observers */
	key_compare		key_comp( void ) const { return _comparator; }
	value_compare	value_comp( void ) const { return value_compare(key_comp()); }

private:

	bool	has_key( const_key_reference key ) { return find(key) != end(); }

};

/* Non-member functions */
template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator == ( const map<Key, T, Compare, Alloc> & lhs, const map<Key, T, Compare, Alloc> & rhs ) {
	return lhs.tree == rhs.tree;
}

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator != ( const map<Key, T, Compare, Alloc> & lhs, const map<Key, T, Compare, Alloc> & rhs ) {
	return !(lhs == rhs);
}

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator < ( const map<Key, T, Compare, Alloc> & lhs, const map<Key, T, Compare, Alloc> & rhs ) {
	return lhs.tree < rhs.tree;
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

}

#endif /* __MAP_H__ */
