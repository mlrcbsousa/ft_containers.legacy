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

// TEST_CASE("Orthodox cannonical") {

// 	SUBCASE("is default-constructible") {
// 		CHECK_NOTHROW(Tree tree);
//     }

// 	SUBCASE("is copy-constructible") {
// 		Tree	src;

// 		Tree    tree(src);
//     }

// 	SUBCASE("is copy-assignable") {
// 		Tree	src;

// 		Tree    tree = src;
//     }

// 	SUBCASE("is destructible") {
// 		Tree*	tree = new Tree();

// 		CHECK_NOTHROW(delete tree);
//     }
// }

// TEST_CASE("empty() - Returns whether the tree is empty.") {
// 	Tree	tree;

// 	CHECK(tree.empty());

// 	tree.insert(aaa);

// 	CHECK(!tree.empty());

// 	tree.erase(aaa);

// 	CHECK(tree.empty());
// }

// TEST_CASE("min() - Returns minimum value of tree.") {
// 	Tree	tree;

// 	CHECK((tree.min() == NULL));

// 	tree.insert(aaa)
// 		.insert(bbb);

// 	CHECK(*tree.min() == aaa);
// }

// TEST_CASE("max() - Returns maximum value of tree.") {
// 	Tree	tree;

// 	CHECK((tree.max() == NULL));

// 	tree.insert(aaa)
// 		.insert(bbb);

// 	CHECK(*tree.max() == bbb);
// }

// TEST_CASE("insert() - insert data in tree node.") {
// 	Tree	tree;

// 	tree.insert(aaa)
// 		.insert(bbb)
//         .insert(ccc)
// 		.insert(ddd)
// 		.insert(eee)
//         .insert(fff);

// 	CHECK(*tree.root()->data == ddd);
// 	CHECK(*tree.min() == aaa);
// 	CHECK(*tree.max() == fff);
// }

TEST_CASE("erase() - erase data from tree node.") {
	Tree	tree;

	tree.insert(aaa)
		.insert(bbb)
		.insert(ccc);

	LOG(tree);

	CHECK(!tree.empty());

	tree.erase(bbb);

	LOG(tree);

	CHECK(*tree.root()->data == aaa);
	CHECK(*tree.root()->right->data == ccc);
}
