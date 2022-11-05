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


// // Map capacity

// TEST_CASE("empty() - Returns whether the map is empty.") {
// 	map_ft	ft;
// 	map_stl	stl;

// 	CHECK(ft.empty());
// 	CHECK(ft.empty() == stl.empty());
// }

// TEST_CASE("max_size() - Returns the maximum number of elements that the map can hold.") {
// 	map_ft	ft;
// 	map_stl	stl;

// 	CHECK(ft.max_size() == stl.max_size());
// }

// TEST_CASE("resize() - Resizes the container so that it contains n elements.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	map_ft	ft(words, words + 4);
// 	map_stl	stl(words, words + 4);

// 	ft.resize(2);
// 	ft.resize(4, "100");
// 	ft.resize(6);

// 	stl.resize(2);
// 	stl.resize(4, "100");
// 	stl.resize(6);

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// 	CHECK(ft[4] == stl[4]);
// 	CHECK(ft[5] == stl[5]);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }

// TEST_CASE("reserve() - Requests that the map capacity be at least enough \
// 					   to contain n elements.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	map_ft	ft(words, words + 4);
// 	map_stl	stl(words, words + 4);

// 	ft.reserve(13);
// 	stl.reserve(13);

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }


// // Map element access

// TEST_CASE("at() - Returns a reference to the element at position n in the map.") {
// 	map_ft	ft(3);
// 	map_stl	stl(3);

// 	ft.at(0) = stl.at(0) = "foo";
// 	ft.at(1) = stl.at(1) = "bar";
// 	ft.at(2) = stl.at(2) = "buzz";

// 	CHECK(ft.at(0) == stl.at(0));
// 	CHECK(ft.at(1) == stl.at(1));
// 	CHECK(ft.at(2) == stl.at(2));

// 	CHECK_THROWS(type a = ft.at(3));
// 	try {
// 		type a = ft.at(3);
// 	}
// 	catch(const std::out_of_range& e) {
// 		CHECK(std::string(e.what()) == "map");
// 	}
// }

// TEST_CASE("operator[] - Returns a reference to the element at position n in the map.") {
// 	map_ft	ft(3);
// 	map_stl	stl(3);

// 	ft[0] = stl[0] = "foo";
// 	ft[1] = stl[1] = "bar";
// 	ft[2] = stl[2] = "buzz";

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// }

// TEST_CASE("front() - Returns a reference to the first element in the map.") {
// 	type		words[3] = {"foo", "bar", "bazz"};
// 	map_ft	ft(words, words + 3);
// 	map_stl	stl(words, words + 3);

// 	ft.front() = stl.front() = "buzz";

// 	CHECK(ft.front() == stl.front());
// }

// TEST_CASE("back() - Returns a reference to the last element in the map.") {
// 	type		words[3] = {"foo", "bar", "bazz"};
// 	map_ft	ft(words, words + 3);
// 	map_stl	stl(words, words + 3);

// 	ft.back() = stl.back() = "buzz";

// 	CHECK(ft.back() == stl.back());
// }

// TEST_CASE("data() - Returns a direct pointer to the memory array used internally \
// 					by the map to store its owned elements.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	map_ft	ft(words, words + 4);
// 	map_stl	stl(words, words + 4);

// 	type *	ft_p = ft.data();
// 	type *	stl_p = stl.data();

// 	*ft_p = *stl_p = "10";
// 	++ft_p; ++stl_p;
// 	*ft_p = *stl_p = "20";
// 	ft_p[2] = stl_p[2] = "100";

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// }


// // Map modifiers

// TEST_CASE("erase() single - ") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	map_ft	ft(words, words + 4);
// 	map_stl	stl(words, words + 4);

// 	// erase the 3rd element
// 	stl.erase(stl.begin() + 2);
// 	ft.erase(ft.begin() + 2);

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }

// TEST_CASE("erase() range - ") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	map_ft	ft(words, words + 4);
// 	map_stl	stl(words, words + 4);

// 	// erase the first 2 elements
// 	stl.erase(stl.begin(), stl.begin() + 2);
// 	ft.erase(ft.begin(), ft.begin() + 2);

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }

// TEST_CASE("pop_back() - Removes the last element in the map, effectively \
// 						reducing the container size by one. This destroys the \
// 						removed element.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	map_ft	ft(words, words + 4);
// 	map_stl	stl(words, words + 4);

// 	stl.pop_back();
// 	ft.pop_back();

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }

// TEST_CASE("push_back() - Adds a new element at the end of the map, after \
// 						 its current last element.") {
// 	map_ft	ft;
// 	map_stl	stl;

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	ft.push_back("1");
// 	stl.push_back("1");

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	ft.push_back("2");
// 	stl.push_back("2");

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	ft.push_back("3");
// 	stl.push_back("3");

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }

// TEST_CASE("swap() - Exchanges the content of the container by the content of x, \
// 					which is another map object of the same type.") {
// 	/*
// 	**	https://en.cppreference.com/w/cpp/container/map/swap
// 	*/
// 	type			numbers_1[3] = {"1", "2", "3"};
// 	type			numbers_2[2] = {"4", "5"};

// 	map_stl		stl_1(numbers_1, numbers_1 + 3);
// 	map_stl		stl_2(numbers_2, numbers_2 + 2);
// 	map_ft		ft_1(numbers_1, numbers_1 + 3);
// 	map_ft		ft_2(numbers_2, numbers_2 + 2);

