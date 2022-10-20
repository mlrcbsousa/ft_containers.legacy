#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "vector.hpp"
#include <vector>

#include "macros.hpp"

// Change `type` to test various
typedef std::string	type;

typedef ft::vector<type>			vector_ft;
typedef std::vector<type>			vector_stl;
typedef ft::vector<type>::iterator	iterator_ft;
typedef std::vector<type>::iterator	iterator_stl;
typedef std::allocator<type>		Allocator;


// Vector constructor

TEST_CASE("Default - Constructs an empty container, with no elements.") {
	vector_ft	ft;
	vector_stl	stl;

	CHECK(ft.size() == 0);
	CHECK(ft.capacity() == 0);
	CHECK(ft.get_allocator() == Allocator());

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
	CHECK(ft.get_allocator() == stl.get_allocator());
}

TEST_CASE("Fill - Constructs a container with n copies of the value argument.") {
	vector_ft	ft(4, "100");
	vector_stl	stl(4, "100");

	CHECK(ft.size() == 4);
	CHECK(ft.capacity() == 4);
	CHECK(ft.get_allocator() == Allocator());

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
	CHECK(ft.get_allocator() == stl.get_allocator());

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft[3] == stl[3]);
}

TEST_CASE("Range - Constructs a container with as many elements as the range \
				[first,last), with each element constructed from its corresponding \
				element in that range, in the same order.") {
	/*
	**	https://stackoverflow.com/questions/71960740/c-pointer-to-iterator
	*/
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_stl	src(words, words + 4);
	vector_ft	ft(src.begin(), src.end());
	vector_stl	stl(src.begin(), src.end());

	CHECK(ft.size() == 4);
	CHECK(ft.capacity() == 4);
	CHECK(ft.get_allocator() == Allocator());

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
	CHECK(ft.get_allocator() == stl.get_allocator());

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft[3] == stl[3]);
}

TEST_CASE("Copy - Constructs a container with a copy of each of the elements \
				in x, in the same order.") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	src_ft(words, words + 4);
	vector_stl	src_stl(words, words + 4);
	vector_ft	ft(src_ft);
	vector_stl	stl(src_stl);

	CHECK(ft.size() == 4);
	CHECK(ft.capacity() == 4);
	CHECK(ft.get_allocator() == Allocator());

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
	CHECK(ft.get_allocator() == stl.get_allocator());

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft[3] == stl[3]);
}


// Vector iterators

TEST_CASE("begin() 	- Returns an iterator pointing to the first element in the vector.\
		   end() 	- Returns an iterator pointing to the last element in the vector.") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	ft(words, words + 4);
	vector_stl	stl(words, words + 4);

	int	i = 0;
	for (iterator_ft it = ft.begin() ; it != ft.end(); ++it, i++) {
		CHECK(*it == stl[i]);
	}
}

TEST_CASE("rbegin()	- Returns a reverse iterator pointing to the last element in\
					  the vector (i.e., its reverse beginning).\
		   rend() 	- Returns a reverse iterator pointing to the theoretical \
					  element preceding the first element in the vector (which is \
					  considered its reverse end).") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	ft(words, words + 4);
	vector_stl	stl(words, words + 4);

	int	i = 3;
	for (vector_ft::reverse_iterator it = ft.rbegin() ; it != ft.rend(); ++it, i--) {
		CHECK(*it == stl[i]);
	}
}


// Vector capacity

TEST_CASE("empty() - Returns whether the vector is empty.") {
	vector_ft	ft;
	vector_stl	stl;

	CHECK(ft.empty());
	CHECK(ft.empty() == stl.empty());
}

TEST_CASE("max_size() - Returns the maximum number of elements that the vector can hold.") {
	vector_ft	ft;
	vector_stl	stl;

	CHECK(ft.max_size() == stl.max_size());
}

TEST_CASE("resize() - Resizes the container so that it contains n elements.") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	ft(words, words + 4);
	vector_stl	stl(words, words + 4);

	ft.resize(2);
	ft.resize(4, "100");
	ft.resize(6);

	stl.resize(2);
	stl.resize(4, "100");
	stl.resize(6);

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft[3] == stl[3]);
	CHECK(ft[4] == stl[4]);
	CHECK(ft[5] == stl[5]);

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
}

