#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "stack.hpp"
#include <stack>

#include "macros.hpp"

// Change `type` to test various
typedef std::string	type;

typedef ft::stack<type>				stack_ft;
typedef std::stack<type>			stack_stl;
typedef std::allocator<type>		Allocator;


// Stack constructor

TEST_CASE("Default - Constructs an empty container, with no elements.") {
	stack_ft	ft;
	stack_stl	stl;

	CHECK(ft.size() == 0);
	CHECK(ft.size() == stl.size());
}

// TEST_CASE("Fill - Constructs a container with n copies of the value argument.") {
// 	stack_ft	ft(4, "100");
// 	stack_stl	stl(4, "100");

// 	CHECK(ft.size() == 4);
// 	CHECK(ft.capacity() == 4);
// 	CHECK(ft.get_allocator() == Allocator());

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// 	CHECK(ft.get_allocator() == stl.get_allocator());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// }

// TEST_CASE("Range - Constructs a container with as many elements as the range \
// 				   [first,last), with each element constructed from its corresponding \
// 				   element in that range, in the same order.") {
// 	/*
// 	**	https://stackoverflow.com/questions/71960740/c-pointer-to-iterator
// 	*/
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	stack_stl	src(words, words + 4);
// 	stack_ft	ft(src.begin(), src.end());
// 	stack_stl	stl(src.begin(), src.end());

// 	CHECK(ft.size() == 4);
// 	CHECK(ft.capacity() == 4);
// 	CHECK(ft.get_allocator() == Allocator());

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// 	CHECK(ft.get_allocator() == stl.get_allocator());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// }

// TEST_CASE("Copy - Constructs a container with a copy of each of the elements \
// 				  in x, in the same order.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	stack_ft	src_ft(words, words + 4);
// 	stack_stl	src_stl(words, words + 4);
// 	stack_ft	ft(src_ft);
// 	stack_stl	stl(src_stl);

// 	CHECK(ft.size() == 4);
// 	CHECK(ft.capacity() == 4);
// 	CHECK(ft.get_allocator() == Allocator());

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// 	CHECK(ft.get_allocator() == stl.get_allocator());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// }


// // Stack capacity

// TEST_CASE("empty() - Returns whether the stack is empty.") {
// 	stack_ft	ft;
// 	stack_stl	stl;

// 	CHECK(ft.empty());
// 	CHECK(ft.empty() == stl.empty());
// }

// TEST_CASE("max_size() - Returns the maximum number of elements that the stack can hold.") {
// 	stack_ft	ft;
// 	stack_stl	stl;

// 	CHECK(ft.max_size() == stl.max_size());
// }

// TEST_CASE("resize() - Resizes the container so that it contains n elements.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	stack_ft	ft(words, words + 4);
// 	stack_stl	stl(words, words + 4);

// 	ft.resize(2);
// 	ft.resize(4, "100");
// 	ft.resize(6);

// 	stl.resize(2);
// 	stl.resize(4, "100");
// 	stl.resize(6);

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// 	CHECK(ft[4] == stl[4]);
// 	CHECK(ft[5] == stl[5]);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }

// TEST_CASE("reserve() - Requests that the stack capacity be at least enough \
// 					   to contain n elements.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	stack_ft	ft(words, words + 4);
// 	stack_stl	stl(words, words + 4);

// 	ft.reserve(13);
// 	stl.reserve(13);

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }


// // Stack element access

// TEST_CASE("at() - Returns a reference to the element at position n in the stack.") {
// 	stack_ft	ft(3);
// 	stack_stl	stl(3);

// 	ft.at(0) = stl.at(0) = "foo";
// 	ft.at(1) = stl.at(1) = "bar";
// 	ft.at(2) = stl.at(2) = "buzz";

// 	CHECK(ft.at(0) == stl.at(0));
// 	CHECK(ft.at(1) == stl.at(1));
// 	CHECK(ft.at(2) == stl.at(2));

// 	CHECK_THROWS(type a = ft.at(3));
// 	try {
// 		type a = ft.at(3);
// 	}
// 	catch(const std::out_of_range& e) {
// 		CHECK(std::string(e.what()) == "stack");
// 	}
// }

