/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   TreeIterator.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/04 16:40:14 by msousa            #+#    #+#             */
/*   Updated: 2022/11/05 22:02:02 by msousa           ###   ########.fr       */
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

}

#endif /* __TREE_ITERATOR_H__ */
