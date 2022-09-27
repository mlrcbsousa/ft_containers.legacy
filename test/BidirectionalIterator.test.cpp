#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "iterators/BidirectionalIterator.hpp"

typedef ft::BidirectionalIterator<int>	Iterator;
int	numbers[] = { 10, 20, 30, 40, 50 };

TEST_CASE("Orthodox cannonical") {

	SUBCASE("is default-constructible") {
		CHECK_NOTHROW(Iterator a);
		CHECK_NOTHROW(Iterator());
    }

	SUBCASE("is constructible with pointer argument") {
		CHECK_NOTHROW(Iterator a(numbers));

		Iterator	a(numbers);

		CHECK(a.p() == numbers);
    }

	SUBCASE("is copy-constructible") {
		Iterator	a(numbers);

		CHECK_NOTHROW(Iterator b(a));

		Iterator	b(a);

		CHECK(b.p() == numbers);
    }

	SUBCASE("is copy-assignable") {
		Iterator	a(numbers);
		Iterator	b;

		CHECK_NOTHROW(b = a);
		CHECK(b.p() == numbers);
    }

	SUBCASE("is destructible") {
		Iterator*	a = new Iterator();

		CHECK_NOTHROW(delete a);
    }
}

TEST_CASE("Input Iterator") {

	SUBCASE("Supports equality comparisons") {
		Iterator	a(numbers);
		Iterator	b(numbers);

		CHECK_NOTHROW(bool x = (a == b));
		CHECK(a == b);
    }

	SUBCASE("Supports inequality comparisons") {
		Iterator	a(numbers);
		Iterator	b;

		CHECK_NOTHROW(bool x = (a != b));
		CHECK(a != b);
    }
}