// TEST_CASE("operator[] - Returns a reference to the element at position n in the stack.") {
// 	stack_ft	ft(3);
// 	stack_stl	stl(3);

// 	ft[0] = stl[0] = "foo";
// 	ft[1] = stl[1] = "bar";
// 	ft[2] = stl[2] = "buzz";

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// }

// TEST_CASE("front() - Returns a reference to the first element in the stack.") {
// 	type		words[3] = {"foo", "bar", "bazz"};
// 	stack_ft	ft(words, words + 3);
// 	stack_stl	stl(words, words + 3);

// 	ft.front() = stl.front() = "buzz";

// 	CHECK(ft.front() == stl.front());
// }

// TEST_CASE("back() - Returns a reference to the last element in the stack.") {
// 	type		words[3] = {"foo", "bar", "bazz"};
// 	stack_ft	ft(words, words + 3);
// 	stack_stl	stl(words, words + 3);

// 	ft.back() = stl.back() = "buzz";

// 	CHECK(ft.back() == stl.back());
// }

// TEST_CASE("data() - Returns a direct pointer to the memory array used internally \
// 					by the stack to store its owned elements.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	stack_ft	ft(words, words + 4);
// 	stack_stl	stl(words, words + 4);

// 	type *	ft_p = ft.data();
// 	type *	stl_p = stl.data();

// 	*ft_p = *stl_p = "10";
// 	++ft_p; ++stl_p;
// 	*ft_p = *stl_p = "20";
// 	ft_p[2] = stl_p[2] = "100";

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// }


// // Stack modifiers

// TEST_CASE("erase() single - ") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	stack_ft	ft(words, words + 4);
// 	stack_stl	stl(words, words + 4);

// 	// erase the 3rd element
// 	stl.erase(stl.begin() + 2);
// 	ft.erase(ft.begin() + 2);

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }

// TEST_CASE("erase() range - ") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	stack_ft	ft(words, words + 4);
// 	stack_stl	stl(words, words + 4);

// 	// erase the first 2 elements
// 	stl.erase(stl.begin(), stl.begin() + 2);
// 	ft.erase(ft.begin(), ft.begin() + 2);

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }

// TEST_CASE("pop_back() - Removes the last element in the stack, effectively \
// 						reducing the container size by one. This destroys the \
// 						removed element.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	stack_ft	ft(words, words + 4);
// 	stack_stl	stl(words, words + 4);

// 	stl.pop_back();
// 	ft.pop_back();

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }

// TEST_CASE("push_back() - Adds a new element at the end of the stack, after \
// 						 its current last element.") {
// 	stack_ft	ft;
// 	stack_stl	stl;

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	ft.push_back("1");
// 	stl.push_back("1");

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	ft.push_back("2");
// 	stl.push_back("2");

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	ft.push_back("3");
// 	stl.push_back("3");

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }

// TEST_CASE("swap() - Exchanges the content of the container by the content of x, \
// 					which is another stack object of the same type.") {
// 	/*
// 	**	https://en.cppreference.com/w/cpp/container/stack/swap
// 	*/
// 	type			numbers_1[3] = {"1", "2", "3"};
// 	type			numbers_2[2] = {"4", "5"};

// 	stack_stl		stl_1(numbers_1, numbers_1 + 3);
// 	stack_stl		stl_2(numbers_2, numbers_2 + 2);
// 	stack_ft		ft_1(numbers_1, numbers_1 + 3);
// 	stack_ft		ft_2(numbers_2, numbers_2 + 2);

// 	iterator_stl	stl_it1 = stl_1.begin() + 1;
// 	iterator_stl	stl_it2 = stl_2.begin() + 1;
// 	iterator_ft		ft_it1 = ft_1.begin() + 1;
// 	iterator_ft		ft_it2 = ft_2.begin() + 1;

// 	type &	stl_ref1 = stl_1.front();
// 	type &	stl_ref2 = stl_2.front();
// 	type &	ft_ref1 = ft_1.front();
// 	type &	ft_ref2 = ft_2.front();

