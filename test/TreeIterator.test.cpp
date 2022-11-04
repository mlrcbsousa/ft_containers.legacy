#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "iterators/TreeIterator.hpp"
#include "trees/tree.hpp"
#include "macros.hpp"

typedef std::string				String;
typedef ft::Tree<String>		Tree;
typedef ft::Node<String>		Node;
typedef ft::TreeIterator<Node>	Iterator;

String	aaa("aaa");
String	bbb("bbb");
String	ccc("ccc");
String	ddd("ddd");
String	eee("eee");
String	fff("fff");

TEST_CASE("Orthodox cannonical") {
	Tree	tree;

	tree.insert(aaa)
		.insert(bbb)
		.insert(ccc)
		.insert(ddd)
		.insert(eee)
		.insert(fff);

	SUBCASE("is default-constructible") {
		CHECK_NOTHROW(Iterator a);
		CHECK_NOTHROW(Iterator());
    }

	SUBCASE("is constructible with pointer argument") {
		CHECK_NOTHROW(Iterator a(tree.min()));

		Iterator	a(tree.min());

		CHECK(a.p() == tree.min());
    }

	SUBCASE("is copy-constructible") {
		Iterator	a(tree.min());
		Iterator	b(a);

		CHECK(b.p() == tree.min());
    }

	SUBCASE("is copy-assignable") {
		Iterator	a(tree.min());
		Iterator	b;

		CHECK_NOTHROW(b = a);
		CHECK(b.p() == tree.min());
    }

	SUBCASE("is destructible") {
		Iterator*	a = new Iterator();

		CHECK_NOTHROW(delete a);
    }
}

TEST_CASE("Can be incremented") {
	Tree	tree;

	tree.insert(aaa)
		.insert(bbb)
		.insert(ccc)
		.insert(ddd)
		.insert(eee)
		.insert(fff);

	Iterator	a(tree.min());

	CHECK(a.p() == tree.min());

	Iterator	b = ++a;

	CHECK(a->data == bbb);
	CHECK(b->data == bbb);

	Iterator	c = a++;

	CHECK(a->data == ccc);
	CHECK(b->data == bbb);
	CHECK(c->data == bbb);
}

TEST_CASE("Input iterators") {
	Tree	tree;

	tree.insert(aaa)
		.insert(bbb)
		.insert(ccc)
		.insert(ddd)
		.insert(eee)
		.insert(fff);

	SUBCASE("Supports equality comparisons") {
		Iterator	a(tree.min());
		Iterator	b(tree.min());

		CHECK(a == b);
    }

	SUBCASE("Supports inequality comparisons") {
		Iterator	a(tree.min());
		Iterator	b;

		CHECK(a != b);
    }

	SUBCASE("Can be dereferenced as an rvalue") {
		Iterator	a(tree.min());

		CHECK(*a == *tree.min());
    }

	SUBCASE("Can be dereferenced as an rvalue with arrow operator") {
		Iterator	a(tree.min());

		CHECK(a->data == aaa);
    }
}

// TEST_CASE("Output iterators") {

// 	SUBCASE("Can be dereferenced as an lvalue (only for mutable iterator types)") {
// 		Iterator	a(numbers);

// 		*a = 11;
// 		CHECK(numbers[0] == 11);

// 		*a++ = 12;
// 		CHECK(numbers[0] == 12);
// 		CHECK(numbers[1] == 20);
// 		CHECK(a.p() == numbers + 1);

// 		// Teardown
// 		numbers[0] = 10;
//     }
// }

// TEST_CASE("Forward iterators") {

// 	SUBCASE("Multi-pass: neither dereferencing nor incrementing affects dereferenceability") {
// 		Iterator	a(numbers);
// 		Iterator	b = a;

// 		*a++;
// 		CHECK(*b == 10);
//     }
// }

// TEST_CASE("Tree iterators") {

// 	SUBCASE("Can be decremented") {
// 		Iterator	a(numbers + 4);

// 		CHECK(a.p() == numbers + 4);

// 		Iterator	b = --a;

// 		CHECK(a.p() == numbers + 3);
// 		CHECK(b.p() == numbers + 3);

// 		Iterator	c = a--;

// 		CHECK(a.p() == numbers + 2);
// 		CHECK(b.p() == numbers + 3);
// 		CHECK(c.p() == numbers + 3);
// 	}

// 	SUBCASE("Can be decremented and dereferenced") {
// 		Iterator	a(numbers + 4);

// 		int	b = *a--;

// 		CHECK(b == numbers[4]);
// 		CHECK(a.p() == numbers + 3);
// 	}
// }

