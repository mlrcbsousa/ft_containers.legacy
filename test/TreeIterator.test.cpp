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

		CHECK(*tree.min() == *a);
    }

	SUBCASE("Can be dereferenced as an rvalue with arrow operator") {
		Iterator	a(tree.min());

		CHECK(a->data == aaa);
    }
}

TEST_CASE("Forward iterators") {
	Tree	tree;

	tree.insert(aaa)
		.insert(bbb)
		.insert(ccc)
		.insert(ddd)
		.insert(eee)
		.insert(fff);

	SUBCASE("Multi-pass: neither dereferencing nor incrementing affects dereferenceability") {
		Iterator	a(tree.min());
		Iterator	b = a;

		*a++;
		CHECK(b->data == aaa);
    }
}

TEST_CASE("Tree iterators") {
	Tree	tree;

	tree.insert(aaa)
		.insert(bbb)
		.insert(ccc)
		.insert(ddd)
		.insert(eee)
		.insert(fff);

	SUBCASE("Can be decremented") {
		Iterator	a(tree.max());

		CHECK(a->data == fff);

		Iterator	b = --a;

		CHECK(a->data == eee);
		CHECK(b->data == eee);

		Iterator	c = a--;

		CHECK(a->data == ddd);
		CHECK(b->data == eee);
		CHECK(c->data == eee);
	}

	SUBCASE("Can be decremented and dereferenced") {
		Iterator	a(tree.max());

		Node	b = *a--;

		CHECK(b.data == fff);
		CHECK(a->data == eee);
	}
}

