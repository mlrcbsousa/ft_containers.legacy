#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "stack.hpp"
#include <stack>

#include "macros.hpp"

// Change `type` to test various
typedef std::string	type;

typedef ft::stack<type>				stack_ft;
typedef ft::vector<type>			vector_ft;
typedef std::stack<type, vector_ft>	stack_stl;

// Stack constructor

TEST_CASE("Default - Constructs a stack container adaptor object.") {
	stack_ft	ft;
	stack_stl	stl;

	CHECK(ft.size() == 0);
	CHECK(ft.size() == stl.size());
}

TEST_CASE("Container - Constructs a container with the container argument as \
					   underlying container.") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	src(words, words + 4);
	stack_ft	ft(src);
	stack_stl	stl(src);

	CHECK(ft.size() == 4);
	CHECK(ft.size() == stl.size());

	CHECK(ft.top() == stl.top()); ft.pop(); stl.pop();
	CHECK(ft.top() == stl.top()); ft.pop(); stl.pop();
	CHECK(ft.top() == stl.top()); ft.pop(); stl.pop();
	CHECK(ft.top() == stl.top()); ft.pop(); stl.pop();
}

TEST_CASE("Copy - The adaptor is copy-constructed with the contents of other.c.") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	src(words, words + 4);
	stack_ft	src_ft(src);
	stack_stl	src_stl(src);
	stack_ft	ft(src_ft);
	stack_stl	stl(src_stl);

	CHECK(ft.size() == 4);
	CHECK(ft.size() == stl.size());
}


// Stack capacity

TEST_CASE("empty() - Returns whether the stack is empty.") {
	stack_ft	ft;
	stack_stl	stl;

	CHECK(ft.empty());
	CHECK(ft.empty() == stl.empty());
}


// Stack element access

TEST_CASE("top() - Returns a reference to the top element in the stack.") {
	type		words[3] = {"foo", "bar", "bazz"};
	vector_ft	src(words, words + 3);
	stack_ft	ft(src);
	stack_stl	stl(src);

	ft.top() = stl.top() = "buzz";

	CHECK(ft.top() == stl.top());
}


// Stack modifiers

TEST_CASE("pop() - Removes the element on top of the stack, effectively \
				   reducing its size by one.") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	src(words, words + 4);
	stack_ft	ft(src);
	stack_stl	stl(src);

	stl.pop();
	ft.pop();

	CHECK(ft.top() == stl.top());
	CHECK(ft.size() == stl.size());
}

TEST_CASE("push() - Inserts a new element at the top of the stack, above its \
					current top element. The content of this new element is \
					initialized to a copy of val.") {
	stack_ft	ft;
	stack_stl	stl;

	CHECK(ft.size() == stl.size());

	ft.push("1");
	stl.push("1");

	CHECK(ft.top() == stl.top());
	CHECK(ft.size() == stl.size());

	ft.push("2");
	stl.push("2");

	CHECK(ft.top() == stl.top());
	CHECK(ft.size() == stl.size());

	ft.push("3");
	stl.push("3");

	CHECK(ft.top() == stl.top());
	CHECK(ft.size() == stl.size());
}


// Stack relational operators

TEST_CASE("Non-member functions - relational operators.") {

	SUBCASE("Supports equality comparisons") {
		type		words[4] = {"foo", "bar", "bazz", "buzz"};
		vector_ft	src(words, words + 4);
		stack_ft	ft_1(src);
		stack_stl	stl_1(src);
		stack_ft	ft_2(src);
		stack_stl	stl_2(src);

		CHECK(ft_1 == ft_2);
		CHECK(stl_1 == stl_2);
    }

	SUBCASE("Supports inequality comparisons") {
		type		words[4] = {"foo", "bar", "bazz", "buzz"};
		vector_ft	src(words, words + 4);
		stack_ft	ft_1(src);
		stack_stl	stl_1(src);
		stack_ft	ft_2;
		stack_stl	stl_2;

		CHECK(ft_1 != ft_2);
		CHECK(stl_1 != stl_2);
    }

	SUBCASE("Supports inequality comparisons (<, >, <= and >=)") {
		vector_ft	src_1(3, "100");
		vector_ft	src_2(2, "200");

		stack_ft	ft_1(src_1);
		stack_stl	stl_1(src_1);
		stack_ft	ft_2(src_2);
		stack_stl	stl_2(src_2);

		CHECK(ft_1 < ft_2);
		CHECK(stl_1 < stl_2);
		CHECK(ft_1 <= ft_2);
		CHECK(stl_1 <= stl_2);

		ft_1 	= stack_ft(src_2);
		stl_1 	= stack_stl(src_2);
		ft_2 	= stack_ft(src_1);
		stl_2 	= stack_stl(src_1);

		CHECK(ft_1 > ft_2);
		CHECK(stl_1 > stl_2);
		CHECK(ft_1 >= ft_2);
		CHECK(stl_1 >= stl_2);
	}
}