TEST_CASE("reserve() - Requests that the vector capacity be at least enough \
						to contain n elements.") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	ft(words, words + 4);
	vector_stl	stl(words, words + 4);

	ft.reserve(13);
	stl.reserve(13);

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft[3] == stl[3]);

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
}


// Vector element access

TEST_CASE("at() - Returns a reference to the element at position n in the vector.") {
	vector_ft	ft(3);
	vector_stl	stl(3);

	ft.at(0) = stl.at(0) = "foo";
	ft.at(1) = stl.at(1) = "bar";
	ft.at(2) = stl.at(2) = "buzz";

	CHECK(ft.at(0) == stl.at(0));
	CHECK(ft.at(1) == stl.at(1));
	CHECK(ft.at(2) == stl.at(2));

	CHECK_THROWS(type a = ft.at(3));
	try {
		type a = ft.at(3);
	}
	catch(const std::out_of_range& e) {
		CHECK(std::string(e.what()) == "vector");
	}
}

TEST_CASE("operator[] - Returns a reference to the element at position n in the vector.") {
	vector_ft	ft(3);
	vector_stl	stl(3);

	ft[0] = stl[0] = "foo";
	ft[1] = stl[1] = "bar";
	ft[2] = stl[2] = "buzz";

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
}

TEST_CASE("front() - Returns a reference to the first element in the vector.") {
	type		words[3] = {"foo", "bar", "bazz"};
	vector_ft	ft(words, words + 3);
	vector_stl	stl(words, words + 3);

	ft.front() = stl.front() = "buzz";

	CHECK(ft.front() == stl.front());
}

TEST_CASE("back() - Returns a reference to the last element in the vector.") {
	type		words[3] = {"foo", "bar", "bazz"};
	vector_ft	ft(words, words + 3);
	vector_stl	stl(words, words + 3);

	ft.back() = stl.back() = "buzz";

	CHECK(ft.back() == stl.back());
}

TEST_CASE("data() - Returns a direct pointer to the memory array used internally \
					by the vector to store its owned elements.") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	ft(words, words + 4);
	vector_stl	stl(words, words + 4);

	type *	ft_p = ft.data();
	type *	stl_p = stl.data();

	*ft_p = *stl_p = "10";
	++ft_p; ++stl_p;
	*ft_p = *stl_p = "20";
	ft_p[2] = stl_p[2] = "100";

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft[3] == stl[3]);
}


// Vector modifiers

TEST_CASE("erase() single - ") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	ft(words, words + 4);
	vector_stl	stl(words, words + 4);

	// erase the 3rd element
	stl.erase(stl.begin() + 2);
	ft.erase(ft.begin() + 2);

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
}

TEST_CASE("pop_back() - Removes the last element in the vector, effectively \
						reducing the container size by one. This destroys the \
						removed element.") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	ft(words, words + 4);
	vector_stl	stl(words, words + 4);

	stl.pop_back();
	ft.pop_back();

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
}

TEST_CASE("push_back() - Adds a new element at the end of the vector, after \
						its current last element.") {
	vector_ft	ft;
	vector_stl	stl;

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());

	ft.push_back("1");
	stl.push_back("1");

	CHECK(ft[0] == stl[0]);
	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());

	ft.push_back("2");
	stl.push_back("2");

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());

	ft.push_back("3");
	stl.push_back("3");

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
}

TEST_CASE("erase() range - ") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	ft(words, words + 4);
	vector_stl	stl(words, words + 4);

	// erase the first 2 elements
	stl.erase(stl.begin(), stl.begin() + 2);
	ft.erase(ft.begin(), ft.begin() + 2);

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
}

