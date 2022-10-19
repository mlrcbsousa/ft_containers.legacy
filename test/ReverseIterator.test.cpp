#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "iterator.hpp"
#include "iterators/RandomAccessIterator.hpp"

typedef ft::RandomAccessIterator<int>	Base;
typedef ft::reverse_iterator<Base>		Iterator;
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

	SUBCASE("is constructible with base iterator argument") {
		Base	base(numbers);

		CHECK_NOTHROW(Iterator a(base));

		Iterator	a(base);

		CHECK(a.base() == base);
    }

	SUBCASE("is copy-constructible") {
		Base		base(numbers);
		Iterator	a(base);
		Iterator	b(a);

		CHECK(b.base() == base);
    }

	SUBCASE("is copy-assignable") {
		Base		base(numbers);
		Iterator	a(base);
		Iterator	b;

		CHECK_NOTHROW(b = a);
		CHECK(b.base() == base);
    }

	SUBCASE("is destructible") {
		Iterator*	a = new Iterator();

		CHECK_NOTHROW(delete a);
    }
}

TEST_CASE("Can be incremented") {
	Base		base(numbers + 2);
	Iterator	a(base);

	CHECK(a.base() == base);

	Iterator	b = ++a;

	CHECK(a.base() == base - 1);
	CHECK(b.base() == base - 1);

	Iterator	c = a++;

	CHECK(a.base() == base - 2);
	CHECK(b.base() == base - 1);
	CHECK(c.base() == base - 1);
}

TEST_CASE("Input iterators") {

	SUBCASE("Supports equality comparisons") {
		Base		base(numbers);
		Iterator	a(base);
		Iterator	b(numbers);

		CHECK(a == b);
    }

	SUBCASE("Supports inequality comparisons") {
		Base		base(numbers);
		Iterator	a(base);
		Iterator	b;

		CHECK(a != b);
    }

	SUBCASE("Can be dereferenced as an rvalue") {
		Base		base(numbers + 1);
		Iterator	a(base);

		CHECK(*a == numbers[0]);
    }

	SUBCASE("Can be dereferenced as an rvalue with arrow operator") {
		typedef ft::RandomAccessIterator<Point>	Base;
		typedef ft::reverse_iterator<Base>		Iterator;

		Point		points[] = { {10, 20}, {30, 40} };
		Base		base(points + 1);
		Iterator	a(base);

		CHECK(a->x == points[0].x);
		CHECK(a->y == points[0].y);
    }
}

TEST_CASE("Output iterators") {

	SUBCASE("Can be dereferenced as an lvalue (only for mutable iterator types)") {
		Base		base(numbers + 2);
		Iterator	a(base);

		*a = 11;
		CHECK(numbers[1] == 11);

		*a++ = 12;
		CHECK(numbers[0] == 10);
		CHECK(numbers[1] == 12);
		CHECK(a.base() == base - 1);

		// Teardown
		numbers[1] = 20;
    }
}

TEST_CASE("Forward iterators") {

	SUBCASE("Multi-pass: neither dereferencing nor incrementing affects dereferenceability") {
		Base		base(numbers + 1);
		Iterator	a(base);
		Iterator	b = a;

		*a++;
		CHECK(*b == 10);
    }
}

TEST_CASE("Bidirectional iterators") {

	SUBCASE("Can be decremented") {
		Base		base(numbers);
		Iterator	a(base);

		CHECK(a.base() == base);

		Iterator	b = --a;

		CHECK(a.base() == base + 1);
		CHECK(b.base() == base + 1);

		Iterator	c = a--;

		CHECK(a.base() == base + 2);
		CHECK(b.base() == base + 1);
		CHECK(c.base() == base + 1);
	}

	SUBCASE("Can be decremented and dereferenced") {
		Base		base(numbers + 1);
		Iterator	a(base);

		int	b = *a--;

		CHECK(b == numbers[0]);
		CHECK(a.base() == base + 1);
	}
}

TEST_CASE("Random Access iterators") {
	Iterator::difference_type	n = 4;

	SUBCASE("Supports arithmetic operators +") {
		Base		base(numbers + n);
		Iterator	a(base);

		Iterator	b = a + n;

		CHECK(b.base() == base - n);

		Iterator	c = n + a;
		CHECK(c.base() == base - n);
	}

	SUBCASE("Supports arithmetic operators -") {
		Base		base(numbers);
		Iterator	a(base);

		Iterator	b = a - n;

		CHECK(b.base() == base + n);
		CHECK(a - b == n);
	}

	SUBCASE("Supports inequality comparisons (<, >, <= and >=) between iterators") {
		Base		base(numbers);

		Iterator	a(base);
		Iterator	b(base + n);
		CHECK(a > b);
		CHECK(a >= b);

		a = Iterator(base + n);
		b = Iterator(base);
		CHECK(a < b);
		CHECK(a <= b);

		a = Iterator(base);
		b = Iterator(base);
		CHECK(a <= b);
		CHECK(a >= b);
	}

	SUBCASE("Supports compound assignment operations += and -=") {
		Base		base(numbers + n);
		Iterator	a(base);

		a += n;
		CHECK(a.base() == base - n);

		a -= n;
		CHECK(a.base() == base);
	}

	SUBCASE("Supports offset dereference operator ([])") {
		Base		base(numbers + n + 1);
		Iterator	a(base);

		CHECK(a[0] == *(numbers + 4));
		CHECK(a[1] == *(numbers + 3));
		CHECK(a[2] == *(numbers + 2));
		CHECK(a[3] == *(numbers + 1));
		CHECK(a[4] == *(numbers + 0));
	}
}