// 	CHECK(stl_1[0] == ft_1[0]);
// 	CHECK(stl_1[1] == ft_1[1]);
// 	CHECK(stl_1[2] == ft_1[2]);
// 	CHECK(stl_2[0] == ft_2[0]);
// 	CHECK(stl_2[1] == ft_2[1]);

// 	CHECK(*stl_it1 == *ft_it1);
// 	CHECK(*stl_it2 == *ft_it2);
// 	CHECK(stl_ref1 == ft_ref1);
// 	CHECK(stl_ref2 == ft_ref2);

// 	stl_1.swap(stl_2);
// 	ft_1.swap(ft_2);

// 	CHECK(stl_1[0] == ft_1[0]);
// 	CHECK(stl_1[1] == ft_1[1]);
// 	CHECK(stl_2[0] == ft_2[0]);
// 	CHECK(stl_2[1] == ft_2[1]);
// 	CHECK(stl_2[2] == ft_2[2]);

// 	CHECK(*stl_it1 == *ft_it1);
// 	CHECK(*stl_it2 == *ft_it2);
// 	CHECK(stl_ref1 == ft_ref1);
// 	CHECK(stl_ref2 == ft_ref2);
// }

// TEST_CASE("swap() - function template. Exchanges the content of the container by \
// 					the content of x, which is another stack object of the same type.") {
// 	/*
// 	**	https://en.cppreference.com/w/cpp/container/stack/swap
// 	*/
// 	type			numbers_1[3] = {"1", "2", "3"};
// 	type			numbers_2[2] = {"4", "5"};

// 	stack_stl		stl_1(numbers_1, numbers_1 + 3);
// 	stack_stl		stl_2(numbers_2, numbers_2 + 2);
// 	stack_ft		ft_1(numbers_1, numbers_1 + 3);
// 	stack_ft		ft_2(numbers_2, numbers_2 + 2);

// 	iterator_stl	stl_it1 = stl_1.begin() + 1;
// 	iterator_stl	stl_it2 = stl_2.begin() + 1;
// 	iterator_ft		ft_it1 = ft_1.begin() + 1;
// 	iterator_ft		ft_it2 = ft_2.begin() + 1;

// 	type &	stl_ref1 = stl_1.front();
// 	type &	stl_ref2 = stl_2.front();
// 	type &	ft_ref1 = ft_1.front();
// 	type &	ft_ref2 = ft_2.front();

// 	CHECK(stl_1[0] == ft_1[0]);
// 	CHECK(stl_1[1] == ft_1[1]);
// 	CHECK(stl_1[2] == ft_1[2]);
// 	CHECK(stl_2[0] == ft_2[0]);
// 	CHECK(stl_2[1] == ft_2[1]);

// 	CHECK(*stl_it1 == *ft_it1);
// 	CHECK(*stl_it2 == *ft_it2);
// 	CHECK(stl_ref1 == ft_ref1);
// 	CHECK(stl_ref2 == ft_ref2);

// 	std::swap(stl_1, stl_2);
// 	ft::swap(ft_1, ft_2);

// 	CHECK(stl_1[0] == ft_1[0]);
// 	CHECK(stl_1[1] == ft_1[1]);
// 	CHECK(stl_2[0] == ft_2[0]);
// 	CHECK(stl_2[1] == ft_2[1]);
// 	CHECK(stl_2[2] == ft_2[2]);

// 	CHECK(*stl_it1 == *ft_it1);
// 	CHECK(*stl_it2 == *ft_it2);
// 	CHECK(stl_ref1 == ft_ref1);
// 	CHECK(stl_ref2 == ft_ref2);
// }

// TEST_CASE("assign() range - Assigns new contents to the stack, replacing its \
// 							current contents, and modifying its size accordingly.\
// 							The new contents are elements constructed from each \
// 							of the elements in the range between first and last, \
// 							in the same order.") {
// 	stack_ft	ft(2, "100");
// 	stack_stl	stl(2, "100");
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};

// 	ft.assign(words, words + 4);
// 	stl.assign(words, words + 4);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// }

// TEST_CASE("assign() fill - 	Assigns new contents to the stack, replacing its \
// 							current contents, and modifying its size accordingly.\
// 							The new contents are n elements, each initialized to \
// 							a copy of val.") {
// 	stack_ft	ft(2, "100");
// 	stack_stl	stl(2, "100");

