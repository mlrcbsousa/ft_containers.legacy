/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/20 16:35:06 by msousa            #+#    #+#             */
/*   Updated: 2022/12/17 01:52:50 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tests/vector_tests.hpp"

static void	vector_test_constructor( void ) {
	CASE("Constructor - default");

	Vector	v;

	LOG(SPEC(v.size() == 0) << "Size is 0");
	LOG(SPEC(v.capacity() == 0) << "Capacity is 0");
	LOG(SPEC(v.get_allocator() == Vector_allo()) << "Allocator is Vector_allo");
	LOG("");
}

static void	vector_test_constructor_copy( void ) {
	CASE("Constructor - copy");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		src(words, words + 4);
	Vector		v(src);

	print_vector(v);

	LOG(SPEC(v.size() == 4) << "Size is 4");
	LOG(SPEC(v.capacity() == 4) << "Capacity is 4");
	LOG(SPEC(v.get_allocator() == Vector_allo()) << "Allocator is Vector_allo");
	LOG("");
}

static void	vector_test_constructor_range( void ) {
	CASE("Constructor - range");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		src(words, words + 4);
	Vector		v(src.begin(), src.end());

	print_vector(v);

	LOG(SPEC(v.size() == 4) << "Size is 4");
	LOG(SPEC(v.capacity() == 4) << "Capacity is 4");
	LOG(SPEC(v.get_allocator() == Vector_allo()) << "Allocator is Vector_allo");
	LOG("");
}

static void	vector_test_constructor_fill( void ) {
	CASE("Constructor - fill");

	Vector	v(4, "100");

	print_vector(v);

	LOG(SPEC(v.size() == 4) << "Size is 4");
	LOG(SPEC(v.capacity() == 4) << "Capacity is 4");
	LOG(SPEC(v.get_allocator() == Vector_allo()) << "Allocator is Vector_allo");
	LOG("");
}

static void	vector_test_iterator( void ) {
	CASE("Iterators");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);

	int	i = 0;
	for (Vector_it it = v.begin() ; it != v.end(); ++it, i++) {
		LOG(SPEC(*it == words[i]) << "*it == " << words[i]);
	}
	LOG("");
}

static void	vector_test_riterator( void ) {
	CASE("Iterators - reverse");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);

	int	i = 3;
	for (Vector::reverse_iterator it = v.rbegin() ; it != v.rend(); ++it, i--) {
		LOG(SPEC(*it == words[i]) << "*it == " << words[i]);
	}
	LOG("");
}

static void	vector_test_empty( void ) {
	CASE("Empty");

	Vector	v;

	LOG(SPEC(v.empty()) << "vector is empty");
	LOG("");
}

static void	vector_test_max_size( void ) {
	CASE("Max Size");

	Vector	v;

	LOG(SPEC(v.max_size()) << "max_size is big number");
	LOG("");
}

static void	vector_test_resize( void ) {
	CASE("Resize");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);

	v.resize(2);
	v.resize(4, "100");
	v.resize(6);

	print_vector(v);
	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_reserve( void ) {
	CASE("Reserve");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);

	v.reserve(13);

	LOG(SPEC(v.capacity() == 13) << "Capacity is 13");
	LOG("");
}

static void	vector_test_at( void ) {
	CASE("At");

	Vector	v(3);

	v.at(0) = "foo";
	v.at(1) = "bar";
	v.at(2) = "buzz";

	LOG(SPEC(v.at(0) == "foo") << "v.at(0) == foo");
	LOG(SPEC(v.at(1) == "bar") << "v.at(1) == bar");
	LOG(SPEC(v.at(2) == "buzz") << "v.at(2) == buzz");

	print_metrics_vector(v);

	try {
		Vector_t a = v.at(3);
	}
	catch(const std::out_of_range& e) {
		LOG(e.what());
		LOG(SPEC(std::string(e.what()) == "vector") << "std::string(e.what()) == vector");
	}

	LOG("");
}

static void	vector_test_index_operator( void ) {
	CASE("Operator []");

	Vector	v(3);

	v[0] = "foo";
	v[1] = "bar";
	v[2] = "buzz";

	LOG(SPEC(v[0] == "foo") << "v[0] == foo");
	LOG(SPEC(v[1] == "bar") << "v[1] == bar");
	LOG(SPEC(v[2] == "buzz") << "v[2] == buzz");

	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_front( void ) {
	CASE("Front");

	Vector_t	words[3] = {"foo", "bar", "bazz"};
	Vector		v(words, words + 3);

	v.front() = "buzz";

	LOG(SPEC(v.front() == "buzz") << "v.front() == buzz");
	LOG("");
}

static void	vector_test_back( void ) {
	CASE("Back");

	Vector_t	words[3] = {"foo", "bar", "bazz"};
	Vector		v(words, words + 3);

	v.back() = "buzz";

	LOG(SPEC(v.back() == "buzz") << "v.back() == buzz");
	LOG("");
}

static void	vector_test_data( void ) {
	CASE("Data");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);

	Vector_t *	p = v.data();

	*p = "10";
	++p;
	*p = "20";
	p[2] = "100";

	print_vector(v);

	LOG("");
}

static void	vector_test_erase_fill( void ) {
	CASE("Erase - single");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);

	// erase the 3rd element
	v.erase(v.begin() + 2);

	print_vector(v);
	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_erase_range( void ) {
	CASE("Erase - range");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);

	// erase the first 2 elements
	v.erase(v.begin(), v.begin() + 2);

	print_vector(v);
	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_pop_back( void ) {
	CASE("Pop back");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);

	v.pop_back();

	print_vector(v);
	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_push_back( void ) {
	CASE("Push back");

	Vector		v;

	v.push_back("1");

	print_vector(v);
	print_metrics_vector(v);

	v.push_back("2");

	print_vector(v);
	print_metrics_vector(v);

	v.push_back("3");

	print_vector(v);
	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_swap( void ) {
	CASE("Swap");

	Vector_t	numbers_1[3] = {"1", "2", "3"};
	Vector_t	numbers_2[2] = {"4", "5"};

	Vector	v_1(numbers_1, numbers_1 + 3);
	Vector	v_2(numbers_2, numbers_2 + 2);

	Vector_it	v_it1 = v_1.begin() + 1;
	Vector_it	v_it2 = v_2.begin() + 1;

	Vector_t &	v_ref1 = v_1.front();
	Vector_t &	v_ref2 = v_2.front();

	print_vector(v_1);
	print_vector(v_2);

	LOG(SPEC(*v_it1 == "2") << "*v_it1 == 2");
	LOG(SPEC(*v_it2 == "5") << "*v_it2 == 5");
	LOG(SPEC(v_ref1 == "1") << "v_ref1 == 1");
	LOG(SPEC(v_ref2 == "4") << "v_ref2 == 4");

	v_1.swap(v_2);

	print_vector(v_1);
	print_vector(v_2);

	LOG(SPEC(*v_it1 == "2") << "*v_it1 == 2");
	LOG(SPEC(*v_it2 == "5") << "*v_it2 == 5");
	LOG(SPEC(v_ref1 == "1") << "v_ref1 == 1");
	LOG(SPEC(v_ref2 == "4") << "v_ref2 == 4");

	ft::swap(v_1, v_2);

	print_vector(v_1);
	print_vector(v_2);

	LOG(SPEC(*v_it1 == "2") << "*v_it1 == 2");
	LOG(SPEC(*v_it2 == "5") << "*v_it2 == 5");
	LOG(SPEC(v_ref1 == "1") << "v_ref1 == 1");
	LOG(SPEC(v_ref2 == "4") << "v_ref2 == 4");
	LOG("");
}

static void	vector_test_assign_range( void ) {
	CASE("Assign - range");

	Vector		v(2, "100");
	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};

	v.assign(words, words + 4);

	print_vector(v);
	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_assign_fill( void ) {
	CASE("Assign - fill");

	Vector	v(2, "100");

	v.assign(4, "300");

	print_vector(v);
	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_insert_range( void ) {
	CASE("Insert - range");

	Vector		v(2, "100");
	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};

	v.insert(v.begin(), words, words + 4);

	print_vector(v);
	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_insert_fill( void ) {
	CASE("Insert - fill & single");

	Vector		v(2, "100");
	Vector_it	it_ft = v.insert(v.begin(), "200");

	v.insert(it_ft, 2, "300");

	print_vector(v);
	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_clear( void ) {
	CASE("Clear");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v(words, words + 4);

	v.clear();

	print_metrics_vector(v);

	LOG("");
}

static void	vector_test_get_allocator( void ) {
	CASE("Get allocator");

	Vector	v;

	LOG(SPEC(v.get_allocator() == Vector_allo()) << "v.get_allocator() == Vector_allo()");
	LOG("");
}

static void	vector_test_equality( void ) {
	CASE("Equality");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v_1(words, words + 4);
	Vector		v_2(words, words + 4);

	LOG(SPEC(v_1 == v_2) << "v_1 == v_2");
	LOG("");
}

static void	vector_test_inequality( void ) {
	CASE("Inequality");

	Vector_t	words[4] = {"foo", "bar", "bazz", "buzz"};
	Vector		v_1(words, words + 4);
	Vector		v_2;

	LOG(SPEC(v_1 != v_2) << "v_1 != v_2");
	LOG("");
}

static void	vector_test_inequality_comparisons( void ) {
	CASE("Inequality - comparisons");

	Vector	v_1(3, "100");
	Vector	v_2(2, "200");

	LOG(SPEC(v_1 < v_2) << "v_1 < v_2");
	LOG(SPEC(v_1 <= v_2) << "v_1 <= v_2");

	v_1	= Vector(2, "200");
	v_2 = Vector(3, "100");

	LOG(SPEC(v_1 > v_2) << "v_1 > v_2");
	LOG(SPEC(v_1 >= v_2) << "v_1 >= v_2");
	LOG("");
}

void	vector_tests( void ) {
    vector_test_constructor();
    vector_test_constructor_copy();
    vector_test_constructor_range();
    vector_test_constructor_fill();
    vector_test_iterator();
    vector_test_riterator();
    vector_test_empty();
    vector_test_max_size();
    vector_test_resize();
    vector_test_reserve();
    vector_test_at();
    vector_test_index_operator();
    vector_test_front();
    vector_test_back();
    vector_test_data();
    vector_test_erase_fill();
    vector_test_erase_range();
    vector_test_pop_back();
    vector_test_push_back();
    vector_test_swap();
	vector_test_assign_range();
    vector_test_assign_fill();
    vector_test_insert_range();
    vector_test_insert_fill();
    vector_test_clear();
    vector_test_get_allocator();
    vector_test_equality();
    vector_test_inequality();
    vector_test_inequality_comparisons();
}
