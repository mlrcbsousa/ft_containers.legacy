#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "map.hpp"
#include <map>

#include "macros.hpp"

// Types
typedef std::string		key_type;
typedef std::string		mapped_type;

typedef ft::pair<const key_type, mapped_type>	pair_ft;
typedef std::pair<const key_type, mapped_type>	pair_stl;

typedef ft::map<key_type, mapped_type>		map_ft;
typedef std::map<key_type, mapped_type>		map_stl;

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


// Map constructor

TEST_CASE("Default - Constructs an empty container, with no elements.") {
	map_ft	ft;
	map_stl	stl;

	CHECK(ft.size() == 0);
	CHECK(ft.get_allocator() == allocator_ft());

	CHECK(ft.size() == stl.size());
}

TEST_CASE("Range - Constructs a container with as many elements as the range \
				   [first,last), with each element constructed from its corresponding \
				   element in that range.") {
	/*
	**	https://stackoverflow.com/questions/71960740/c-pointer-to-iterator
	*/
	map_ft	src_ft;
	map_stl	src_stl;

	src_ft[k_aaa] = src_stl[k_aaa] = v_aaa;
	src_ft[k_bbb] = src_stl[k_bbb] = v_bbb;
	src_ft[k_ccc] = src_stl[k_ccc] = v_ccc;
	src_ft[k_ddd] = src_stl[k_ddd] = v_ddd;
	src_ft[k_eee] = src_stl[k_eee] = v_eee;
	src_ft[k_fff] = src_stl[k_fff] = v_fff;

	map_ft	ft(src_ft.begin(), src_ft.end());
	map_stl	stl(src_stl.begin(), src_stl.end());

	CHECK(ft.size() == 6);
	CHECK(ft.get_allocator() == allocator_ft());

	CHECK(ft.size() == stl.size());

	CHECK(ft[k_aaa] == stl[k_aaa]);
	CHECK(ft[k_bbb] == stl[k_bbb]);
	CHECK(ft[k_ccc] == stl[k_ccc]);
	CHECK(ft[k_ddd] == stl[k_ddd]);
	CHECK(ft[k_eee] == stl[k_eee]);
	CHECK(ft[k_fff] == stl[k_fff]);
}

TEST_CASE("Copy - Constructs a container with a copy of each of the elements \
				  in x.") {
	map_ft	src_ft;
	map_stl	src_stl;

	src_ft[k_aaa] = src_stl[k_aaa] = v_aaa;
	src_ft[k_bbb] = src_stl[k_bbb] = v_bbb;
	src_ft[k_ccc] = src_stl[k_ccc] = v_ccc;
	src_ft[k_ddd] = src_stl[k_ddd] = v_ddd;
	src_ft[k_eee] = src_stl[k_eee] = v_eee;
	src_ft[k_fff] = src_stl[k_fff] = v_fff;

	map_ft	ft(src_ft);
	map_stl	stl(src_stl);

	CHECK(ft.size() == 6);
	CHECK(ft.get_allocator() == allocator_ft());

	CHECK(ft.size() == stl.size());

	CHECK(ft[k_aaa] == stl[k_aaa]);
	CHECK(ft[k_bbb] == stl[k_bbb]);
	CHECK(ft[k_ccc] == stl[k_ccc]);
	CHECK(ft[k_ddd] == stl[k_ddd]);
	CHECK(ft[k_eee] == stl[k_eee]);
	CHECK(ft[k_fff] == stl[k_fff]);
}


// Map iterators

TEST_CASE("begin() 	- Returns an iterator pointing to the first element in the map.\
		   end() 	- Returns an iterator pointing to the last element in the map.") {
	map_ft	ft;
	map_stl	stl;

	ft[k_aaa] = stl[k_aaa] = v_aaa;
	ft[k_bbb] = stl[k_bbb] = v_bbb;
	ft[k_ccc] = stl[k_ccc] = v_ccc;
	ft[k_ddd] = stl[k_ddd] = v_ddd;
	ft[k_eee] = stl[k_eee] = v_eee;
	ft[k_fff] = stl[k_fff] = v_fff;

	std::string		strings[6] = { k_aaa, k_bbb, k_ccc, k_ddd, k_eee, k_fff };

	int	i = 0;
	for (iterator_ft it = ft.begin(); it != ft.end(); ++it, i++) {
		CHECK(it->second == stl[strings[i]]);
	}
}

TEST_CASE("rbegin()	- Returns a reverse iterator pointing to the last element in\
					  the map (i.e., its reverse beginning).\
		   rend() 	- Returns a reverse iterator pointing to the theoretical \
					  element preceding the first element in the map (which is \
					  considered its reverse end).") {
	map_ft	ft;
	map_stl	stl;

	ft[k_aaa] = stl[k_aaa] = v_aaa;
	ft[k_bbb] = stl[k_bbb] = v_bbb;
	ft[k_ccc] = stl[k_ccc] = v_ccc;
	ft[k_ddd] = stl[k_ddd] = v_ddd;
	ft[k_eee] = stl[k_eee] = v_eee;
	ft[k_fff] = stl[k_fff] = v_fff;

	std::string		strings[6] = { k_aaa, k_bbb, k_ccc, k_ddd, k_eee, k_fff };

	int	i = 5;
	for (map_ft::reverse_iterator it = ft.rbegin() ; it != ft.rend(); ++it, i--) {
		CHECK(it->second == stl[strings[i]]);
	}
}