// 	ft.assign(4, "300");
// 	stl.assign(4, "300");

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// }

// TEST_CASE("insert() single - The stack is extended by inserting new elements \
// 					before the element at the specified position, effectively \
// 					increasing the container size by the number of elements inserted.") {
// 	// DONE: uses fill template with 1 as second argument
// }

// TEST_CASE("insert() fill - ") {
// 	stack_ft	ft(2, "100");
// 	stack_stl	stl(2, "100");

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);

// 	iterator_ft		it_ft = ft.insert(ft.begin(), "200");
// 	iterator_stl	it_stl = stl.insert(stl.begin(), "200");

// 	ft.insert(it_ft, 2, "300");
// 	stl.insert(it_stl, 2, "300");

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// 	CHECK(ft[4] == stl[4]);
// }

// TEST_CASE("insert() range - Iterators specifying a range of elements. Copies of \
// 							the elements in the range [first,last) are inserted \
// 							at position (in the same order).") {
// 	stack_ft	ft(2, "100");
// 	stack_stl	stl(2, "100");
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};

// 	ft.insert(ft.begin(), words, words + 4);
// 	stl.insert(stl.begin(), words, words + 4);

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());

// 	CHECK(ft[0] == stl[0]);
// 	CHECK(ft[1] == stl[1]);
// 	CHECK(ft[2] == stl[2]);
// 	CHECK(ft[3] == stl[3]);
// 	CHECK(ft[4] == stl[4]);
// 	CHECK(ft[5] == stl[5]);
// }

// TEST_CASE("clear() - Removes all elements from the stack (which are destroyed),\
// 					 leaving the container with a size of 0.") {
// 	type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 	stack_ft	ft(words, words + 4);
// 	stack_stl	stl(words, words + 4);

// 	stl.clear();
// 	ft.clear();

// 	CHECK(ft.size() == stl.size());
// 	CHECK(ft.capacity() == stl.capacity());
// }


// // Stack allocator

// TEST_CASE("get_allocator() - Returns a copy of the allocator object associated \
// 							 with the stack.") {
// 	stack_ft	ft;
// 	stack_stl	stl;

// 	CHECK(ft.get_allocator() == Allocator());
// 	CHECK(ft.get_allocator() == stl.get_allocator());
// }


// // Stack relational operators

// TEST_CASE("Non-member functions - relational operators.") {

// 	SUBCASE("Supports equality comparisons") {
// 		type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 		stack_ft	ft_1(words, words + 4);
// 		stack_stl	stl_1(words, words + 4);
// 		stack_ft	ft_2(words, words + 4);
// 		stack_stl	stl_2(words, words + 4);

// 		CHECK(ft_1 == ft_2);
// 		CHECK(stl_1 == stl_2);
//     }

// 	SUBCASE("Supports inequality comparisons") {
// 		type		words[4] = {"foo", "bar", "bazz", "buzz"};
// 		stack_ft	ft_1(words, words + 4);
// 		stack_stl	stl_1(words, words + 4);
// 		stack_ft	ft_2;
// 		stack_stl	stl_2;

// 		CHECK(ft_1 != ft_2);
// 		CHECK(stl_1 != stl_2);
//     }

// 	SUBCASE("Supports inequality comparisons (<, >, <= and >=)") {
// 		stack_ft	ft_1(3, "100");
// 		stack_stl	stl_1(3, "100");
// 		stack_ft	ft_2(2, "200");
// 		stack_stl	stl_2(2, "200");

// 		CHECK(ft_1 < ft_2);
// 		CHECK(stl_1 < stl_2);
// 		CHECK(ft_1 <= ft_2);
// 		CHECK(stl_1 <= stl_2);

// 		ft_1 	= stack_ft(2, "200");
// 		stl_1 	= stack_stl(2, "200");
// 		ft_2 	= stack_ft(3, "100");
// 		stl_2 	= stack_stl(3, "100");

// 		CHECK(ft_1 > ft_2);
// 		CHECK(stl_1 > stl_2);
// 		CHECK(ft_1 >= ft_2);
// 		CHECK(stl_1 >= stl_2);
// 	}
// }
