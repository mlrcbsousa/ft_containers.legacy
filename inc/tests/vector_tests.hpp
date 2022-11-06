/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector_tests.hpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/20 18:02:03 by msousa            #+#    #+#             */
/*   Updated: 2022/11/06 11:38:56 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef __VECTOR_TESTS_H__
# define __VECTOR_TESTS_H__

# include "macros.hpp"

#if defined(STL) //CREATE A REAL STL EXAMPLE
	# include <vector>
	namespace ft = std;
#else
	# include "vector.hpp"
#endif

template <typename T>
void	print_vector(T& v) {
	COUT("[");
	for (typename T::iterator it = v.begin(); it < v.end() - 1; it++) {
		COUT(*it << ", ");
	}
	LOG(v.back() << "]");
}

template <typename T>
void	print_metrics_vector(T& v) {
	LOG("Size: " << v.size());
	LOG("Capacity: " << v.capacity());
	if (v.capacity() < v.size()) {
		throw("Capacity smaller then Size!");
	}
}

typedef std::string	Vector_t;

typedef ft::vector<Vector_t>			Vector;
typedef ft::vector<Vector_t>::iterator	Vector_it;
typedef std::allocator<Vector_t>		Vector_allo;

void	vector_tests( void );


#endif /* __VECTOR_TESTS_H__ */
