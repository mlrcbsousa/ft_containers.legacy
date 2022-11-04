#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "trees/tree.hpp"

#include "macros.hpp"

typedef std::string			String;
typedef ft::Node<String>	Node;

String	data("data");

TEST_CASE("Is constructible with data argument.") {
	CHECK_NOTHROW(Node node(data));

	Node	node(data);

	CHECK(node.data == data);
}

TEST_CASE("Has left, right and parent members.") {
	Node	node(data);

	CHECK((node.left == NULL));
	CHECK((node.right == NULL));
	CHECK((node.parent == NULL));
	CHECK((node.height == 1));
}
