#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "vector.hpp"
#include <vector>

#include "macros.hpp"

// Change `type` to test various
typedef std::string	type;

typedef ft::vector<type>			vector_ft;
typedef std::vector<type>			vector_stl;
typedef ft::vector<type>::iterator	iterator_ft;
typedef std::vector<type>::iterator	iterator_stl;
typedef std::allocator<type>		Allocator;

TEST_CASE("insert() fill - ") {
	vector_ft	ft(2, "100");
	vector_stl	stl(2, "100");

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);

	LOG(ft.capacity());
	LOG(stl.capacity());
	CHECK(ft.capacity() == stl.capacity());

	iterator_ft		it_ft = ft.insert(ft.begin(), "200");
	iterator_stl	it_stl = stl.insert(stl.begin(), "200");

	LOG(*it_ft);
	LOG(*it_stl);
	LOG(ft.capacity());
	LOG(stl.capacity());
	// CHECK(ft.capacity() == stl.capacity());

	// ft.insert(it_ft, 2, "300");
	// stl.insert(it_stl, 2, "300");
	// ft.insert(it_ft, 2, "300");
	// stl.insert(it_stl, 2, "300");

	// LOG(ft.capacity());
	// LOG(stl.capacity());

	// ft.insert(ft.begin(), 2, "300");
	// stl.insert(stl.begin(), 2, "300");
	// LOG(ft.capacity());
	// LOG(stl.capacity());
	// // CHECK(ft.capacity() == stl.capacity());

	// ft.insert(ft.begin(), 2, "300");
	// stl.insert(stl.begin(), 2, "300");
	// LOG(ft.capacity());
	// LOG(stl.capacity());

	// ft.insert(ft.begin(), 1, "300");
	// stl.insert(stl.begin(), 1, "300");
	// LOG(ft.capacity());
	// LOG(stl.capacity());

	// CHECK(ft.capacity() == stl.capacity());

	// CHECK(ft.size() == stl.size());
	// CHECK(ft.capacity() == stl.capacity());

	// CHECK(ft[0] == stl[0]);
	// CHECK(ft[1] == stl[1]);
	// CHECK(ft[2] == stl[2]);
	// CHECK(ft[3] == stl[3]);
	// CHECK(ft[4] == stl[4]);
}
