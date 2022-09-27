#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "iterators/RandomAccessIterator.hpp"

typedef ft::RandomAccessIterator<int>	Iterator;
int	numbers[] = { 10, 20, 30, 40, 50 };

struct Point {
	int	x;
	int	y;
};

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

TEST_CASE("Can be incremented") {
	Iterator	a(numbers);

	CHECK(a.p() == numbers);

	Iterator	b = ++a;

	CHECK(a.p() == numbers + 1);
	CHECK(b.p() == numbers + 1);

	Iterator	c = a++;

	CHECK(a.p() == numbers + 2);
	CHECK(b.p() == numbers + 1);
	CHECK(c.p() == numbers + 1);
}

TEST_CASE("Input iterators") {

	SUBCASE("Supports equality comparisons") {
		Iterator	a(numbers);
		Iterator	b(numbers);

		CHECK(a == b);
    }

	SUBCASE("Supports inequality comparisons") {
		Iterator	a(numbers);
		Iterator	b;

		CHECK(a != b);
    }

	SUBCASE("Can be dereferenced as an rvalue") {
		Iterator	a(numbers);

		CHECK(*a == numbers[0]);
    }

	SUBCASE("Can be dereferenced as an rvalue with arrow operator") {
		typedef ft::RandomAccessIterator<Point>	Iterator;

		Point		points[] = { {10, 20}, {30, 40} };
		Iterator	a(points);

		CHECK(a->x == points[0].x);
		CHECK(a->y == points[0].y);
    }
}

TEST_CASE("Output iterators") {

	SUBCASE("Can be dereferenced as an lvalue (only for mutable iterator types)") {
		Iterator	a(numbers);

		*a = 11;
		CHECK(numbers[0] == 11);

		*a++ = 12;
		CHECK(numbers[0] == 12);
		CHECK(numbers[1] == 20);
		CHECK(a.p() == numbers + 1);

		// Teardown
		numbers[0] = 10;
    }
}

TEST_CASE("Forward iterators") {

	SUBCASE("Multi-pass: neither dereferencing nor incrementing affects dereferenceability") {
		Iterator	a(numbers);
		Iterator	b = a;

		*a++;
		CHECK(*b == 10);
    }
}

TEST_CASE("Bidirectional iterators") {

	SUBCASE("Can be decremented") {
		Iterator	a(numbers + 4);

		CHECK(a.p() == numbers + 4);

		Iterator	b = --a;

		CHECK(a.p() == numbers + 3);
		CHECK(b.p() == numbers + 3);

		Iterator	c = a--;

		CHECK(a.p() == numbers + 2);
		CHECK(b.p() == numbers + 3);
		CHECK(c.p() == numbers + 3);
	}

	SUBCASE("Can be decremented and dereferenced") {
		Iterator	a(numbers + 4);

		int	b = *a--;

		CHECK(b == numbers[4]);
		CHECK(a.p() == numbers + 3);
	}
}

TEST_CASE("Random Access iterators") {
	int	n = 4;

	SUBCASE("Supports arithmetic operators +") {
		Iterator	a(numbers);

		Iterator	b = a + n;
		CHECK(b.p() == numbers + n);

		Iterator	c = n + a;
		CHECK(c.p() == numbers + n);
	}

	SUBCASE("Supports arithmetic operators -") {
		Iterator	a(numbers + n);
		Iterator	b = a - n;

		CHECK(b.p() == numbers);
		CHECK(a - b == n);
	}

	SUBCASE("Supports inequality comparisons (<, >, <= and >=) between iterators") {
		Iterator	a(numbers + n);
		Iterator	b(numbers);
		CHECK(a > b);
		CHECK(a >= b);

		a = Iterator(numbers);
		b = Iterator(numbers + n);
		CHECK(a < b);
		CHECK(a <= b);

		a = Iterator(numbers);
		b = Iterator(numbers);
		CHECK(a <= b);
		CHECK(a >= b);
	}

	SUBCASE("Supports compound assignment operations += and -=") {
		Iterator	a(numbers);

		a += n;
		CHECK(a.p() == numbers + n);

		a -= n;
		CHECK(a.p() == numbers);
	}

	SUBCASE("Supports offset dereference operator ([])") {
		Iterator	a(numbers);

		CHECK(a[n] == *(numbers + n));
	}
}