TEST_CASE("swap() - Exchanges the content of the container by the content of x, \
					which is another vector object of the same type.") {
	/*
	**	https://en.cppreference.com/w/cpp/container/vector/swap
	*/
	type			numbers_1[3] = {"1", "2", "3"};
	type			numbers_2[2] = {"4", "5"};

	vector_stl		stl_1(numbers_1, numbers_1 + 3);
	vector_stl		stl_2(numbers_2, numbers_2 + 2);
	vector_ft		ft_1(numbers_1, numbers_1 + 3);
	vector_ft		ft_2(numbers_2, numbers_2 + 2);

	iterator_stl	stl_it1 = stl_1.begin() + 1;
	iterator_stl	stl_it2 = stl_2.begin() + 1;
	iterator_ft		ft_it1 = ft_1.begin() + 1;
	iterator_ft		ft_it2 = ft_2.begin() + 1;

	type &	stl_ref1 = stl_1.front();
	type &	stl_ref2 = stl_2.front();
	type &	ft_ref1 = ft_1.front();
	type &	ft_ref2 = ft_2.front();

	CHECK(stl_1[0] == ft_1[0]);
	CHECK(stl_1[1] == ft_1[1]);
	CHECK(stl_1[2] == ft_1[2]);
	CHECK(stl_2[0] == ft_2[0]);
	CHECK(stl_2[1] == ft_2[1]);

	CHECK(*stl_it1 == *ft_it1);
	CHECK(*stl_it2 == *ft_it2);
	CHECK(stl_ref1 == ft_ref1);
	CHECK(stl_ref2 == ft_ref2);

	stl_1.swap(stl_2);
	ft_1.swap(ft_2);

	CHECK(stl_1[0] == ft_1[0]);
	CHECK(stl_1[1] == ft_1[1]);
	CHECK(stl_2[0] == ft_2[0]);
	CHECK(stl_2[1] == ft_2[1]);
	CHECK(stl_2[2] == ft_2[2]);

	CHECK(*stl_it1 == *ft_it1);
	CHECK(*stl_it2 == *ft_it2);
	CHECK(stl_ref1 == ft_ref1);
	CHECK(stl_ref2 == ft_ref2);
}

TEST_CASE("swap() - function template. Exchanges the content of the container by \
					the content of x, which is another vector object of the same type.") {
	/*
	**	https://en.cppreference.com/w/cpp/container/vector/swap
	*/
	type			numbers_1[3] = {"1", "2", "3"};
	type			numbers_2[2] = {"4", "5"};

	vector_stl		stl_1(numbers_1, numbers_1 + 3);
	vector_stl		stl_2(numbers_2, numbers_2 + 2);
	vector_ft		ft_1(numbers_1, numbers_1 + 3);
	vector_ft		ft_2(numbers_2, numbers_2 + 2);

	iterator_stl	stl_it1 = stl_1.begin() + 1;
	iterator_stl	stl_it2 = stl_2.begin() + 1;
	iterator_ft		ft_it1 = ft_1.begin() + 1;
	iterator_ft		ft_it2 = ft_2.begin() + 1;

	type &	stl_ref1 = stl_1.front();
	type &	stl_ref2 = stl_2.front();
	type &	ft_ref1 = ft_1.front();
	type &	ft_ref2 = ft_2.front();

	CHECK(stl_1[0] == ft_1[0]);
	CHECK(stl_1[1] == ft_1[1]);
	CHECK(stl_1[2] == ft_1[2]);
	CHECK(stl_2[0] == ft_2[0]);
	CHECK(stl_2[1] == ft_2[1]);

	CHECK(*stl_it1 == *ft_it1);
	CHECK(*stl_it2 == *ft_it2);
	CHECK(stl_ref1 == ft_ref1);
	CHECK(stl_ref2 == ft_ref2);

	std::swap(stl_1, stl_2);
	ft::swap(ft_1, ft_2);

	CHECK(stl_1[0] == ft_1[0]);
	CHECK(stl_1[1] == ft_1[1]);
	CHECK(stl_2[0] == ft_2[0]);
	CHECK(stl_2[1] == ft_2[1]);
	CHECK(stl_2[2] == ft_2[2]);

	CHECK(*stl_it1 == *ft_it1);
	CHECK(*stl_it2 == *ft_it2);
	CHECK(stl_ref1 == ft_ref1);
	CHECK(stl_ref2 == ft_ref2);
}

TEST_CASE("assign() range - Assigns new contents to the vector, replacing its \
							current contents, and modifying its size accordingly.\
							The new contents are elements constructed from each \
							of the elements in the range between first and last, \
							in the same order.") {
	vector_ft	ft(2, "100");
	vector_stl	stl(2, "100");
	type		words[4] = {"foo", "bar", "bazz", "buzz"};

	ft.assign(words, words + 4);
	stl.assign(words, words + 4);

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft[3] == stl[3]);
}

