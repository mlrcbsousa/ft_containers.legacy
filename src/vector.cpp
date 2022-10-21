/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/20 16:35:06 by msousa            #+#    #+#             */
/*   Updated: 2022/10/20 19:08:03 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tests/vector_tests.hpp"

static void	vector_test_constructor( void ) {
	Vector	v;

	LOG("Size is 0: " << (v.size() == 0));
	LOG("Capacity is 0: " << (v.capacity() == 0));
	LOG("Allocator is Vector_allo: " << (v.get_allocator() == Vector_allo()));
}

void	vector_tests( void ) {
	LOG("");
	LOG("");
    vector_test_constructor();
    // vector_test_constructor_copy();
    // vector_test_constructor_range();
    // vector_test_constructor_size();

	// vector_test_assign_range();
    // vector_test_assign();
    // vector_test_assignment();
    // vector_test_at();
    // vector_test_back();
    // vector_test_clear();
    // vector_test_comparisons_eq();
    // vector_test_comparisons_ne();
    // vector_test_comparisons_lt();
    // vector_test_comparisons_le();
    // vector_test_comparisons_gt();
    // vector_test_comparisons_ge();
    // vector_test_empty();
    // vector_test_erase_range();
    // vector_test_erase();
    // vector_test_erase_mixed();
    // vector_test_front();
    // vector_test_get_allocator();
    // vector_test_index_operator();
    // vector_test_insert_range();
    // vector_test_insert_size();
    // vector_test_insert();
    // vector_test_insert_mixed();
    // vector_test_iterator();
    // vector_test_iterator_comparisons();
    // vector_test_riterator();
    // vector_test_riterator_comparisons();
    // vector_test_max_size();
    // vector_test_pop_back();
    // vector_test_push_back();
    // vector_test_reserve();
    // vector_test_resize();
    // vector_test_swap();
}
