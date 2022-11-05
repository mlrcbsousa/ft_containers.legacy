/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TreeIterator.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/04 16:40:14 by msousa            #+#    #+#             */
/*   Updated: 2022/11/05 22:43:42 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __TREE_ITERATOR_H__
# define __TREE_ITERATOR_H__

# include "iterator.hpp"
# include "trees/tree.hpp"

namespace ft {

// ************************************************************************** //
//                      	TreeIterator template                         	  //
// ************************************************************************** //

template <typename T>
class TreeIterator : public ft::iterator<ft::bidirectional_iterator_tag, T> {

	typedef TreeIterator							type;

public:

	/* Inherited from ft::iterator */
	typedef typename TreeIterator::pointer			pointer;
	typedef typename TreeIterator::reference		reference;
	typedef typename TreeIterator::value_type		value_type;
	typedef typename TreeIterator::difference_type	difference_type;

private:

	typedef Node<value_type> *						node_pointer;

public:

	TreeIterator( node_pointer p ) : _p(p) { /* no-op */ }

	/* Getters */
	node_pointer	p( void ) { return _p; }

	/*
	**	Based on https://cplusplus.com/reference/iterator/
	*/

	/* All iterators */
	TreeIterator( type const & src ) { *this = src; }
	~TreeIterator( void ) { /* no-op */ }
	type &	operator = ( type const & rhs ) { _p = rhs._p; return *this; }
	type &	operator ++ ( void ) { if (_p) _p = _p->next(); return *this; }
  	type	operator ++ ( int ) { type tmp(*this); operator++(); return tmp; }

	/* Input iterators */
	bool			operator == ( type const & rhs ) const { return _p == rhs._p; }
	bool			operator != ( type const & rhs ) const { return _p != rhs._p; }
	reference		operator * ( void ) const { return _p->data; }
	pointer			operator -> ( void ) const { return &(_p->data); }

	/* Forward iterators */
	TreeIterator( void ) : _p(NULL) { /* no-op */ }

	/* Bidirectional iterators */
	type &	operator -- ( void ) { if (_p) _p = _p->previous(); return *this; }
  	type	operator -- ( int ) { type tmp(*this); operator--(); return tmp; }

private:

	node_pointer	_p;

};


// ************************************************************************** //
//                       TreeReverseIterator template    	                  //
// ************************************************************************** //

template <class Iterator>
class TreeReverseIterator {

	typedef TreeReverseIterator	type;

public:

	typedef Iterator												iterator_type;
	typedef typename iterator_traits<Iterator>::iterator_category	iterator_category;
	typedef typename iterator_traits<Iterator>::value_type			value_type;
	typedef typename iterator_traits<Iterator>::difference_type		difference_type;
	typedef typename iterator_traits<Iterator>::pointer				pointer;
	typedef typename iterator_traits<Iterator>::reference			reference;

	explicit TreeReverseIterator( iterator_type it ) : current(it) { /* no-op */ }

	/* Getters */
	iterator_type base( void ) const { return current; }

	/*
	**	Based on https://cplusplus.com/reference/iterator/TreeReverseIterator/
	*/

	/* All iterators */
	template <typename U>
	TreeReverseIterator( TreeReverseIterator<U> const & src ) { *this = src; }
	template <typename U>
	type &	operator = ( TreeReverseIterator<U> const & rhs ) { current = rhs.current; return *this; }

	~TreeReverseIterator( void ) { /* no-op */ }
	type &	operator ++ ( void ) { --current; return *this; }
  	type	operator ++ ( int ) { type tmp(*this); operator++(); return tmp; }

	/* Input iterators */
	pointer		operator -> ( void ) const { return &(operator*()); }

	/* Output iterators */
	reference	operator * ( void ) const { return *current; }

	/* Forward iterators */
	TreeReverseIterator( void ) : current(iterator_type()) { /* no-op */ }

	/* Bidirectional iterators */
	type &	operator -- ( void ) { ++current; return *this; }
  	type	operator -- ( int ) { type tmp(*this); operator--(); return tmp; }

protected:
	iterator_type	current;

};

template< typename Iterator1, typename Iterator2 >
bool	operator == ( const TreeReverseIterator<Iterator1> & lhs, const TreeReverseIterator<Iterator2> & rhs )
{ return lhs.base() == rhs.base(); }

template< typename Iterator1, typename Iterator2 >
bool	operator != ( const TreeReverseIterator<Iterator1> & lhs, const TreeReverseIterator<Iterator2> & rhs )
{ return lhs.base() != rhs.base(); }

template< typename Iterator1, typename Iterator2 >
bool	operator < ( const TreeReverseIterator<Iterator1> & lhs, const TreeReverseIterator<Iterator2> & rhs )
{ return lhs.base() > rhs.base(); }

template< typename Iterator1, typename Iterator2 >
bool	operator <= ( const TreeReverseIterator<Iterator1> & lhs, const TreeReverseIterator<Iterator2> & rhs )
{ return lhs.base() >= rhs.base(); }

template< typename Iterator1, typename Iterator2 >
bool	operator > ( const TreeReverseIterator<Iterator1> & lhs, const TreeReverseIterator<Iterator2> & rhs )
{ return lhs.base() < rhs.base(); }

template< typename Iterator1, typename Iterator2 >
bool	operator >= ( const TreeReverseIterator<Iterator1> & lhs, const TreeReverseIterator<Iterator2> & rhs )
{ return lhs.base() <= rhs.base(); }

template< typename Iterator >
TreeReverseIterator<Iterator>
    operator + ( typename TreeReverseIterator<Iterator>::difference_type n,
               	 const TreeReverseIterator<Iterator>& it )
	{ return TreeReverseIterator<Iterator>(it.base() - n); }

template< typename Iterator >
typename TreeReverseIterator<Iterator>::difference_type
    operator - ( const TreeReverseIterator<Iterator>& lhs,
               	 const TreeReverseIterator<Iterator>& rhs )
	{ return rhs.base() - lhs.base(); }

}

#endif /* __TREE_ITERATOR_H__ */