TEST_CASE("assign() fill - 	Assigns new contents to the vector, replacing its \
							current contents, and modifying its size accordingly.\
							The new contents are n elements, each initialized to \
							a copy of val.") {
	vector_ft	ft(2, "100");
	vector_stl	stl(2, "100");

	ft.assign(4, "300");
	stl.assign(4, "300");

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft[3] == stl[3]);
}

TEST_CASE("insert() single - The vector is extended by inserting new elements \
					before the element at the specified position, effectively \
					increasing the container size by the number of elements inserted.") {
	// DONE: uses fill template with 1 as second argument
}

TEST_CASE("insert() fill - ") {
	vector_ft	ft(2, "100");
	vector_stl	stl(2, "100");

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);

	iterator_ft		it_ft = ft.insert(ft.begin(), "200");
	iterator_stl	it_stl = stl.insert(stl.begin(), "200");

	ft.insert(it_ft, 2, "300");
	stl.insert(it_stl, 2, "300");

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft[3] == stl[3]);
	CHECK(ft[4] == stl[4]);
}

TEST_CASE("insert() range - Iterators specifying a range of elements. Copies of \
							the elements in the range [first,last) are inserted \
							at position (in the same order).") {
	vector_ft	ft(2, "100");
	vector_stl	stl(2, "100");
	type		words[4] = {"foo", "bar", "bazz", "buzz"};

	ft.insert(ft.begin(), words, words + 4);
	stl.insert(stl.begin(), words, words + 4);

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());

	CHECK(ft[0] == stl[0]);
	CHECK(ft[1] == stl[1]);
	CHECK(ft[2] == stl[2]);
	CHECK(ft[3] == stl[3]);
	CHECK(ft[4] == stl[4]);
	CHECK(ft[5] == stl[5]);
}

TEST_CASE("clear() - Removes all elements from the vector (which are destroyed),\
					 leaving the container with a size of 0.") {
	type		words[4] = {"foo", "bar", "bazz", "buzz"};
	vector_ft	ft(words, words + 4);
	vector_stl	stl(words, words + 4);

	// erase the first 2 elements
	stl.clear();
	ft.clear();

	CHECK(ft.size() == stl.size());
	CHECK(ft.capacity() == stl.capacity());
}


// Vector allocator

TEST_CASE("get_allocator() - Returns a copy of the allocator object associated \
							with the vector.") {
	vector_ft	ft;
	vector_stl	stl;

	CHECK(ft.get_allocator() == Allocator());
	CHECK(ft.get_allocator() == stl.get_allocator());
}


// Vector relational operators

TEST_CASE("Non-member functions - relational operators.") {

	SUBCASE("Supports equality comparisons") {
		type		words[4] = {"foo", "bar", "bazz", "buzz"};
		vector_ft	ft_1(words, words + 4);
		vector_stl	stl_1(words, words + 4);
		vector_ft	ft_2(words, words + 4);
		vector_stl	stl_2(words, words + 4);

		CHECK(ft_1 == ft_2);
		CHECK(stl_1 == stl_2);
    }

	SUBCASE("Supports inequality comparisons") {
		type		words[4] = {"foo", "bar", "bazz", "buzz"};
		vector_ft	ft_1(words, words + 4);
		vector_stl	stl_1(words, words + 4);
		vector_ft	ft_2;
		vector_stl	stl_2;

		CHECK(ft_1 != ft_2);
		CHECK(stl_1 != stl_2);
    }

	SUBCASE("Supports inequality comparisons (<, >, <= and >=)") {
		vector_ft	ft_1(3, "100");
		vector_stl	stl_1(3, "100");
		vector_ft	ft_2(2, "200");
		vector_stl	stl_2(2, "200");

		CHECK(ft_1 < ft_2);
		CHECK(stl_1 < stl_2);
		CHECK(ft_1 <= ft_2);
		CHECK(stl_1 <= stl_2);

		ft_1 	= vector_ft(2, "200");
		stl_1 	= vector_stl(2, "200");
		ft_2 	= vector_ft(3, "100");
		stl_2 	= vector_stl(3, "100");

		CHECK(ft_1 > ft_2);
		CHECK(stl_1 > stl_2);
		CHECK(ft_1 >= ft_2);
		CHECK(stl_1 >= stl_2);
	}
}
