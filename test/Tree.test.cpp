#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "trees/tree.hpp"

#include "macros.hpp"

typedef std::string			String;
typedef ft::Tree<String>	Tree;
typedef ft::Node<String>	Node;

String	aaa("aaa");
String	bbb("bbb");
String	ccc("ccc");
String	ddd("ddd");
String	eee("eee");
String	fff("fff");
String	zzz("zzz");

TEST_CASE("Orthodox cannonical") {

	SUBCASE("is default-constructible") {
		CHECK_NOTHROW(Tree tree);
    }

	SUBCASE("is copy-constructible") {
		Tree	src;

		Tree    tree(src);
    }

	SUBCASE("is copy-assignable") {
		Tree	src;

		Tree    tree = src;
    }

	SUBCASE("is destructible") {
		Tree*	tree = new Tree();

		CHECK_NOTHROW(delete tree);
    }
}

TEST_CASE("empty() - Returns whether the tree is empty.") {
	Tree	tree;

	CHECK(tree.empty());

	tree.insert(aaa);

	CHECK(!tree.empty());

	tree.erase(aaa);

	CHECK(tree.empty());
}

TEST_CASE("min() - Returns minimum value of tree.") {
	Tree	tree;

	CHECK((tree.min() == NULL));

	tree.insert(aaa)
		.insert(bbb);

	CHECK(tree.min()->data == aaa);
}

TEST_CASE("max() - Returns maximum value of tree.") {
	Tree	tree;

	CHECK((tree.max() == NULL));

	tree.insert(aaa)
		.insert(bbb);

	CHECK(tree.max()->data == bbb);
}

TEST_CASE("insert() - insert data in tree node.") {
	Tree	tree;

	tree.insert(aaa)
		.insert(bbb)
        .insert(ccc)
		.insert(ddd)
		.insert(eee)
        .insert(fff);

	CHECK(tree.root()->data == ddd);
	CHECK(tree.min()->data == aaa);
	CHECK(tree.max()->data == fff);
}

TEST_CASE("erase() - erase data from tree node.") {
	Tree	tree;

	tree.insert(aaa)
		.insert(bbb)
		.insert(ccc);

	CHECK(!tree.empty());

	tree.erase(bbb);

	CHECK(tree.root()->data == ccc);
	CHECK(tree.root()->left->data == aaa);

	tree.erase(aaa);
	tree.erase(ccc);

	CHECK(tree.empty());
}

TEST_CASE("size() - returns amount of tree nodes.") {
	Tree	tree;

	CHECK(tree.size() == 0);

	tree.insert(aaa)
		.insert(bbb)
		.insert(ccc);

	CHECK(tree.size() == 3);
}

TEST_CASE("find() - find specific tree node.") {
	Tree	tree;

	tree.insert(aaa)
		.insert(bbb)
		.insert(ccc)
		.insert(ddd)
		.insert(eee)
		.insert(fff);

	CHECK(tree.find(aaa)->data == aaa);
	CHECK(tree.find(bbb)->data == bbb);
	CHECK(tree.find(ccc)->data == ccc);
	CHECK(tree.find(ddd)->data == ddd);
	CHECK(tree.find(eee)->data == eee);
	CHECK(tree.find(fff)->data == fff);

	CHECK((tree.find(zzz) == NULL));
}