// Map capacity

TEST_CASE("empty() - Returns whether the map is empty.") {
	map_ft	ft;
	map_stl	stl;

	CHECK(ft.empty());
	CHECK(ft.empty() == stl.empty());
}

TEST_CASE("max_size() - Returns the maximum number of elements that the map can hold.") {
	map_ft	ft;
	map_stl	stl;

	CHECK(ft.max_size() == stl.max_size());
}


// Map element access

TEST_CASE("at() - Returns a reference to the element at position n in the map.") {
	map_ft	ft;
	map_stl	stl;

	ft[k_aaa] = stl[k_aaa] = "_";
	ft[k_bbb] = stl[k_bbb] = "_";
	ft[k_ccc] = stl[k_ccc] = "_";
	ft[k_ddd] = stl[k_ddd] = "_";
	ft[k_eee] = stl[k_eee] = "_";
	ft[k_fff] = stl[k_fff] = "_";

	ft.at(k_aaa) = stl.at(k_aaa) = v_aaa;
	ft.at(k_bbb) = stl.at(k_bbb) = v_bbb;
	ft.at(k_ccc) = stl.at(k_ccc) = v_ccc;
	ft.at(k_ddd) = stl.at(k_ddd) = v_ddd;
	ft.at(k_eee) = stl.at(k_eee) = v_eee;
	ft.at(k_fff) = stl.at(k_fff) = v_fff;

	CHECK(ft.at(k_aaa) == stl.at(k_aaa));
	CHECK(ft.at(k_bbb) == stl.at(k_bbb));
	CHECK(ft.at(k_ccc) == stl.at(k_ccc));
	CHECK(ft.at(k_ddd) == stl.at(k_ddd));
	CHECK(ft.at(k_eee) == stl.at(k_eee));
	CHECK(ft.at(k_fff) == stl.at(k_fff));

	CHECK_THROWS(mapped_type a = ft.at(zzz));
	try {
		mapped_type	a = ft.at(zzz);
	}
	catch(const std::out_of_range& e) {
		CHECK(std::string(e.what()) == "map::at:  key not found");
	}
}

TEST_CASE("operator[] - Returns a reference to the element at position n in the map.") {
	map_ft	ft;
	map_stl	stl;

	ft[k_aaa] = stl[k_aaa] = v_aaa;
	ft[k_bbb] = stl[k_bbb] = v_bbb;
	ft[k_ccc] = stl[k_ccc] = v_ccc;
	ft[k_ddd] = stl[k_ddd] = v_ddd;
	ft[k_eee] = stl[k_eee] = v_eee;
	ft[k_fff] = stl[k_fff] = v_fff;

	CHECK(ft[k_aaa] == stl[k_aaa]);
	CHECK(ft[k_bbb] == stl[k_bbb]);
	CHECK(ft[k_ccc] == stl[k_ccc]);
	CHECK(ft[k_ddd] == stl[k_ddd]);
	CHECK(ft[k_eee] == stl[k_eee]);
	CHECK(ft[k_fff] == stl[k_fff]);
}


// Map modifiers

TEST_CASE("erase() single - ") {
	map_ft	ft;
	map_stl	stl;

	ft[k_aaa] = stl[k_aaa] = v_aaa;
	ft[k_bbb] = stl[k_bbb] = v_bbb;
	ft[k_ccc] = stl[k_ccc] = v_ccc;
	ft[k_ddd] = stl[k_ddd] = v_ddd;
	ft[k_eee] = stl[k_eee] = v_eee;
	ft[k_fff] = stl[k_fff] = v_fff;

	// erase the 1st element
	stl.erase(stl.begin());
	ft.erase(ft.begin());

	CHECK(ft[k_bbb] == stl[k_bbb]);
	CHECK(ft[k_ccc] == stl[k_ccc]);
	CHECK(ft[k_ddd] == stl[k_ddd]);
	CHECK(ft[k_eee] == stl[k_eee]);
	CHECK(ft[k_fff] == stl[k_fff]);

	CHECK(ft.begin()->first == stl.begin()->first);
	CHECK(ft.size() == stl.size());

	stl.erase(k_bbb);
	ft.erase(k_bbb);

	CHECK(ft[k_ccc] == stl[k_ccc]);
	CHECK(ft[k_ddd] == stl[k_ddd]);
	CHECK(ft[k_eee] == stl[k_eee]);
	CHECK(ft[k_fff] == stl[k_fff]);

	CHECK(ft.begin()->first == stl.begin()->first);
	CHECK(ft.size() == stl.size());
}

