/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: msousa <mlrcbsousa@gmail.com>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/10/20 16:35:06 by msousa            #+#    #+#             */
/*   Updated: 2022/11/06 13:20:15 by msousa           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "tests/map_tests.hpp"

// Seed data
Map_t	k_aaa("k_aaa");
Map_t	k_bbb("k_bbb");
Map_t	k_ccc("k_ccc");
Map_t	k_ddd("k_ddd");
Map_t	k_eee("k_eee");
Map_t	k_fff("k_fff");

Map_t	zzz("zzz");

Map_t	v_aaa("v_aaa");
Map_t	v_bbb("v_bbb");
Map_t	v_ccc("v_ccc");
Map_t	v_ddd("v_ddd");
Map_t	v_eee("v_eee");
Map_t	v_fff("v_fff");

static void	map_test_constructor( void ) {
	CASE("Constructor - default");

	Map	m;

	LOG(SPEC(m.size() == 0) << "Size is 0");
	LOG(SPEC(m.get_allocator() == Map_allo()) << "Allocator is Map_allo");
	LOG("");
}

static void	map_test_constructor_copy( void ) {
	CASE("Constructor - copy");

	Map	src;

	src[k_aaa] = v_aaa;
	src[k_bbb] = v_bbb;
	src[k_ccc] = v_ccc;
	src[k_ddd] = v_ddd;
	src[k_eee] = v_eee;
	src[k_fff] = v_fff;

	Map	m(src);

	print_map(m);

	LOG(SPEC(m.size() == 6) << "Size is 6");
	LOG(SPEC(m.get_allocator() == Map_allo()) << "Allocator is Map_allo");
	LOG("");
}

static void	map_test_constructor_range( void ) {
	CASE("Constructor - range");

	Map	src;

	src[k_aaa] = v_aaa;
	src[k_bbb] = v_bbb;
	src[k_ccc] = v_ccc;
	src[k_ddd] = v_ddd;
	src[k_eee] = v_eee;
	src[k_fff] = v_fff;

	Map	m(src.begin(), src.end());

	print_map(m);

	LOG(SPEC(m.size() == 6) << "Size is 6");
	LOG(SPEC(m.get_allocator() == Map_allo()) << "Allocator is Map_allo");
	LOG("");
}

static void	map_test_iterator( void ) {
	CASE("Iterators");

	Map_t	words[6] = { k_aaa, k_bbb, k_ccc, k_ddd, k_eee, k_fff };
	Map		m;

	m[k_aaa] = v_aaa;
	m[k_bbb] = v_bbb;
	m[k_ccc] = v_ccc;
	m[k_ddd] = v_ddd;
	m[k_eee] = v_eee;
	m[k_fff] = v_fff;

	int	i = 0;
	for (Map_it it = m.begin() ; it != m.end(); ++it, i++) {
		LOG(SPEC(it->second == m[words[i]]) << "it->second == " << words[i]);
	}
	LOG("");
}

static void	map_test_riterator( void ) {
	CASE("Iterators - reverse");

	Map_t	words[6] = { k_aaa, k_bbb, k_ccc, k_ddd, k_eee, k_fff };
	Map		m;

	m[k_aaa] = v_aaa;
	m[k_bbb] = v_bbb;
	m[k_ccc] = v_ccc;
	m[k_ddd] = v_ddd;
	m[k_eee] = v_eee;
	m[k_fff] = v_fff;

	int	i = 5;
	for (Map::reverse_iterator it = m.rbegin() ; it != m.rend(); ++it, i--) {
		LOG(SPEC(it->second == m[words[i]]) << "it->second == " << words[i]);
	}
	LOG("");
}

static void	map_test_empty( void ) {
	CASE("Empty");

	Map	m;

	LOG(SPEC(m.empty()) << "map is empty");
	LOG("");
}

static void	map_test_max_size( void ) {
	CASE("Max Size");

	Map	m;

	LOG(SPEC(m.max_size()) << "max_size is big number");
	LOG("");
}

static void	map_test_at( void ) {
	CASE("At");

	Map	m;

	m[k_aaa] = "_";
	m[k_bbb] = "_";
	m[k_ccc] = "_";
	m[k_ddd] = "_";
	m[k_eee] = "_";
	m[k_fff] = "_";

	m.at(k_aaa) = v_aaa;
	m.at(k_bbb) = v_bbb;
	m.at(k_ccc) = v_ccc;
	m.at(k_ddd) = v_ddd;
	m.at(k_eee) = v_eee;
	m.at(k_fff) = v_fff;

	LOG(SPEC(m.at(k_aaa) == "v_aaa") << "m.at(k_aaa) == v_aaa");
	LOG(SPEC(m.at(k_bbb) == "v_bbb") << "m.at(k_bbb) == v_bbb");
	LOG(SPEC(m.at(k_ccc) == "v_ccc") << "m.at(k_ccc) == v_ccc");
	LOG(SPEC(m.at(k_ddd) == "v_ddd") << "m.at(k_ddd) == v_ddd");
	LOG(SPEC(m.at(k_eee) == "v_eee") << "m.at(k_eee) == v_eee");
	LOG(SPEC(m.at(k_fff) == "v_fff") << "m.at(k_fff) == v_fff");

	print_metrics_map(m);

	try {
		Map_t	a = m.at(zzz);
	}
	catch(const std::out_of_range& e) {
		LOG(SPEC(std::string(e.what()) == "map::at:  key not found") << "std::string(e.what()) == map::at:  key not found");
	}

	LOG("");
}

static void	map_test_index_operator( void ) {
	CASE("Operator []");

	Map	m;

	m[k_aaa] = v_aaa;
	m[k_bbb] = v_bbb;
	m[k_ccc] = v_ccc;
	m[k_ddd] = v_ddd;
	m[k_eee] = v_eee;
	m[k_fff] = v_fff;

	LOG(SPEC(m[k_aaa] == "v_aaa") << "m[k_aaa] == v_aaa");
	LOG(SPEC(m[k_bbb] == "v_bbb") << "m[k_bbb] == v_bbb");
	LOG(SPEC(m[k_ccc] == "v_ccc") << "m[k_ccc] == v_ccc");
	LOG(SPEC(m[k_ddd] == "v_ddd") << "m[k_ddd] == v_ddd");
	LOG(SPEC(m[k_eee] == "v_eee") << "m[k_eee] == v_eee");
	LOG(SPEC(m[k_fff] == "v_fff") << "m[k_fff] == v_fff");

	print_metrics_map(m);

	LOG("");
}

static void	map_test_erase_single( void ) {
	CASE("Erase - single");

	Map	m;

	m[k_aaa] = v_aaa;
	m[k_bbb] = v_bbb;
	m[k_ccc] = v_ccc;
	m[k_ddd] = v_ddd;
	m[k_eee] = v_eee;
	m[k_fff] = v_fff;

	// erase with position
	m.erase(m.begin());

	// erase with key
	m.erase(k_bbb);

	print_map(m);
	print_metrics_map(m);

	LOG("");
}

static void	map_test_erase_range( void ) {
	CASE("Erase - range");

	Map	m;

	m[k_aaa] = v_aaa;
	m[k_bbb] = v_bbb;
	m[k_ccc] = v_ccc;
	m[k_ddd] = v_ddd;
	m[k_eee] = v_eee;
	m[k_fff] = v_fff;

	// erase the first 2 elements
	m.erase(m.begin(), ++(++m.begin()));

	print_map(m);
	print_metrics_map(m);

	LOG("");
}

static void	map_test_swap( void ) {
	CASE("Swap");

	Map	m_1;
	Map	m_2;

	m_1[k_aaa] = v_aaa;
	m_1[k_bbb] = v_bbb;
	m_1[k_ccc] = v_ccc;

	m_2[k_ddd] = v_ddd;
	m_2[k_eee] = v_eee;

	Map_it	m_it1 = ++m_1.begin();
	Map_it	m_it2 = ++m_2.begin();

	Map_t &	m_ref1 = m_1.begin()->second;
	Map_t &	m_ref2 = m_2.begin()->second;

	print_map(m_1);
	print_map(m_2);

	LOG(SPEC(m_it1->second == "v_bbb") << "m_it1->second == v_bbb");
	LOG(SPEC(m_it2->second == "v_eee") << "m_it2->second == v_eee");
	LOG(SPEC(m_ref1 == "v_aaa") << "m_ref1 == v_aaa");
	LOG(SPEC(m_ref2 == "v_ddd") << "m_ref2 == v_ddd");

	m_1.swap(m_2);

	print_map(m_1);
	print_map(m_2);

	LOG(SPEC(m_it1->second == "v_bbb") << "m_it1->second == v_bbb");
	LOG(SPEC(m_it2->second == "v_eee") << "m_it2->second == v_eee");
	LOG(SPEC(m_ref1 == "v_aaa") << "m_ref1 == v_aaa");
	LOG(SPEC(m_ref2 == "v_ddd") << "m_ref2 == v_ddd");

	ft::swap(m_1, m_2);

	print_map(m_1);
	print_map(m_2);

	LOG(SPEC(m_it1->second == "v_bbb") << "m_it1->second == v_bbb");
	LOG(SPEC(m_it2->second == "v_eee") << "m_it2->second == v_eee");
	LOG(SPEC(m_ref1 == "v_aaa") << "m_ref1 == v_aaa");
	LOG(SPEC(m_ref2 == "v_ddd") << "m_ref2 == v_ddd");
	LOG("");
}

// static void	map_test_insert_range( void ) {
// 	CASE("Insert - range");

// 	Map		m(2, "100");
// 	Map_t	words[4] = {"foo", "bar", "bazz", "buzz"};

// 	m.insert(m.begin(), words, words + 4);

// 	print_map(m);
// 	print_metrics_map(m);

// 	LOG("");
// }

// static void	map_test_insert_single( void ) {
// 	CASE("Insert - fill & single");

// 	Map		m(2, "100");
// 	Map_it	it_ft = m.insert(m.begin(), "200");

// 	m.insert(it_ft, 2, "300");

// 	print_map(m);
// 	print_metrics_map(m);

// 	LOG("");
// }

// static void	map_test_clear( void ) {
// 	CASE("Clear");

// 	Map_t	words[4] = {"foo", "bar", "bazz", "buzz"};
// 	Map		m(words, words + 4);

// 	m.clear();

// 	print_metrics_map(m);

// 	LOG("");
// }

// static void	map_test_get_allocator( void ) {
// 	CASE("Get allocator");

// 	Map	m;

// 	LOG(SPEC(m.get_allocator() == Map_allo()) << "m.get_allocator() == Map_allo()");
// 	LOG("");
// }

// static void	map_test_count( void ) {
// 	CASE("Count");

// 	Map	m;

// 	LOG(SPEC(m.count() == Map_allo()) << "m.count() == Map_allo()");
// 	LOG("");
// }

// static void	map_test_bounds( void ) {
// 	CASE("Bounds");

// 	Map	m;

// 	LOG(SPEC(m.bounds() == Map_allo()) << "m.bounds() == Map_allo()");
// 	LOG("");
// }

// static void	map_test_equality( void ) {
// 	CASE("Equality");

// 	Map_t	words[4] = {"foo", "bar", "bazz", "buzz"};
// 	Map		m_1(words, words + 4);
// 	Map		m_2(words, words + 4);

// 	LOG(SPEC(m_1 == m_2) << "m_1 == m_2");
// 	LOG("");
// }

// static void	map_test_inequality( void ) {
// 	CASE("Inequality");

// 	Map_t	words[4] = {"foo", "bar", "bazz", "buzz"};
// 	Map		m_1(words, words + 4);
// 	Map		m_2;

// 	LOG(SPEC(m_1 != m_2) << "m_1 != m_2");
// 	LOG("");
// }

// static void	map_test_inequality_comparisons( void ) {
// 	CASE("Inequality - comparisons");

// 	Map	m_1(3, "100");
// 	Map	m_2(2, "200");

// 	LOG(SPEC(m_1 < m_2) << "m_1 < m_2");
// 	LOG(SPEC(m_1 <= m_2) << "m_1 <= m_2");

// 	m_1	= Map(2, "200");
// 	m_2 = Map(3, "100");

// 	LOG(SPEC(m_1 > m_2) << "m_1 > m_2");
// 	LOG(SPEC(m_1 >= m_2) << "m_1 >= m_2");
// 	LOG("");
// }

void	map_tests( void ) {
    map_test_constructor();
    map_test_constructor_copy();
    map_test_constructor_range();
    map_test_iterator();
    map_test_riterator();
    map_test_empty();
    map_test_max_size();
    map_test_at();
    map_test_index_operator();
    map_test_erase_single();
    map_test_erase_range();
    map_test_swap();
    // map_test_insert_range();
    // map_test_insert_single();
    // map_test_clear();
    // map_test_get_allocator();
    // map_test_count();
    // map_test_bounds();
    // map_test_equality();
    // map_test_inequality();
    // map_test_inequality_comparisons();
}
