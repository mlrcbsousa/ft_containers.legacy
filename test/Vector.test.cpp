#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "vector.hpp"

typedef ft::vector<int>		Vector;
typedef std::allocator<int>	Allocator;

TEST_CASE("Vector constructor") {

	SUBCASE("Default - Constructs an empty container, with no elements.") {
		Vector	a;

		CHECK(a.size() == 0);
		CHECK(a.capacity() == 0);
		CHECK(a.get_allocator() == Allocator());
    }
}
