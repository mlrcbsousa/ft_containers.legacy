#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "vector.hpp"

TEST_CASE("Vector constructor") {

	SUBCASE("Works for any basic type") {
		CHECK_NOTHROW(ft::vector<int> v);
    }
}