TEST_CASE("erase() range - ") {
	map_ft	ft;
	map_stl	stl;

	ft[k_aaa] = stl[k_aaa] = v_aaa;
	ft[k_bbb] = stl[k_bbb] = v_bbb;
	ft[k_ccc] = stl[k_ccc] = v_ccc;
	ft[k_ddd] = stl[k_ddd] = v_ddd;
	ft[k_eee] = stl[k_eee] = v_eee;
	ft[k_fff] = stl[k_fff] = v_fff;

	// erase the first 2 elements
	stl.erase(stl.begin(), ++stl.begin());
	ft.erase(ft.begin(), ++ft.begin());

	CHECK(ft[k_ccc] == stl[k_ccc]);
	CHECK(ft[k_ddd] == stl[k_ddd]);
	CHECK(ft[k_eee] == stl[k_eee]);
	CHECK(ft[k_fff] == stl[k_fff]);

	CHECK(ft.begin()->first == stl.begin()->first);
	CHECK(ft.size() == stl.size());
}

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

TEST_CASE("swap() - function template. Exchanges the content of the container by \
					the content of x, which is another map object of the same type.") {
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

	std::swap(stl_1, stl_2);
	ft::swap(ft_1, ft_2);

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

// TEST_CASE("insert() single - The map is extended by inserting new elements \
// 					before the element at the specified position, effectively \
// 					increasing the container size by the number of elements inserted.") {
// 	// DONE: uses fill template with 1 as second argument
// }

// TEST_CASE("insert() fill - ") {
// 	map_ft	ft(2, "100");
// 	map_stl	stl(2, "100");

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);

// 	iterator_ft		it_ft = ft.insert(ft.begin(), "200");
// 	iterator_stl	it_stl = stl.insert(stl.begin(), "200");

// 	ft.insert(it_ft, 2, "300");
// 	stl.insert(it_stl, 2, "300");

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// 	CHECK(ft[4] == stl[4]);
// }

// TEST_CASE("insert() range - Iterators specifying a range of elements. Copies of \
// 							the elements in the range [first,last) are inserted \
// 							at position (in the same order).") {
// 	map_ft	ft(2, "100");
// 	map_stl	stl(2, "100");
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};

// 	ft.insert(ft.begin(), words, words + 4);
// 	stl.insert(stl.begin(), words, words + 4);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// 	CHECK(ft[4] == stl[4]);
// 	CHECK(ft[5] == stl[5]);
// }

TEST_CASE("clear() - Removes all elements from the map (which are destroyed),\
					 leaving the container with a size of 0.") {
	map_ft	ft;
	map_stl	stl;

	ft[k_aaa] = stl[k_aaa] = v_aaa;
	ft[k_bbb] = stl[k_bbb] = v_bbb;
	ft[k_ccc] = stl[k_ccc] = v_ccc;
	ft[k_ddd] = stl[k_ddd] = v_ddd;
	ft[k_eee] = stl[k_eee] = v_eee;
	ft[k_fff] = stl[k_fff] = v_fff;

	stl.clear();
	ft.clear();

	CHECK(ft.size() == stl.size());
}


// Map allocator

TEST_CASE("get_allocator() - Returns a copy of the allocator object associated \
							 with the map.") {
	map_ft	ft;

	CHECK(ft.get_allocator() == allocator_ft());
}


// // Map relational operators

// TEST_CASE("Non-member functions - relational operators.") {

// 	SUBCASE("Supports equality comparisons") {
// 		type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 		map_ft	ft_1(words, words + 4);
// 		map_stl	stl_1(words, words + 4);
// 		map_ft	ft_2(words, words + 4);
// 		map_stl	stl_2(words, words + 4);

// 		CHECK(ft_1 == ft_2);
// 		CHECK(stl_1 == stl_2);
//     }

// 	SUBCASE("Supports inequality comparisons") {
// 		type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 		map_ft	ft_1(words, words + 4);
// 		map_stl	stl_1(words, words + 4);
// 		map_ft	ft_2;
// 		map_stl	stl_2;

// 		CHECK(ft_1 != ft_2);
// 		CHECK(stl_1 != stl_2);
//     }

// 	SUBCASE("Supports inequality comparisons (<, >, <= and >=)") {
// 		map_ft	ft_1(3, "100");
// 		map_stl	stl_1(3, "100");
// 		map_ft	ft_2(2, "200");
// 		map_stl	stl_2(2, "200");

// 		CHECK(ft_1 < ft_2);
// 		CHECK(stl_1 < stl_2);
// 		CHECK(ft_1 <= ft_2);
// 		CHECK(stl_1 <= stl_2);

// 		ft_1 	= map_ft(2, "200");
// 		stl_1 	= map_stl(2, "200");
// 		ft_2 	= map_ft(3, "100");
// 		stl_2 	= map_stl(3, "100");

// 		CHECK(ft_1 > ft_2);
// 		CHECK(stl_1 > stl_2);
// 		CHECK(ft_1 >= ft_2);
// 		CHECK(stl_1 >= stl_2);
// 	}
// }
