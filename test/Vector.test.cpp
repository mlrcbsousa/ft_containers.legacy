#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "vector.hpp"
#include <vector>

typedef ft::vector<int>		vector_ft;
typedef std::vector<int>	vector_stl;
typedef std::allocator<int>	Allocator;

TEST_CASE("Vector constructor") {

	SUBCASE("Default - Constructs an empty container, with no elements.") {
		vector_ft	ft;
		vector_stl	stl;

		CHECK(ft.size() == 0);
		CHECK(ft.capacity() == 0);
		CHECK(ft.get_allocator() == Allocator());

		CHECK(ft.size() == stl.size());
		CHECK(ft.capacity() == stl.capacity());
		CHECK(ft.get_allocator() == stl.get_allocator());
    }
}

TEST_CASE("Vector iterators") {}

TEST_CASE("Vector capacity") {

	SUBCASE("empty() - Returns whether the vector is empty.") {
		vector_ft	ft;
		vector_stl	stl;

		CHECK(ft.empty());
		CHECK(ft.empty() == stl.empty());
    }
}

TEST_CASE("Vector element access") {}
TEST_CASE("Vector modifiers") {}

TEST_CASE("Vector allocator") {

	SUBCASE("get_allocator() - Returns a copy of the allocator object associated with the vector.") {
		vector_ft	ft;
		vector_stl	stl;

		CHECK(ft.get_allocator() == Allocator());
		CHECK(ft.get_allocator() == stl.get_allocator());
    }
}