// 	iterator_stl	stl_it1 = stl_1.begin() + 1;
// 	iterator_stl	stl_it2 = stl_2.begin() + 1;
// 	iterator_ft		ft_it1 = ft_1.begin() + 1;
// 	iterator_ft		ft_it2 = ft_2.begin() + 1;

// 	type &	stl_ref1 = stl_1.front();
// 	type &	stl_ref2 = stl_2.front();
// 	type &	ft_ref1 = ft_1.front();
// 	type &	ft_ref2 = ft_2.front();

// 	CHECK(stl_1[0] == ft_1[0]);
// 	CHECK(stl_1[1] == ft_1[1]);
// 	CHECK(stl_1[2] == ft_1[2]);
// 	CHECK(stl_2[0] == ft_2[0]);
// 	CHECK(stl_2[1] == ft_2[1]);

// 	CHECK(*stl_it1 == *ft_it1);
// 	CHECK(*stl_it2 == *ft_it2);
// 	CHECK(stl_ref1 == ft_ref1);
// 	CHECK(stl_ref2 == ft_ref2);

// 	stl_1.swap(stl_2);
// 	ft_1.swap(ft_2);

// 	CHECK(stl_1[0] == ft_1[0]);
// 	CHECK(stl_1[1] == ft_1[1]);
// 	CHECK(stl_2[0] == ft_2[0]);
// 	CHECK(stl_2[1] == ft_2[1]);
// 	CHECK(stl_2[2] == ft_2[2]);

// 	CHECK(*stl_it1 == *ft_it1);
// 	CHECK(*stl_it2 == *ft_it2);
// 	CHECK(stl_ref1 == ft_ref1);
// 	CHECK(stl_ref2 == ft_ref2);
// }

// TEST_CASE("swap() - function template. Exchanges the content of the container by \
// 					the content of x, which is another map object of the same type.") {
// 	/*
// 	**	https://en.cppreference.com/w/cpp/container/map/swap
// 	*/
// 	type			numbers_1[3] = {"1", "2", "3"};
// 	type			numbers_2[2] = {"4", "5"};

// 	map_stl		stl_1(numbers_1, numbers_1 + 3);
// 	map_stl		stl_2(numbers_2, numbers_2 + 2);
// 	map_ft		ft_1(numbers_1, numbers_1 + 3);
// 	map_ft		ft_2(numbers_2, numbers_2 + 2);

// 	iterator_stl	stl_it1 = stl_1.begin() + 1;
// 	iterator_stl	stl_it2 = stl_2.begin() + 1;
// 	iterator_ft		ft_it1 = ft_1.begin() + 1;
// 	iterator_ft		ft_it2 = ft_2.begin() + 1;

// 	type &	stl_ref1 = stl_1.front();
// 	type &	stl_ref2 = stl_2.front();
// 	type &	ft_ref1 = ft_1.front();
// 	type &	ft_ref2 = ft_2.front();

// 	CHECK(stl_1[0] == ft_1[0]);
// 	CHECK(stl_1[1] == ft_1[1]);
// 	CHECK(stl_1[2] == ft_1[2]);
// 	CHECK(stl_2[0] == ft_2[0]);
// 	CHECK(stl_2[1] == ft_2[1]);

// 	CHECK(*stl_it1 == *ft_it1);
// 	CHECK(*stl_it2 == *ft_it2);
// 	CHECK(stl_ref1 == ft_ref1);
// 	CHECK(stl_ref2 == ft_ref2);

// 	std::swap(stl_1, stl_2);
// 	ft::swap(ft_1, ft_2);

// 	CHECK(stl_1[0] == ft_1[0]);
// 	CHECK(stl_1[1] == ft_1[1]);
// 	CHECK(stl_2[0] == ft_2[0]);
// 	CHECK(stl_2[1] == ft_2[1]);
// 	CHECK(stl_2[2] == ft_2[2]);

// 	CHECK(*stl_it1 == *ft_it1);
// 	CHECK(*stl_it2 == *ft_it2);
// 	CHECK(stl_ref1 == ft_ref1);
// 	CHECK(stl_ref2 == ft_ref2);
// }

// TEST_CASE("assign() range - Assigns new contents to the map, replacing its \
// 							current contents, and modifying its size accordingly.\
// 							The new contents are elements constructed from each \
// 							of the elements in the range between first and last, \
// 							in the same order.") {
// 	map_ft	ft(2, "100");
// 	map_stl	stl(2, "100");
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};

// 	ft.assign(words, words + 4);
// 	stl.assign(words, words + 4);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// }

// TEST_CASE("assign() fill - 	Assigns new contents to the map, replacing its \
// 							current contents, and modifying its size accordingly.\
// 							The new contents are n elements, each initialized to \
// 							a copy of val.") {
// 	map_ft	ft(2, "100");
// 	map_stl	stl(2, "100");

// 	ft.assign(4, "300");
// 	stl.assign(4, "300");

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// }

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

// TEST_CASE("clear() - Removes all elements from the map (which are destroyed),\
// 					 leaving the container with a size of 0.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	map_ft	ft(words, words + 4);
// 	map_stl	stl(words, words + 4);

// 	stl.clear();
// 	ft.clear();

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }


// // Map allocator

// TEST_CASE("get_allocator() - Returns a copy of the allocator object associated \
// 							 with the map.") {
// 	map_ft	ft;
// 	map_stl	stl;

// 	CHECK(ft.get_allocator() == Allocator());
// 	CHECK(ft.get_allocator() == stl.get_allocator());
// }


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
