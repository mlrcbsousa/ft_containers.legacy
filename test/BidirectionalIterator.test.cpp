#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "BidirectionalIterator.hpp"

typedef ft::BidirectionalIterator<int>	BidirectionalIterator;

TEST_CASE("BidirectionalIterator orthodox cannonical") {

	SUBCASE("is default-constructible") {
		CHECK_NOTHROW(BidirectionalIterator a);
		CHECK_NOTHROW(BidirectionalIterator());
    }

	SUBCASE("is constructible with pointer argument") {
		int	i = 0;

		CHECK_NOTHROW(BidirectionalIterator a(&i));
    }

	SUBCASE("is copy-constructible") {
		BidirectionalIterator	a;

		CHECK_NOTHROW(BidirectionalIterator b(a));
    }

	SUBCASE("is copy-assignable") {
		BidirectionalIterator	a;
		BidirectionalIterator	b;

		CHECK_NOTHROW(b = a);
    }

	SUBCASE("is destructible") {
		BidirectionalIterator*	a = new BidirectionalIterator();

		CHECK_NOTHROW(delete a);
    }
}
