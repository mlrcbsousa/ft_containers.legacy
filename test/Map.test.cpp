#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "map.hpp"
#include <map>

#include "macros.hpp"

// Types
typedef std::string		key_type;
typedef std::string		mapped_type;

typedef ft::map<key_type, mapped_type>		map_ft;
typedef std::map<key_type, mapped_type>		map_stl;

typedef map_ft::value_type		pair_ft;
typedef map_stl::value_type		pair_stl;

typedef map_ft::iterator	iterator_ft;
typedef map_stl::iterator	iterator_stl;

typedef std::allocator<pair_ft>		allocator_ft;
typedef std::allocator<pair_stl>	allocator_stl;

// Seed data
key_type	k_aaa("k_aaa");
key_type	k_bbb("k_bbb");
key_type	k_ccc("k_ccc");
key_type	k_ddd("k_ddd");
key_type	k_eee("k_eee");
key_type	k_fff("k_fff");

key_type	zzz("zzz");

mapped_type		v_aaa("v_aaa");
mapped_type		v_bbb("v_bbb");
mapped_type		v_ccc("v_ccc");
mapped_type		v_ddd("v_ddd");
mapped_type		v_eee("v_eee");
mapped_type		v_fff("v_fff");


TEST_CASE("swap() - Exchanges the content of the container by the content of x, \
					which is another map object of the same type.") {
	/*
	**	https://en.cppreference.com/w/cpp/container/map/swap
	*/
	map_stl	stl_1;
	map_stl	stl_2;
	map_ft	ft_1;
	map_ft	ft_2;

	ft_1[k_aaa] = stl_1[k_aaa] = v_aaa;
	ft_1[k_bbb] = stl_1[k_bbb] = v_bbb;
	ft_1[k_ccc] = stl_1[k_ccc] = v_ccc;

	ft_2[k_ddd] = stl_2[k_ddd] = v_ddd;
	ft_2[k_eee] = stl_2[k_eee] = v_eee;

	iterator_stl	stl_it1 = ++stl_1.begin();
	iterator_stl	stl_it2 = ++stl_2.begin();
	iterator_ft		ft_it1 = ++ft_1.begin();
	iterator_ft		ft_it2 = ++ft_2.begin();

	mapped_type &	stl_ref1 = stl_1.begin()->second;
	mapped_type &	stl_ref2 = stl_2.begin()->second;
	mapped_type &	ft_ref1 = ft_1.begin()->second;
	mapped_type &	ft_ref2 = ft_2.begin()->second;

	CHECK(stl_1[k_aaa] == ft_1[k_aaa]);
	CHECK(stl_1[k_bbb] == ft_1[k_bbb]);
	CHECK(stl_1[k_ccc] == ft_1[k_ccc]);
	CHECK(stl_2[k_ddd] == ft_2[k_ddd]);
	CHECK(stl_2[k_eee] == ft_2[k_eee]);

	CHECK(stl_it1->second == ft_it1->second);
	CHECK(stl_it2->second == ft_it2->second);
	CHECK(stl_ref1 == ft_ref1);
	CHECK(stl_ref2 == ft_ref2);

	stl_1.swap(stl_2);
	ft_1.swap(ft_2);

	CHECK(stl_1[k_ddd] == ft_1[k_ddd]);
	CHECK(stl_1[k_eee] == ft_1[k_eee]);
	CHECK(stl_2[k_aaa] == ft_2[k_aaa]);
	CHECK(stl_2[k_bbb] == ft_2[k_bbb]);
	CHECK(stl_2[k_ccc] == ft_2[k_ccc]);

	CHECK(stl_it1->second == ft_it1->second);
	CHECK(stl_it2->second == ft_it2->second);
	CHECK(stl_ref1 == ft_ref1);
	CHECK(stl_ref2 == ft_ref2);
}

// TEST_CASE("swap() - function template. Exchanges the content of the container by \
// 					the content of x, which is another map object of the same type.") {
// 	/*
// 	**	https://en.cppreference.com/w/cpp/container/map/swap
// 	*/
// 	map_stl	stl_1;
// 	map_stl	stl_2;
// 	map_ft	ft_1;
// 	map_ft	ft_2;

// 	ft_1[k_aaa] = stl_1[k_aaa] = v_aaa;
// 	ft_1[k_bbb] = stl_1[k_bbb] = v_bbb;
// 	ft_1[k_ccc] = stl_1[k_ccc] = v_ccc;

// 	ft_2[k_ddd] = stl_2[k_ddd] = v_ddd;
// 	ft_2[k_eee] = stl_2[k_eee] = v_eee;

// 	iterator_stl	stl_it1 = ++stl_1.begin();
// 	iterator_stl	stl_it2 = ++stl_2.begin();
// 	iterator_ft		ft_it1 = ++ft_1.begin();
// 	iterator_ft		ft_it2 = ++ft_2.begin();

// 	mapped_type &	stl_ref1 = stl_1.begin()->second;
// 	mapped_type &	stl_ref2 = stl_2.begin()->second;
// 	mapped_type &	ft_ref1 = ft_1.begin()->second;
// 	mapped_type &	ft_ref2 = ft_2.begin()->second;

// 	CHECK(stl_1[k_aaa] == ft_1[k_aaa]);
// 	CHECK(stl_1[k_bbb] == ft_1[k_bbb]);
// 	CHECK(stl_1[k_ccc] == ft_1[k_ccc]);
// 	CHECK(stl_2[k_ddd] == ft_2[k_ddd]);
// 	CHECK(stl_2[k_eee] == ft_2[k_eee]);

// 	CHECK(stl_it1->second == ft_it1->second);
// 	CHECK(stl_it2->second == ft_it2->second);
// 	CHECK(stl_ref1 == ft_ref1);
// 	CHECK(stl_ref2 == ft_ref2);

// 	std::swap(stl_1, stl_2);
// 	ft::swap(ft_1, ft_2);

// 	CHECK(stl_1[k_ddd] == ft_1[k_ddd]);
// 	CHECK(stl_1[k_eee] == ft_1[k_eee]);
// 	CHECK(stl_2[k_aaa] == ft_2[k_aaa]);
// 	CHECK(stl_2[k_bbb] == ft_2[k_bbb]);
// 	CHECK(stl_2[k_ccc] == ft_2[k_ccc]);

// 	CHECK(stl_it1->second == ft_it1->second);
// 	CHECK(stl_it2->second == ft_it2->second);
// 	CHECK(stl_ref1 == ft_ref1);
// 	CHECK(stl_ref2 == ft_ref2);
// }