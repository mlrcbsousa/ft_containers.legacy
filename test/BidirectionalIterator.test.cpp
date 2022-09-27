#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "BidirectionalIterator.hpp"

typedef ft::BidirectionalIterator<int>	BidirectionalIterator;
int	numbers[] = { 10, 20, 30, 40, 50 };

TEST_CASE("BidirectionalIterator orthodox cannonical") {

	SUBCASE("is default-constructible") {
		CHECK_NOTHROW(BidirectionalIterator a);
		CHECK_NOTHROW(BidirectionalIterator());
    }

	SUBCASE("is constructible with pointer argument") {
		CHECK_NOTHROW(BidirectionalIterator a(numbers));

		BidirectionalIterator a(numbers);

		CHECK(a.p() == numbers);
    }

	SUBCASE("is copy-constructible") {
		BidirectionalIterator	a(numbers);

		CHECK_NOTHROW(BidirectionalIterator b(a));

		BidirectionalIterator b(a);

		CHECK(b.p() == numbers);
    }

	SUBCASE("is copy-assignable") {
		BidirectionalIterator	a(numbers);
		BidirectionalIterator	b;

		CHECK_NOTHROW(b = a);
		CHECK(b.p() == numbers);
    }

	SUBCASE("is destructible") {
		BidirectionalIterator*	a = new BidirectionalIterator();

		CHECK_NOTHROW(delete a);
    }
}
