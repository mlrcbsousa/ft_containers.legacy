/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/09/23 17:34:24 by msousa            #+#    #+#             */
/*   Updated: 2022/10/29 18:23:33 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __MAP_H__
# define __MAP_H__

# include <memory>

# include "utility.hpp" // pair
# include "trees/tree.hpp"
# include "iterators/BidirectionalIterator.hpp"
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
	typedef BidirectionalIterator<value_type>					iterator;
	typedef BidirectionalIterator<const value_type>				const_iterator;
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

protected:
	typedef Tree<value_type, value_compare, allocator_type>		tree_type;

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
		 const allocator_type & alloc = allocator_type() ); // range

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
	// iterator			begin( void ) { return iterator(c); }
	// const_iterator		begin( void ) const { return const_iterator(c); }
	// iterator			end( void ) { return iterator(c + _size); }
	// const_iterator		end( void ) const { return const_iterator(c + _size); }
	// reverse_iterator		rbegin( void ) { return reverse_iterator(end()); }
	// const_reverse_iterator	rbegin( void ) const { return const_reverse_iterator(end()); }
	// reverse_iterator		rend( void ) { return reverse_iterator(begin()); }
	// const_reverse_iterator	rend( void ) const { return const_reverse_iterator(begin()); }

	/* Capacity */
	bool		empty( void ) const;
	size_type	size( void ) const;
	size_type	max_size( void ) const;// { return _allocator.max_size(); }
	allocator_type	get_allocator( void ) const;

	/* Element access */
	reference			operator [] ( size_type n );
	const_reference		operator [] ( size_type n ) const;
	reference			at( size_type n );
	const_reference		at( size_type n ) const;

	/* Modifiers */
	void	clear( void );
	// pair<iterator, bool>	insert( const_reference val ); // single element
	// iterator	insert( iterator position, const_reference val ); // with hint

	// template <typename InputIterator>
	// void	insert( InputIterator first, InputIterator last ); // range

	// void	erase( iterator position );
	size_type	erase( const key_type & k );
	// void	erase( iterator first, iterator last );
	void	swap( map & x );

	/* Lookup */
	size_type	count( const key_type & k ) const;
	// iterator	find( const key_type & k );
	// const_iterator	find( const key_type & k ) const;
	// pair<const_iterator, const_iterator>	equal_range( const key_type & k ) const;
	// pair<iterator, iterator>	equal_range( const key_type & k );
	// iterator	lower_bound( const key_type & k );
	// const_iterator	lower_bound( const key_type & k ) const;
	// iterator	upper_bound( const key_type & k );
	// const_iterator	upper_bound( const key_type & k ) const;

	/* Observers */
	key_compare		key_comp( void ) const;
	value_compare	value_comp( void ) const;

private:



};

/* Non-member functions */
template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator == ( const map<Key, T, Compare, Alloc> & lhs,
                 	  const map<Key, T, Compare, Alloc> & rhs );

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator != ( const map<Key, T, Compare, Alloc> & lhs,
                 	  const map<Key, T, Compare, Alloc> & rhs );

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator < ( const map<Key, T, Compare, Alloc> & lhs,
                	  const map<Key, T, Compare, Alloc> & rhs );

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator <= ( const map<Key, T, Compare, Alloc> & lhs,
                 	  const map<Key, T, Compare, Alloc> & rhs );

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator > ( const map<Key, T, Compare, Alloc> & lhs,
                	  const map<Key, T, Compare, Alloc> & rhs );

template <typename Key, typename T, typename Compare, typename Alloc>
bool	operator >= ( const map<Key, T, Compare, Alloc> & lhs,
                 	  const map<Key, T, Compare, Alloc> & rhs );

}

#endif /* __MAP_H__ */
